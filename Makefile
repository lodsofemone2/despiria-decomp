# deSPIRIA (Dreamcast, Japan) -- 1ST_READ.BIN matching decompilation.
# make split   regenerate asm/, linkers/1ST_READ.ld and symbols.txt from $(BASEROM)
# make         assemble + link build/1ST_READ.BIN and compare its sha1 with the original
# make match   compile every src/**/*.c function with SHC (Wine) and compare it with the original
# make objdiff progress   objdiff.json / progress report (see README)
# make check-headers tumap  header checks (gcc + SHC) / regenerate the TU map

-include config.local.mk

BASEROM    ?= baserom/1ST_READ.BIN
TARGET_SHA := 87820e867f693ed27ac325431f05715c499a8616
TARGET_SIZE:= 1484260

CROSS      ?= $(HOME)/.local/opt/sh-elf/bin/sh-elf-
AS         := $(CROSS)as
LD         := $(CROSS)ld
OBJCOPY    := $(CROSS)objcopy
OBJDUMP    := $(CROSS)objdump
PY         ?= python3

export BASEROM OBJDUMP OBJCOPY
ifneq ($(KATANA_SDK),)
export KATANA_SDK
endif
ifneq ($(WINEPREFIX),)
export WINEPREFIX
endif
ifneq ($(WINE),)
export WINE
endif
ifneq ($(SHC_DIR),)
export SHC_DIR
endif
ifneq ($(SHC_VERSIONS_DIR),)
export SHC_VERSIONS_DIR
endif
ifneq ($(DESPIRIA_GHIDRA),)
export DESPIRIA_GHIDRA
endif

# --no-pad-sections: per-function sections must keep their exact size (no tail padding)
ASFLAGS    := -little --isa=sh4 --no-pad-sections -I . -I $(dir $(BASEROM))
LDSCRIPT   := linkers/1ST_READ.ld
BUILD      := build
UNITS      := game_data lib_text lib_data lib_text2
UNIT_OBJS  := $(UNITS:%=$(BUILD)/asm/%.o)
FUNC_TSV   := asm/game_functions.tsv
C_FUNCS    := config/c_functions.txt
ELF        := $(BUILD)/1ST_READ.elf
OUT        := $(BUILD)/1ST_READ.BIN

.PHONY: all check split clean distclean baserom-check objdiff progress match check-headers tumap

all: check

# Game code: one object per asm function (GAME_OBJS from build/objects.mk), except the functions
# of translation units linked from C: a TU file src/<module>/<tu>.c with a /* link: ... */
# directive is compiled to build/src/<module>/<tu>.o. `link: islands` links every MATCH function
# from C and keeps the asm objects of the rest (tools/islands.py); a prefix directive replaces the
# asm objects of the prefix (docs/WORKFLOW.md, tools/tu.py). tools/objects.py ld writes the
# placement (build/game_text.ld) and the objects ld really links (build/game_link.rsp); `check`
# verifies every C function byte for byte before the sha1. config/c_functions.txt: hand-asm slot.
# SHC runtime (module crt): the functions config/crt_lib.csv links (tools/crtlib.py scan) come from
# the members of $(KATANA_SDK)/Lib/sh4nlfzn.lib, taken out of the Hitachi library and converted
# with elfcnv into build/lib/sh4nlfzn/ (tools/crtlib.py extract, rule in build/objects.mk), placed
# at their addresses with ASSERTs and byte-checked by `verify` like the C functions.
NO_OBJS_GOALS := split clean distclean baserom-check
ifeq ($(filter $(NO_OBJS_GOALS),$(MAKECMDGOALS)),)
-include $(BUILD)/objects.mk
endif

$(BUILD)/objects.mk: $(FUNC_TSV) $(wildcard $(C_FUNCS)) $(wildcard src/*/*.c) tools/objects.py tools/tu.py \
		config/tu.csv config/tu_joins.csv config/crt_lib.csv tools/crtlib.py
	$(PY) tools/objects.py mk $@ --tsv $(FUNC_TSV) --cfuncs $(C_FUNCS)

$(BUILD)/game_text.ld: $(GAME_OBJS) $(BUILD)/objects.mk tools/objects.py symbols.txt
	$(PY) tools/objects.py ld $@ --tsv $(FUNC_TSV) --cfuncs $(C_FUNCS) --objdump $(OBJDUMP)

$(BUILD)/asm/%.o: asm/%.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) --MD $(@:.o=.d) $< -o $@

# ---- C path -----------------------------------------------------------------------------
# src/<module>/<fn>.s: assembled as is (hand-written asm, or the round-trip test).
$(BUILD)/src/%.o: src/%.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) --MD $(@:.o=.d) $< -o $@

# src/<module>/<tu>.c (TU file with a link directive) -> build/src/<module>/<tu>.o: Hitachi SHC 5.1
# (Wine, tools/shc/hitachi) with the flags of docs/compiler.md, then elfcnv to ELF; islands: the
# whole file, judged and carved into MATCH runs (+ <tu>.islands.json); prefix: the file is cut
# after the last linked function first. Prerequisites (headers) come from build/objects.mk.
$(BUILD)/src/%.o: src/%.c
	@mkdir -p $(dir $@)
	@$(PY) tools/tu.py cc $< $@

$(ELF): $(GAME_OBJS) $(UNIT_OBJS) $(LDSCRIPT) $(BUILD)/game_text.ld
	@echo "LD $@ ($$(wc -l < $(BUILD)/game_link.rsp) game objects incl. $(words $(GAME_TU_OBJS)) C TUs + $(words $(UNIT_OBJS)) units)"
	@$(LD) -EL --no-warn-rwx-segments --no-check-sections -T $(LDSCRIPT) -Map $(BUILD)/1ST_READ.map -o $@ \
		@$(BUILD)/game_link.rsp $(UNIT_OBJS)

$(OUT): $(ELF)
	$(OBJCOPY) -O binary $< $@

check: $(OUT)
	@$(PY) tools/objects.py verify $(OUT)
	@test $$(stat -c %s $(OUT)) -eq $(TARGET_SIZE) || { echo "size mismatch: $$(stat -c %s $(OUT))"; exit 1; }
	@echo "$(TARGET_SHA)  $(OUT)" | sha1sum -c -

# objdiff: one unit per TU (tools/objdiff_config.py). Target = the TU's asm objects merged with
# ld -r, base = the whole TU file compiled with SHC (stubs included, `_` prefix dropped), both
# converted to big-endian (objdiff 3.8 decodes SuperH big-endian only).
$(BUILD)/objdiff/tu/%.target.o:
	@mkdir -p $(dir $@)
	@$(LD) -EL -r -o $@.tmp $^ && $(PY) tools/elf_swap.py $@.tmp $@ && rm -f $@.tmp

$(BUILD)/objdiff/tu/%.base.o:
	@mkdir -p $(dir $@)
	@$(PY) tools/tu.py cc $< $@.tmp --whole >/dev/null && $(OBJCOPY) -R .comment $@.tmp && \
		$(PY) tools/elf_swap.py $@.tmp $@ --c-names && rm -f $@.tmp

objdiff: $(OBJDIFF_OBJS)
	$(PY) tools/objdiff_config.py

# headers: host gcc (strict C89, layout assertions) and Hitachi SHC 5.1 (+ SDK headers)
check-headers:
	$(PY) tools/check_headers.py
	$(PY) tools/check_headers.py --shc

# regenerate config/tu.csv + tu_joins.csv from the split (asm/game_text.cls) and tu_overrides.csv
tumap:
	$(PY) tools/tu_map.py

progress:
	$(PY) tools/progress.py

baserom-check:
	@echo "$(TARGET_SHA)  $(BASEROM)" | sha1sum -c - >/dev/null || { echo "$(BASEROM) is not the original 1ST_READ.BIN"; exit 1; }

split: baserom-check
	rm -rf asm $(BUILD)/asm
	$(PY) tools/split.py $(BASEROM) --asm $(AS) --ld $(LD) --objdump $(OBJDUMP) --objcopy $(OBJCOPY)

match:
	$(PY) tools/match.py --all

clean:
	rm -rf $(BUILD)

distclean: clean
	rm -rf asm $(BUILD)/asm

-include $(wildcard $(BUILD)/asm/*.d $(BUILD)/asm/*/*.d $(BUILD)/src/*/*.d)

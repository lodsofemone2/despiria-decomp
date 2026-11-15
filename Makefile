# deSPIRIA (Dreamcast, Japan) -- 1ST_READ.BIN matching decompilation.
# make split   regenerate asm/, linkers/1ST_READ.ld and symbols.txt from $(BASEROM)
# make         assemble + link build/1ST_READ.BIN and compare its sha1 with the original
# make match   compile every src/**/*.c function with SHC (Wine) and compare it with the original
# make objdiff progress   objdiff.json / progress report (see README)

BASEROM    ?= baserom/1ST_READ.BIN
TARGET_SHA := 87820e867f693ed27ac325431f05715c499a8616
TARGET_SIZE:= 1484260

CROSS      ?= $(HOME)/.local/opt/sh-elf/bin/sh-elf-
AS         := $(CROSS)as
LD         := $(CROSS)ld
OBJCOPY    := $(CROSS)objcopy
OBJDUMP    := $(CROSS)objdump
PY         ?= python3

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

.PHONY: all check split clean distclean baserom-check objdiff progress match

all: check

# Game code: one object per function (GAME_OBJS from build/objects.mk). Functions named in
# config/c_functions.txt come from build/src/<module>/<fn>.o (C path), the rest from asm/.
NO_OBJS_GOALS := split clean distclean baserom-check
ifeq ($(filter $(NO_OBJS_GOALS),$(MAKECMDGOALS)),)
-include $(BUILD)/objects.mk
endif

$(BUILD)/objects.mk: $(FUNC_TSV) $(wildcard $(C_FUNCS)) tools/objects.py
	$(PY) tools/objects.py mk $@ --tsv $(FUNC_TSV) --cfuncs $(C_FUNCS)

$(BUILD)/game_text.ld: $(GAME_OBJS) $(BUILD)/objects.mk tools/objects.py
	$(PY) tools/objects.py ld $@ --tsv $(FUNC_TSV) --cfuncs $(C_FUNCS) --objdump $(OBJDUMP)

$(BUILD)/asm/%.o: asm/%.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) --MD $(@:.o=.d) $< -o $@

# ---- C path -----------------------------------------------------------------------------
# src/<module>/<fn>.s: assembled as is (hand-written asm, or the round-trip test).
$(BUILD)/src/%.o: src/%.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) --MD $(@:.o=.d) $< -o $@

# >>> SHC HOOK (phase 5) ------------------------------------------------------------------
# src/<module>/<fn>.c -> build/src/<module>/<fn>.o. Put the Hitachi SHC command (phase 2
# finds version + flags) in SHC_CC and the SHC-object -> ELF conversion in SHC_TO_ELF.
# Contract (checked by tools/objects.py at link time): the ELF .o defines the global symbol
# <fn> in a code section and has no other non-empty allocated section.
SHC_CC     ?=
SHC_TO_ELF ?=
$(BUILD)/src/%.o: src/%.c
	@test -n "$(SHC_CC)" || { echo "$<: SHC hook not configured (Makefile, SHC HOOK)"; exit 1; }
	@mkdir -p $(dir $@)
	$(SHC_CC) $< -o $(@:.o=.shc)
	$(SHC_TO_ELF) $(@:.o=.shc) $@
# <<< SHC HOOK ----------------------------------------------------------------------------

$(ELF): $(GAME_OBJS) $(UNIT_OBJS) $(LDSCRIPT) $(BUILD)/game_text.ld
	@echo "LD $@ ($(words $(GAME_OBJS)) game objects + $(words $(UNIT_OBJS)) units)"
	@$(LD) -EL --no-warn-rwx-segments --no-check-sections -T $(LDSCRIPT) -Map $(BUILD)/1ST_READ.map -o $@ \
		$(GAME_OBJS) $(UNIT_OBJS)

$(OUT): $(ELF)
	$(OBJCOPY) -O binary $< $@

check: $(OUT)
	@test $$(stat -c %s $(OUT)) -eq $(TARGET_SIZE) || { echo "size mismatch: $$(stat -c %s $(OUT))"; exit 1; }
	@echo "$(TARGET_SHA)  $(OUT)" | sha1sum -c -

# objdiff: big-endian copies of the game objects (objdiff 3.8 decodes SuperH big-endian only)
$(BUILD)/objdiff/%.o: $(BUILD)/%.o tools/elf_swap.py
	@mkdir -p $(dir $@)
	@$(PY) tools/elf_swap.py $< $@

objdiff: $(GAME_ASM_OBJS:$(BUILD)/%=$(BUILD)/objdiff/%) $(GAME_SRC_OBJS:$(BUILD)/%=$(BUILD)/objdiff/%)
	$(PY) tools/objdiff_config.py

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

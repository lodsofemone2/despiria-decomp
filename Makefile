# deSPIRIA (Dreamcast, Japan) -- 1ST_READ.BIN matching decompilation.
# make split   regenerate asm/, linkers/1ST_READ.ld and symbols.txt from $(BASEROM)
# make         assemble + link build/1ST_READ.BIN and compare its sha1 with the original
# make match   compile every src/**/*.c function with SHC (Wine) and compare it with the original

BASEROM    ?= baserom/1ST_READ.BIN
TARGET_SHA := 87820e867f693ed27ac325431f05715c499a8616
TARGET_SIZE:= 1484260

CROSS      ?= $(HOME)/.local/opt/sh-elf/bin/sh-elf-
AS         := $(CROSS)as
LD         := $(CROSS)ld
OBJCOPY    := $(CROSS)objcopy
OBJDUMP    := $(CROSS)objdump
PY         ?= python3

ASFLAGS    := -little --isa=sh4 -I . -I $(dir $(BASEROM))
LDSCRIPT   := linkers/1ST_READ.ld
BUILD      := build
UNITS      := game_text game_data lib_text lib_data lib_text2
OBJS       := $(UNITS:%=$(BUILD)/asm/%.o)
ELF        := $(BUILD)/1ST_READ.elf
OUT        := $(BUILD)/1ST_READ.BIN

.PHONY: all check split clean distclean baserom-check match

all: check

$(BUILD)/asm/%.o: asm/%.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) --MD $(@:.o=.d) $< -o $@

$(ELF): $(OBJS) $(LDSCRIPT)
	$(LD) -EL --no-warn-rwx-segments -T $(LDSCRIPT) -Map $(BUILD)/1ST_READ.map -o $@ $(OBJS)

$(OUT): $(ELF)
	$(OBJCOPY) -O binary $< $@

check: $(OUT)
	@test $$(stat -c %s $(OUT)) -eq $(TARGET_SIZE) || { echo "size mismatch: $$(stat -c %s $(OUT))"; exit 1; }
	@echo "$(TARGET_SHA)  $(OUT)" | sha1sum -c -

baserom-check:
	@echo "$(TARGET_SHA)  $(BASEROM)" | sha1sum -c - >/dev/null || { echo "$(BASEROM) is not the original 1ST_READ.BIN"; exit 1; }

split: baserom-check
	rm -rf asm
	$(PY) tools/split.py $(BASEROM) --asm $(AS) --ld $(LD) --objdump $(OBJDUMP) --objcopy $(OBJCOPY)

match:
	$(PY) tools/match.py --all

clean:
	rm -rf $(BUILD)

distclean: clean
	rm -rf asm

-include $(wildcard $(BUILD)/asm/*.d)

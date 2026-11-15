/* Branches out of a per-function object (tools/split.py, PEROBJ_UNITS).
 * GNU as rejects bra/bsr to a symbol it cannot resolve ("displacement to undefined symbol
 * overflows 12-bit field"), so these emit the opcode with a zero displacement plus an explicit
 * R_SH_IND12W relocation. ld computes (S + A - P) >> 1; the -4 accounts for the PC+4 base. */
	.ifndef DESPIRIA_MACRO_INC
	.set DESPIRIA_MACRO_INC, 1
	.macro xbsr target
	.reloc ., R_SH_IND12W, \target - 4
	.word 0xB000
	.endm
	.macro xbra target
	.reloc ., R_SH_IND12W, \target - 4
	.word 0xA000
	.endm
	.endif

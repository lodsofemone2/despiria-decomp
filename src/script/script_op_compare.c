/* script: fragment at 0x8C067C2A (sample-20). */

typedef struct ScOperand {
    unsigned short op;      /* 0x0 */
    unsigned short idx;     /* 0x2 */
    int value;              /* 0x4 */
    short len;              /* 0x8 */
} ScOperand;

typedef struct ScVm {
    char pad00[0x0C];
    unsigned char *code;    /* 0x0C */
    int pad10;
    short *labels;          /* 0x14 */
    char pad18[0x08];
    int vars[82];           /* 0x20 */
    unsigned short pc;      /* 0x168 */
} ScVm;

void script_decode_operand(ScVm *vm, ScOperand *opnd);

void script_op_compare(ScVm *vm)
{
    ScOperand opnd;
    int result;
    int v;

    result = 1;
    script_decode_operand(vm, &opnd);
    vm->pc += opnd.len + 2;
    v = vm->vars[opnd.idx];
    switch (opnd.op) {
    case 0x20:
        if (v == opnd.value) result = 0;
        break;
    case 0x21:
        if (v >= opnd.value) result = 0;
        break;
    case 0x22:
        if (v <= opnd.value) result = 0;
        break;
    case 0x23:
        if (v > opnd.value) result = 0;
        break;
    case 0x24:
        if (v < opnd.value) result = 0;
        break;
    case 0x25:
        if (v != opnd.value) result = 0;
        break;
    }
    if (result) {
        vm->pc = vm->labels[*(unsigned short *)(vm->code + vm->pc)];
    } else {
        vm->pc += 2;
    }
}

void script_decode_operand(ScVm *vm, ScOperand *opnd)   /* placeholder: earlier in the same translation unit */
{
}

/* script: fragment at 0x8C068F6A (sample-20). */

typedef struct Script {
    char pad000[0x60];
    int args[64];     /* 0x060 */
    int argc;         /* 0x160 */
    int flags;        /* 0x164 */
} Script;

typedef struct PadState {
    int pad00[3];
    int buttons;      /* 0x0C */
} PadState;

extern PadState *B_8C2EF608;

void sc_wait_button(Script *sc)
{
    if (B_8C2EF608->buttons & 6) {
        sc->flags ^= 1;
    } else {
        sc->flags |= 1;
    }
    sc->flags |= 2;
}

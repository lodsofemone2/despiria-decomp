/* script: fragment at 0x8C06BE00 (sample-20). */

typedef struct Script {
    char pad000[0x60];
    int args[64];     /* 0x060 */
    int argc;         /* 0x160 */
    int flags;        /* 0x164 */
} Script;

void gd_var_set(int var, int value);

void sc_set_gvars(Script *sc)
{
    int i;

    for (i = 0; i < sc->argc; i += 2) {
        gd_var_set(sc->args[i], sc->args[i + 1]);
    }
}

/* menu2_060750.c -- translation unit menu2_060750 (menu2), 0x8C060750-0x8C062164, 16 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */

#include "types.h"

/* from src/menu2/menu2_0614cc.c */
typedef struct MenuPos {
    short x, y;
    int pad[3];
} MenuPos;                       /* 16 bytes */

typedef struct GameState {
    char pad000[0x9BC];
    int msg_font;                /* 0x9BC */
} GameState;

extern int B_8C2EDFB0;
extern MenuPos D_8C08B4E4[];
extern GameState *B_8C2EF53C;

int util_0743ca(int font);
void print_text_c(int text, int x, int y, int flags, int color);
void menu_059724(int item);

void menu2_060750(void) { } /* STUB 0x8C060750 116 bytes */
void menu2_0607c4(void) { } /* STUB 0x8C0607C4 28 bytes */
void menu2_0607e0(void) { } /* STUB 0x8C0607E0 30 bytes */
void menu2_0607fe(void) { } /* STUB 0x8C0607FE 74 bytes */
void menu2_060848(void) { } /* STUB 0x8C060848 188 bytes */
void menu2_060904(void) { } /* STUB 0x8C060904 212 bytes */
void menu2_0609d8(void) { } /* STUB 0x8C0609D8 736 bytes */
void menu2_060cb8(void) { } /* STUB 0x8C060CB8 632 bytes */
void menu2_060f30(void) { } /* STUB 0x8C060F30 492 bytes */
void menu2_06111c(void) { } /* STUB 0x8C06111C 944 bytes */
void menu2_0614cc(int item)
{
    int *gd;
    int x;
    int y;
    int unused;

    gd = &B_8C2EDFB0;
    x = D_8C08B4E4[item].x;
    y = D_8C08B4E4[item].y;
    x += 12;
    y += 12;
    print_text_c(util_0743ca(B_8C2EF53C->msg_font), x, y, 0, -1);
    y += 24;
    menu_059724(item);
}
void menu2_061554(void) { } /* STUB 0x8C061554 100 bytes */
void menu2_0615b8(void) { } /* STUB 0x8C0615B8 676 bytes */
void menu2_06185c(void) { } /* STUB 0x8C06185C 744 bytes */
void menu2_061b44(void) { } /* STUB 0x8C061B44 436 bytes */
void menu2_061cf8(void) { } /* STUB 0x8C061CF8 1132 bytes */

/* objdraw_04e0b0.c -- translation unit objdraw_04e0b0 (objdraw), 0x8C04E0B0-0x8C050EC4, 36 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */

#include "types.h"

/* from src/shop/shop_04fa8c.c */
void shop_04f994(int arg);
/* from src/shop/shop_04faa0.c */
typedef struct ShopItem {
    int id;
    int price;
} ShopItem;

typedef struct ShopState {
    ShopItem list[283];      /* 0x000 */
    int count;               /* 0x8D8 */
    int sel;                 /* 0x8DC */
} ShopState;

extern ShopState *B_8C2EF514;
extern char D_8C079474[];    /* row labels */
extern char D_8C079478[];
extern char D_8C07947C[];
extern char D_8C079480[];

void shop_04ece4(int shop);
void shop_04eafc(int shop, int *x, int *y);
void gamedata_04d1be(char *buf);
void gamedata_04d10a(char *buf);
void gamedata_04d45a(char *buf, short *stats);
void gamedata_04d232(char *buf, int item);
void util_074bf6(short *stats);
void draw_ascii_string(char *s, int x, int y, int z, int color);
void menu_05ca18(int kind, int x, int y, int now, int after);

void objdraw_04e0b0(void) { } /* STUB 0x8C04E0B0 68 bytes */
void objdraw_04e0f4(void) { } /* STUB 0x8C04E0F4 16 bytes */
void objdraw_04e104(void) { } /* STUB 0x8C04E104 1788 bytes */
void objdraw_04e800(void) { } /* STUB 0x8C04E800 64 bytes */
s32 shop_create(s32 p0, s32 p1) { return 0; } /* STUB 0x8C04E840 346 bytes */
void shop_04e99a(void) { } /* STUB 0x8C04E99A 74 bytes */
void shop_04e9e4(void) { } /* STUB 0x8C04E9E4 188 bytes */
void shop_04eaa0(void) { } /* STUB 0x8C04EAA0 92 bytes */
void shop_04eafc(int shop, int *x, int *y) { } /* STUB 0x8C04EAFC 160 bytes */
void shop_04eb9c(void) { } /* STUB 0x8C04EB9C 328 bytes */
void shop_04ece4(int shop) { } /* STUB 0x8C04ECE4 1196 bytes */
void shop_04f190(void) { } /* STUB 0x8C04F190 132 bytes */
void shop_04f214(void) { } /* STUB 0x8C04F214 112 bytes */
void shop_04f284(void) { } /* STUB 0x8C04F284 408 bytes */
void shop_04f41c(void) { } /* STUB 0x8C04F41C 240 bytes */
void shop_04f50c(void) { } /* STUB 0x8C04F50C 264 bytes */
void shop_04f614(void) { } /* STUB 0x8C04F614 104 bytes */
void shop_04f67c(void) { } /* STUB 0x8C04F67C 252 bytes */
void shop_04f778(void) { } /* STUB 0x8C04F778 296 bytes */
void shop_04f8a0(void) { } /* STUB 0x8C04F8A0 220 bytes */
void shop_04f97c(void) { } /* STUB 0x8C04F97C 24 bytes */
void shop_04f994(int arg) { } /* STUB 0x8C04F994 248 bytes */
void shop_04fa8c(int arg)
{
    shop_04f994(arg);
}
void shop_04faa0(int shop)
{
    char equip[8];
    int x;
    int y;
    int dx;
    int dy;
    char party[16];
    short now[8];
    short after[8];
    int color;

    shop_04ece4(shop);
    shop_04eafc(shop, &x, &y);
    gamedata_04d1be(party);
    gamedata_04d10a(equip);
    gamedata_04d45a(equip, now);
    gamedata_04d232(equip, B_8C2EF514->list[B_8C2EF514->sel].id);
    gamedata_04d45a(equip, after);
    util_074bf6(now);
    util_074bf6(after);
    x += 16;
    y += 16;
    dy = 24;
    dx = 52;
    color = -1;
    draw_ascii_string(D_8C079474, x, y, -20, color);
    menu_05ca18(3, x + dx, y, now[0], after[0]);
    y += dy;
    draw_ascii_string(D_8C079478, x, y, -20, color);
    menu_05ca18(3, x + dx, y, now[1], after[1]);
    y += dy;
    draw_ascii_string(D_8C07947C, x, y, -20, color);
    menu_05ca18(3, x + dx, y, now[2], after[2]);
    y += dy;
    draw_ascii_string(D_8C079480, x, y, -20, color);
    menu_05ca18(103, x + dx, y, now[3], after[3]);
    y += dy;
}
void shop_04fc7c(void) { } /* STUB 0x8C04FC7C 24 bytes */
void shop_04fc94(void) { } /* STUB 0x8C04FC94 236 bytes */
void shop_04fd80(void) { } /* STUB 0x8C04FD80 492 bytes */
void shop_load(s32 p0) { } /* STUB 0x8C04FF6C 488 bytes */
void shop_050154(void) { } /* STUB 0x8C050154 480 bytes */
void shop_050334(void) { } /* STUB 0x8C050334 388 bytes */
void shop_0504b8(void) { } /* STUB 0x8C0504B8 280 bytes */
void shop_0505d0(void) { } /* STUB 0x8C0505D0 464 bytes */
void shop_0507a0(void) { } /* STUB 0x8C0507A0 616 bytes */
void shop_050a08(void) { } /* STUB 0x8C050A08 428 bytes */
void shop_050bb4(void) { } /* STUB 0x8C050BB4 344 bytes */
void shop_050d0c(void) { } /* STUB 0x8C050D0C 440 bytes */

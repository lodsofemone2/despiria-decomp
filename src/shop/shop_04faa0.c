/* shop: fragment at 0x8C04FAA0 (sample-20). */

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

void shop_04ece4(int shop)   /* placeholder: earlier in the same translation unit */
{
}

void shop_04eafc(int shop, int *x, int *y)   /* placeholder: earlier in the same translation unit */
{
}

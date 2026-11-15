/* menu2: fragment at 0x8C0614CC (sample-20). */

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

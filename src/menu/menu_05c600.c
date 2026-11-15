/* menu: fragment at 0x8C05C600 (sample-20). */

typedef struct TextDesc {
    float x, y, z;
    int flags;               /* 0x0C */
    int color;               /* 0x10 */
} TextDesc;

typedef struct ItemSlot {
    int id;
    int num;
} ItemSlot;

typedef struct ItemMenu {
    ItemSlot items[349];     /* 0x000 */
    int fAE8;
    int cursor;              /* 0xAEC */
    int kind;                /* 0xAF0 */
    int fAF4[16];
    int scroll;              /* 0xB34 */
    int fB38[17];
    int count;               /* 0xB7C */
} ItemMenu;

extern int B_8C2EDFB0;
extern unsigned int B_8C555CE8;   /* frame counter */
extern ItemMenu *B_8C2EF524;
extern char *D_8C08B87C[];
extern char *D_8C08B480[];        /* menu strings */
extern char D_8C0799AC[];         /* "%d"-style count format */

void menu_05861c(int item, int *x, int *y);
float nj_sin(int angle);
void sprite_create_c(int id, float x, float y, float z);
void print_text_c(char *text, int x, int y, int flags, int color);
void menu_058c00(int x, int y, int w, int h);
void menu_058680(int x, int y, int w, int top, int count, int rows);
int menu_0591bc(int id);
int gamedata_04cfc0(int id);
char *util_074088(int id);
void print_text_desc(char *text, TextDesc *desc);
int gd_item_get(int id);
int sprintf(char *buf, const char *fmt, ...);
void draw_ascii_string(char *s, int x, int y, int z, int color);
void menu_059724(int item);

void menu_05c600(int item)
{
    int *gd;
    int x;
    int y;
    int unused0;
    int i;
    int top;
    int unused1;
    int color;
    int id;
    char buf[12];
    int flags;
    int unused2;
    TextDesc desc;
    int wob;

    gd = &B_8C2EDFB0;
    menu_05861c(item, &x, &y);
    y += 12;
    flags = 0;
    wob = nj_sin(B_8C555CE8 * 12 * 65536.0f / 360.0f) * 3.0f;
    sprite_create_c(6, wob + x + 36, y, -20.0f);
    sprite_create_c(7, 240 + x - wob + 12, y, -20.0f);
    print_text_c(D_8C08B87C[B_8C2EF524->kind], x + 60, y, flags, -1);
    x += 36;
    y += 24;
    menu_058c00(x - 24, B_8C2EF524->cursor * 24 + y, 272, 24);
    top = B_8C2EF524->scroll - B_8C2EF524->cursor;
    color = -1;
    menu_058680(x + 264, y, 240, top, B_8C2EF524->count, 10);
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    if (B_8C2EF524->items[0].id != -1) {
        for (i = 0; i < 10; i++) {
            if (i + top >= B_8C2EF524->count) {
                break;
            }
            id = B_8C2EF524->items[i + top].id;
            sprite_create_c(menu_0591bc(id), x - 24, desc.y, -20.0f);
            if (gamedata_04cfc0(id) == 1) {
                sprite_create_c(19, x - 24, desc.y, -19.5f);
            }
            print_text_desc(util_074088(id), &desc);
            sprintf(buf, D_8C0799AC, gd_item_get(id));
            draw_ascii_string(buf, x + 216, desc.y, -20, color);
            desc.y += 24.0f;
        }
    } else {
        desc.x = x + 24;
        desc.y = y + 144;
        print_text_desc(D_8C08B480[22], &desc);
    }
    menu_059724(item);
}

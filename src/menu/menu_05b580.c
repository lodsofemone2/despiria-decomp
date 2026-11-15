/* menu: fragment at 0x8C05B580 (sample-20). */

typedef struct TextDesc {
    float x, y, z;
    int flags;               /* 0x0C */
    int color;               /* 0x10 */
} TextDesc;

typedef struct MenuState {
    char pad000[0xAE0];
    int cursor;              /* 0xAE0 */
} MenuState;

extern char *D_8C08B480[];
extern MenuState *B_8C2EF524;

void menu_059724(int item);
void menu_05861c(int item, int *x, int *y);
void print_text_desc(char *text, TextDesc *desc);
void menu_058c00(int x, int y, int w, int h);
int gamedata_04dffe(void);

void menu_05b580(int item)
{
    int i;
    int n;
    int unused0;
    int unused1;
    int x;
    int y;
    int unused2;
    TextDesc desc;

    n = 5;
    menu_059724(item);
    menu_05861c(item, &x, &y);
    x += 12;
    y += 12;
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 0;
    desc.color = -1;
    print_text_desc(D_8C08B480[12], &desc);
    desc.y += 24.0f;
    desc.flags = 1;
    menu_058c00(x, desc.y + B_8C2EF524->cursor * 24, 96, 24);
    for (i = 0; i < n; i++) {
        desc.color = -1;
        if (i == 3 && gamedata_04dffe() == 0) {
            desc.color = 0xFF808080;
        }
        print_text_desc(D_8C08B480[i], &desc);
        desc.y += 24.0f;
    }
}

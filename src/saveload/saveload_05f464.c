/* saveload: fragment at 0x8C05F464 (sample-20). */

typedef struct SlRect {
    int x0, y0, x1, y1;
} SlRect;

typedef struct SlState {
    char pad00[0x18];
    int cursor;              /* 0x18 */
} SlState;

extern SlState *B_8C2EF534;
extern unsigned int B_8C555CE8;   /* frame counter */

float dennou_05824e(void);
void saveload_05ef9a(int x, int y, int slot);
float nj_sin(int angle);
void draw_sprite_rect(SlRect *rect, float z, int color);

void saveload_05f464(int px, int py)
{
    SlRect rect;
    int i;
    int x;
    int y;
    int w;
    int h;
    float fade;
    int color;

    fade = dennou_05824e();
    for (i = 0; i < 4; i++) {
        saveload_05ef9a(px + i % 2 * 272, i / 2 * 152 + py, i);
    }
    if (fade != 1.0f) {
        return;
    }
    w = 240;
    h = 120;
    x = B_8C2EF534->cursor % 2 * 272 + px;
    y = B_8C2EF534->cursor / 2 * 152 + py;
    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = x + w;
    rect.y1 = y + h;
    color = ((int)(nj_sin((int)(B_8C555CE8 * 6 * 65536.0f / 360.0f)) * 64.0f) + 191) << 24 | 0x00FF5050;
    draw_sprite_rect(&rect, -30.0f, color);
}

void saveload_05ef9a(int x, int y, int slot)   /* placeholder: earlier in the same translation unit */
{
}

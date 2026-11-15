/* sprite: fragment at 0x8C016CC8 (sample-20). */

typedef struct SprQuad {
    float x0, y0, x1, y1;
    float u0, v0, u1, v1;
} SprQuad;

typedef struct DigitPos {
    float x, y, z;
    int tex;            /* 0x0C */
    int attr;           /* 0x10 */
} DigitPos;

void draw_sprite_uv_c(SprQuad *q, int tex, float z, int attr);

void draw_digit(int ch, DigitPos *p)
{
    SprQuad q;
    int size;
    float zero;
    float ubase;
    float v;
    float du;

    size = 12;
    ch -= '0';
    du = size / 256.0f;
    zero = 0.0f;
    v = 0.9375f;
    q.x0 = p->x;
    q.y0 = p->y;
    q.x1 = p->x + size;
    q.y1 = p->y + size;
    q.u0 = ch * du + ubase;
    q.v0 = v;
    q.u1 = (ch + 1) * du + ubase;
    q.v1 = v + du;
    draw_sprite_uv_c(&q, p->tex, p->z, p->attr);
}

void draw_sprite_uv_c(SprQuad *q, int tex, float z, int attr)   /* placeholder: earlier in the same translation unit */
{
}

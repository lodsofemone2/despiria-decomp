/* util: colour helpers (0x8C072FF8-). */

typedef struct Color {
    unsigned char c[4];
} Color;

unsigned int color_rgba_to_argb(unsigned int rgba)
{
    return ((rgba >> 8) & 0x00FFFFFF) | ((rgba << 24) & 0xFF000000);
}

void util_073024(Color *dst, float t, Color target)
{
    dst->c[3] = ((float)target.c[3] - (float)dst->c[3]) * t + dst->c[3];
    dst->c[2] = ((float)target.c[2] - (float)dst->c[2]) * t + dst->c[2];
    dst->c[1] = ((float)target.c[1] - (float)dst->c[1]) * t + dst->c[1];
    dst->c[0] = ((float)target.c[0] - (float)dst->c[0]) * t + dst->c[0];
}

/* battle_lights_setup.c -- translation unit battle_lights_setup (sprite), 0x8C019210-0x8C0194DC, 2 functions.
 * Battle lights and battle variables. Split from text_draw_string (map pass 3); the file may continue
 * into battle_mind_create (not tested: that TU is being rewritten).
 * Workflow: docs/WORKFLOW.md. */
/* link: all */

#include "types.h"
#include <ninja.h>
#include <shinobi.h>

typedef Vec3f Vec3;

extern Uint32 menu_b_8C555CE8;

/* the battle lights, field_d_8C08A3CC[7] (entry 0 unused) */
typedef struct LightDef {
    int type;                /* 0x00: 0 off, 2 directional, 3 point */
    float r, g, b;           /* 0x04 */
    float x, y, z;           /* 0x10: direction or position */
    float near, far;         /* 0x1C: point light range */
} LightDef;

extern LightDef field_d_8C08A3CC[];
extern Int D_8C08A4C8[];

void battle_lights_setup(Vec3 *amb)
{
    int ang;
    LightDef *l;
    int i;
    int k;
    Int n;

    n = 0;
    l = field_d_8C08A3CC;
    for (i = 1; i < 7; i++) {
        if (field_d_8C08A3CC[i].type != 0) {
            n++;
        }
    }
    njCnkSetEasyMultiLight(n);
    njCnkSetEasyMultiAmbient(amb->x, amb->y, amb->z);
    ang = NJM_DEG_ANG(menu_b_8C555CE8);
    k = 0;
    for (i = 1; i < 7; i++) {
        l++;
        switch (l->type) {
        case 2:
            n = D_8C08A4C8[k++];
            njCnkSetEasyMultiLightVectorEx(n, l->x, l->y, l->z);
            njCnkSetEasyMultiLightColor(n, l->r, l->g, l->b);
            break;
        case 3:
            n = D_8C08A4C8[k++];
            njCnkSetEasyMultiLightPoint(n, l->x, l->y, l->z);
            njCnkSetEasyMultiLightRange(n, l->near, l->far);
            njCnkSetEasyMultiLightColor(n, l->r, l->g, l->b);
            break;
        }
    }
    njCnkSetEasyMultiLightMatrices();
}

extern short battle_b_8C2EBC44;
extern short battle_b_8C2EBA62;
extern short battle_b_8C2EBA60;
extern short battle_b_8C2EBAAC;
extern short battle_b_8C2EBA50;
extern short B_8C2EBCB4;
extern short battle_b_8C2EB9BE;
extern short battle_b_8C2EB9BC;
extern short battle_b_8C2EB9C0;
extern float B_8C2EBA58;
extern int battle_b_8C2EBA54;
extern char B_8C2EBA64[6];
extern char B_8C2EBA6A[6];
extern char battle_b_8C2EBA5C[];
extern char battle_b_8C2EB9B0[12];
extern short battle_b_8C2EBA88[18];
extern short battle_b_8C2EBAA8;
extern short B_8C2EBAAA;

void *memset(void *dst, int c, unsigned long n);
void battle_slots_reset(void *slots);

void battle_vars_reset(void)
{
    battle_b_8C2EBC44 = 0;
    battle_b_8C2EBA60 = battle_b_8C2EBA62 = -1;
    battle_b_8C2EBAAC = 0;
    battle_b_8C2EBA50 = 0;
    B_8C2EBCB4 = 0;
    battle_b_8C2EB9BE = 0;
    battle_b_8C2EB9BC = 0;
    battle_b_8C2EB9C0 = 0;
    B_8C2EBA58 = 1.0f;
    battle_b_8C2EBA54 = 0;
    memset(B_8C2EBA64, 0, 6);
    memset(B_8C2EBA6A, 0, 6);
    battle_slots_reset(battle_b_8C2EBA5C);
    memset(battle_b_8C2EB9B0, 0, 12);
    memset(battle_b_8C2EBA88, -1, 36);
    battle_b_8C2EBA88[0] = 39;
    battle_b_8C2EBA88[1] = 40;
    battle_b_8C2EBA88[2] = 41;
    battle_b_8C2EBA88[3] = 42;
    battle_b_8C2EBA88[4] = 43;
    battle_b_8C2EBA88[5] = 44;
    battle_b_8C2EBA88[6] = 45;
    battle_b_8C2EBA88[7] = 46;
    battle_b_8C2EBAA8 = 0;
    B_8C2EBAAA = 8;
}

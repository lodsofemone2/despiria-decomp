/* encounter_pick.c -- translation unit encounter_pick (encounter), 0x8C050EEC-0x8C0510D0, 5 functions.
 * Random encounters: the per-area encounter table and the step check. */

#include "types.h"

typedef struct EncEntry {
    u16 level;                  /* 0x0 */
    struct {
        u8 id;                  /* monster group */
        u8 rate;                /* percent */
    } mon[3];                   /* 0x2 */
    u16 steps;                  /* 0x8 */
} EncEntry;                     /* 10 bytes */

typedef struct EncPlayer {
    char pad00[0x28];
    int steps;                  /* 0x28 */
} EncPlayer;

extern EncEntry *B_8C2EF518;    /* encounter table of the current map */
extern int sc_b_8C2EBA28;       /* encounters enabled */
extern int B_8C2EBA24;          /* encounter area */
extern int B_8C2EBA2C;          /* step count at the last encounter */
extern EncPlayer *B_8C6F3838;

int rand(void);
int encounter_050fac(int area);
int encounter_050f84(int area);
int encounter_050fd4(int area);

int encounter_pick(int area)
{
    EncEntry *e;
    int i;
    int roll;
    int sum;

    e = B_8C2EF518 + area;
    roll = rand() % 100 + 1;
    sum = 0;
    for (i = 0; i < 3; i++) {
        sum += e->mon[i].rate;
        if (sum >= roll) {
            return e->mon[i].id;
        }
    }
    return 0;
}

int encounter_050f84(int area)
{
    return B_8C2EF518[area].level;
}

int encounter_050fac(int area)
{
    return B_8C2EF518[area].steps;
}

int encounter_050fd4(int area)
{
    int steps;
    float scale;

    steps = encounter_050fac(area) - 40;
    scale = 100.0f / encounter_050f84(area);
    return steps * 100 * scale;
}

/* NEAR 2: the original reloads the address of B_8C2EBA2C before "B_8C2EBA2C + 30" (r2) where
 * SHC reuses r3 from the "!= 0" test; no source form found yet (&&, nested if, goto, volatile). */
int encounter_check(void)
{
    int steps;
    int unused;

    if (sc_b_8C2EBA28 != 0) {
        if (rand() % encounter_050fd4(B_8C2EBA24) < 99) {
            steps = B_8C6F3838->steps;
            if (steps > 25 && steps <= encounter_050fac(B_8C2EBA24) - 15) {
                if (B_8C2EBA2C != 0 && steps <= B_8C2EBA2C + 30) {
                    return 0;
                }
                B_8C2EBA2C = steps;
                return 1;
            }
        }
    }
    return 0;
}
/* link: encounter_050fd4 */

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
/* the encounter globals at 8C2EBA24 as one struct: encounter_check reloads the pool word of
 * last_steps between the `!= 0` test and `+ 30`, which SHC does only for struct members */
typedef struct EncState {
    int area;                   /* 8C2EBA24 */
    int enabled;                /* 8C2EBA28 sc_b_8C2EBA28 */
    int last_steps;             /* 8C2EBA2C: step count at the last encounter */
} EncState;
extern EncState B_8C2EBA24;
extern EncPlayer *B_8C6F3838;

int rand(void);
int encounter_area_steps(int area);
int encounter_area_level(int area);
int encounter_roll_range(int area);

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

int encounter_area_level(int area)
{
    return B_8C2EF518[area].level;
}

int encounter_area_steps(int area)
{
    return B_8C2EF518[area].steps;
}

int encounter_roll_range(int area)
{
    int steps;
    float scale;

    steps = encounter_area_steps(area) - 40;
    scale = 100.0f / encounter_area_level(area);
    return steps * 100 * scale;
}

/* The encounter globals are struct members (map pass 3; as three ints NEAR 2, open problem 3). */
int encounter_check(void)
{
    int steps;
    int unused;

    if (B_8C2EBA24.enabled != 0) {
        if (rand() % encounter_roll_range(B_8C2EBA24.area) < 99) {
            steps = B_8C6F3838->steps;
            if (steps > 25 && steps <= encounter_area_steps(B_8C2EBA24.area) - 15) {
                if (B_8C2EBA24.last_steps != 0 && steps <= B_8C2EBA24.last_steps + 30) {
                    return 0;
                }
                B_8C2EBA24.last_steps = steps;
                return 1;
            }
        }
    }
    return 0;
}
/* link: all */

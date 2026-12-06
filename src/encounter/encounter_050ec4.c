/* encounter_050ec4.c -- translation unit encounter_050ec4 (encounter), 0x8C050EC4-0x8C050EEC, 1 function.
 * Its own file: encounter_pick after it only matches as the first function of a file. */

#include "types.h"
#include "task.h"

void tex_slot_free(int slot);

void encounter_shop_close(Task *task)
{
    int unused;

    tex_slot_free(31);
    task->update = NULL;
    task->user_ptr = task;
}

/* link: all */

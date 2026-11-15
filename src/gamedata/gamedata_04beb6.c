/* gamedata: fragment at 0x8C04BEB6 (sample-20). */

typedef struct GdEntry {
    short id;
    char pad02[60];
} GdEntry;                       /* 62 bytes */

typedef struct GdTable {
    char pad00[0x2E];
    unsigned short count;        /* 0x2E */
    short idx[83];               /* 0x30 */
    GdEntry entries[66];         /* 0xD6 */
} GdTable;

extern GdTable B_8C2EDFB0;

int gamedata_04beb6(int id)
{
    GdTable *t;
    int i;
    int unused;
    int k;

    t = &B_8C2EDFB0;
    for (i = 0; i < t->count; i++) {
        k = t->idx[i];
        if (k >= 0 && t->entries[k].id == id) {
            return i;
        }
    }
    return -1;
}

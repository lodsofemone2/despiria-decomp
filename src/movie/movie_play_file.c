/* movie: fragment at 0x8C072210 (sample-20). */

typedef struct MwPlyObj MwPlyObj;
typedef struct MwPlyVt {
    void (*f00)(MwPlyObj *ply);
    void (*f04)(MwPlyObj *ply);
    void (*f08)(MwPlyObj *ply);
    void (*f0c)(MwPlyObj *ply);
    void (*f10)(MwPlyObj *ply);
    void (*destroy)(MwPlyObj *ply);                 /* 0x14 */
    void (*start_fname)(MwPlyObj *ply, char *name); /* 0x18 */
    void (*stop)(MwPlyObj *ply);                    /* 0x1C */
    void (*f20)(MwPlyObj *ply);
    void (*f24)(MwPlyObj *ply);
    void (*set_loop)(MwPlyObj *ply, int on);        /* 0x28 */
    void (*f2c)(MwPlyObj *ply);
    void (*f30)(MwPlyObj *ply);
    void (*f34)(MwPlyObj *ply);
    void (*f38)(MwPlyObj *ply);
    void (*start_sj)(MwPlyObj *ply, int sj);        /* 0x3C */
} MwPlyVt;
struct MwPlyObj {
    MwPlyVt *vt;
};

typedef struct Movie {
    MwPlyObj *ply;           /* 0x000 */
    int cprm[7];             /* 0x004 */
    int type;                /* 0x020 */
    int f24;
    int f28;                 /* 0x028 */
    int f2c;                 /* 0x02C */
    int short_name;          /* 0x030 */
    int loop;                /* 0x034 */
    int f38;
    int f3c;                 /* 0x03C */
    int f40, f44;
    int f48;                 /* 0x048 */
    int f4c[46];
    int f104;                /* 0x104 */
} Movie;                     /* 0x108 */

extern Movie B_8C6F3628[];

void file_065f88(int kind);
MwPlyObj *mwPlyCreate(int *cprm);
int util_0734bc(char *name);
int strlen(char *s);
void movie_071ddc(int idx, int on);
void movie_071e04(int idx, int layer, float *quad);
void movie_071e48(int idx, int w, int h);
void movie_07271c(int idx, int on);
void lib_8c0c9a42(MwPlyObj *ply, int on);
int lib_8c0c6a0c(int file, int mode);
int lib_8c0c7e8c(MwPlyObj *ply);
int ADXF_GetFsizeSct(int adxf);
void ADXF_ReadSj32(int adxf, int nsct, int sj);

int movie_play_file(int idx, int kind, char *name)
{
    Movie *mv;
    int unused0;
    int unused1;
    int w;
    int h;

    mv = &B_8C6F3628[idx];
    if (kind == 13) {
        file_065f88(0);
    } else {
        file_065f88(kind);
    }
    if (mv->ply != 0) {
        mv->ply->vt->stop(mv->ply);
        mv->ply->vt->destroy(mv->ply);
    }
    mv->ply = mwPlyCreate(mv->cprm);
    if (mv->ply == 0) {
        return 0;
    }
    if (idx == 0) {
        float quad[5];

        if (util_0734bc(name) == '1') {
            w = 320;
            h = 192;
        } else {
            w = 320;
            h = 240;
        }
        if (strlen(name) <= 10) {
            mv->short_name = 1;
        } else {
            mv->short_name = 0;
        }
        movie_071ddc(idx, 1);
        quad[0] = (640 - w * 2) / 2;
        quad[1] = (480 - h * 2) / 2;
        quad[2] = w * 2;
        quad[3] = h * 2;
        quad[4] = -1000.0f;
        movie_071e04(idx, 0, quad);
    } else {
        w = h = 128;
    }
    if (mv->type == 3) {
        movie_071e48(idx, w, h);
    }
    lib_8c0c9a42(mv->ply, 1);
    if (kind == 13) {
        int adxf;
        int sj;

        adxf = lib_8c0c6a0c(12, 0);
        sj = lib_8c0c7e8c(mv->ply);
        ADXF_ReadSj32(adxf, ADXF_GetFsizeSct(adxf), sj);
        mv->ply->vt->start_sj(mv->ply, sj);
    } else {
        mv->ply->vt->start_fname(mv->ply, name);
    }
    mv->loop = 1;
    mv->ply->vt->set_loop(mv->ply, mv->loop);
    movie_07271c(idx, 0);
    mv->f48 = 0;
    mv->f2c = 1;
    mv->f28 = 0;
    mv->f3c = 0;
    mv->f104 = -50;
    return 1;
}

void movie_071ddc(int idx, int on)   /* placeholder: earlier in the same translation unit */
{
}

void movie_071e04(int idx, int layer, float *quad)   /* placeholder: earlier in the same translation unit */
{
}

void movie_071e48(int idx, int w, int h)   /* placeholder: earlier in the same translation unit */
{
}

void movie_07271c(int idx, int on)   /* placeholder: later in the same translation unit */
{
}

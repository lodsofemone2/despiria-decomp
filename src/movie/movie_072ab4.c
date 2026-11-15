/* movie_072ab4.c -- translation unit movie_072ab4 (movie), 0x8C072AB4-0x8C072DB8, 6 functions.
 * Split from sys_071bdc.c in map pass 5 (config/tu_overrides.csv: the file head gives movie_072ac0 its
 * r3 entry register / movie_072ca0 its own end pool). Workflow: docs/WORKFLOW.md. */
/* link: all */

#include "types.h"
#include "globals.h"
#include "pad.h"

typedef struct MvCam {
    float px, py, pz;        /* 0x00 */
    float rx;                /* 0x0C */
    float ry;                /* 0x10 */
    float dist;              /* 0x14 */
    float fov;               /* 0x18 */
} MvCam;

extern MvCam D_8C08C514;
void movie_072c7c(void);

/* movie_072ac0 matches only with this file starting at movie_072ab4: its first scratch register (r3)
 * is a file head's; after movie_072a86 (loop increment in r2) it started at r2 (was NEAR 218). */
void movie_072ab4(void)
{
    movie_072c7c();
}
void movie_072ac0(void)
{
    if (g_pad_work.cur->held & 0x40) {
        D_8C08C514.ry += 2.0f;
    }
    if (g_pad_work.cur->held & 0x80) {
        D_8C08C514.ry -= 2.0f;
    }
    if (D_8C08C514.ry >= 360.0f) {
        D_8C08C514.ry -= 360.0f;
    } else if (D_8C08C514.ry < 0.0f) {
        D_8C08C514.ry += 360.0f;
    }
    if (g_pad_work.cur->held & 0x10000) {
        if (g_pad_work.cur->held & 0x10) {
            D_8C08C514.dist -= 0.5f;
        }
        if (g_pad_work.cur->held & 0x20) {
            D_8C08C514.dist += 0.5f;
        }
        if (D_8C08C514.dist > 60.0f) {
            D_8C08C514.dist = 60.0f;
        } else if (D_8C08C514.dist < 15.0f) {
            D_8C08C514.dist = 15.0f;
        }
    } else {
        if (g_pad_work.cur->held & 0x10) {
            D_8C08C514.rx -= 2.0f;
        }
        if (g_pad_work.cur->held & 0x20) {
            D_8C08C514.rx += 2.0f;
        }
        if (D_8C08C514.rx > 60.0f) {
            D_8C08C514.rx = 60.0f;
        } else if (D_8C08C514.rx < -60.0f) {
            D_8C08C514.rx = -60.0f;
        }
    }
}
void movie_072bfc(float ry, float rx, float dist)
{
    MvCam *cam;

    cam = &D_8C08C514;
    cam->ry = ry;
    cam->rx = rx;
    cam->dist = dist;
}
void movie_072c3c(float x, float y, float z)
{
    MvCam *cam;

    cam = &D_8C08C514;
    cam->px = x;
    cam->py = y;
    cam->pz = z;
}
void movie_072c7c(void)
{
    movie_072bfc(0.0f, 0.0f, 30.0f);
    movie_072c3c(0.0f, 0.0f, 0.0f);
}
typedef struct MvPoint3 {
    float x, y, z;
} MvPoint3;

extern int movie_b_8C555CA0;
void njInitCamera(void *cam);
void njUnitMatrix(float *m);
void njRotateXYZ(float *m, int ax, int ay, int az);
void njCalcPoint(float *m, MvPoint3 *ps, MvPoint3 *pd);
void njTranslateCameraPosition(void *cam, float x, float y, float z);
void njPointCameraInterest(void *cam, float x, float y, float z);
void njSetCameraAngle(void *cam, int ang);
void njSetCamera(void *cam);

/* The file ends here: the final literal pool is dumped right after this function (in one file with
 * movie_072db8.. SHC deferred it to movie_072db8's first `bra`: was EQUIV). */
void movie_072ca0(void)
{
    MvCam *cam;
    MvPoint3 unused;
    float mtx[16];
    MvPoint3 v;
    MvPoint3 p;

    cam = &D_8C08C514;
    njInitCamera(&movie_b_8C555CA0);
    njUnitMatrix(mtx);
    njRotateXYZ(mtx, (int)(cam->rx * 65536.0f / 360.0f), (int)(cam->ry * 65536.0f / 360.0f), 0);
    v.x = v.y = 0.0f;
    v.z = cam->dist;
    njCalcPoint(mtx, &v, &p);
    njTranslateCameraPosition(&movie_b_8C555CA0, p.x, p.y, p.z);
    njPointCameraInterest(&movie_b_8C555CA0, cam->px, cam->py, cam->pz);
    njSetCameraAngle(&movie_b_8C555CA0, (int)(cam->fov * 65536.0f / 360.0f));
    njSetCamera(&movie_b_8C555CA0);
}

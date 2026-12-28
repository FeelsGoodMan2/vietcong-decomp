// logs.dll: one tick of a collision object against the static and dynamic geometry.
#include <string.h>
#include <math.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
};

struct s_sphere {
    c_Vector3 m_pos;
    float m_r;
};

struct c_cface {
public:
    c_Vector3 m_v[3];
    int _24[10];
};

struct s_COLfaces {
    c_cface m_f[10000];
    ~s_COLfaces() {}
};

struct s_COLspheres {
    s_sphere m_s[256];
    ~s_COLspheres() {}
};

class c_PHS_do {
public:
    int _00[4];
    unsigned char m_10;         // +0x10
};

struct s_NOD {
    int _00[2];
    char m_name[64];            // +0x08
    int _48[17];
    c_PHS_do *m_do;             // +0x8c
};

struct s_COL_obj {
    ulong m_flags;              // +0x00
    ulong m_n;                  // +0x04
    s_sphere *m_sph;            // +0x08
    c_Vector3 m_pos;            // +0x0c
    c_Vector3 m_speed;          // +0x18
};

struct s_COL_past_info;

struct s_COM_COL_sphdo {
    int _00[9];
    s_sphere m_bound;           // +0x24
};

// movement of an object of several spheres
struct s_COL_multi {
    ulong m_n;                  // +0x00
    s_sphere m_sph[5];          // +0x04
    c_Vector3 m_dir;            // +0x54
    c_Vector3 m_pos;            // +0x60  result
    c_Vector3 m_speed;          // +0x6c  result
    ulong m_nFace;              // +0x78
    c_cface **m_face;           // +0x7c
    ulong m_first[5];           // +0x80  faces of each sphere
    ulong m_end[5];             // +0x94
    ulong m_nDyn;               // +0xa8
    s_sphere **m_dyn;           // +0xac
    void **m_dynObj;            // +0xb0
    float m_dt;                 // +0xb4
    float m_t;                  // +0xb8
};

// the same for a single sphere
struct s_COL_single {
    s_sphere m_sph;             // +0x00
    c_Vector3 m_dir;            // +0x10
    ulong m_nFace;              // +0x1c
    c_cface **m_face;           // +0x20
    ulong m_nDyn;               // +0x24
    s_sphere **m_dyn;           // +0x28
    int _2c;
    float m_t;                  // +0x30
    c_Vector3 m_pos;            // +0x34  result
    c_Vector3 m_speed;          // +0x40  result
};

class c_COM_FaceOctTree {
public:
    void GetSphere(c_Vector3 *pos, float r, c_cface **out, ulong *n); // 0x1003c770
};

extern c_cface *g_1025fd08[10000];
extern s_sphere *g_10269a58[];
extern c_COM_FaceOctTree g_10269e58;
extern c_COM_FaceOctTree g_10275350;
extern void *g_102753d8[];
extern s_NOD *g_103384b8[];

void COM_message(char *fmt, ...); // 0x101383a0
void LOG_10035450(s_COL_single *info, s_COL_past_info *past); // 0x10035450
void LOG_10036910(s_COL_multi *info, s_COL_past_info *past); // 0x10036910
void COM_COL_SphDO_GetSpheres(s_sphere *s, s_COM_COL_sphdo *skip, s_sphere **out, ulong *n); // 0x10038550
void PHS_GetObjects(s_sphere *s, s_NOD **out, ulong *n, ulong f); // 0x100a3770
ulong PHS_GetObjectFacesCollidingSphere(c_PHS_do *p, s_sphere *s, c_cface *f, ulong n); // 0x100a3a50
int PHS_GetObjectColSphere(c_PHS_do *p, s_sphere *s); // 0x100a3be0
int PHS_GetObjectGhostFlag(c_PHS_do *p); // 0x100a3d20
int PHS_IsObjectWithZeroWeight(c_PHS_do *p); // 0x100a3d90

inline c_Vector3 V_Add(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline c_Vector3 V_Mul(float k, const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = k * a.x;
    r.y = k * a.y;
    r.z = k * a.z;
    return r;
}

inline float V_Len(const c_Vector3 &a)
{
    return (float)sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
}

// STUB: LOGS 0x100386c0 register and slot order
void COL_OBJ_DoTick(s_COL_obj *ob, float dt, s_COL_past_info *past, float k, s_COM_COL_sphdo *sphdo, char *name)
{
    static s_COLfaces s_faces; // 0x102767f0
    static s_COLspheres s_dyn; // 0x102757d8
    switch (ob->m_n) {
    default: {
        s_COL_multi info;
        info.m_n = ob->m_n;
        int tries = 3;
        ulong nFaces;
        for (;;) {
            unsigned int i;
            {
                c_Vector3 p = ob->m_pos;
                for (i = 0; i < ob->m_n; i++) {
                    info.m_sph[i] = ob->m_sph[i];
                    info.m_sph[i].m_pos.x = p.x + info.m_sph[i].m_pos.x;
                    info.m_sph[i].m_pos.y = p.y + info.m_sph[i].m_pos.y;
                    info.m_sph[i].m_pos.z = p.z + info.m_sph[i].m_pos.z;
                }
            }
            ulong n = 0x100;
            info.m_dir = V_Mul(dt, ob->m_speed);
            COM_COL_SphDO_GetSpheres(&sphdo->m_bound, sphdo, g_10269a58, &n);
            info.m_dyn = g_10269a58;
            info.m_nDyn = n;
            info.m_dynObj = g_102753d8;
            if (n)
                memset(g_102753d8, 0, n * 4);

            nFaces = 0;
            ulong nDynFace = 0;
            for (i = 0; i < ob->m_n; i++) {
                s_sphere s;
                s.m_pos = V_Add(info.m_sph[i].m_pos, V_Mul(0.5f, info.m_dir));
                s.m_r = V_Len(info.m_dir) * 0.5f + info.m_sph[i].m_r;
                ulong cnt = 10000 - nFaces;
                info.m_first[i] = nFaces;
                g_10269e58.GetSphere(&s.m_pos, s.m_r, &g_1025fd08[nFaces], &cnt);
                ulong c1 = cnt;
                cnt = 10000 - nFaces - c1;
                g_10275350.GetSphere(&s.m_pos, s.m_r, &g_1025fd08[nFaces + c1], &cnt);
                cnt += c1;
                nFaces += cnt;

                n = 500;
                PHS_GetObjects(&s, g_103384b8, &n, 0);
                s_sphere *ds = s_dyn.m_s;
                for (ulong j = 0; j < n; j++) {
                    if (g_103384b8[j]->m_do->m_10 & 1)
                        continue;
                    if (PHS_GetObjectGhostFlag(g_103384b8[j]->m_do)
                        && !PHS_IsObjectWithZeroWeight(g_103384b8[j]->m_do))
                        continue;
                    if (PHS_GetObjectColSphere(g_103384b8[j]->m_do, ds)) {
                        g_10269a58[info.m_nDyn] = ds;
                        info.m_dynObj[info.m_nDyn] = g_103384b8[j]->m_do;
                        info.m_nDyn++;
                        ds++;
                    } else {
                        c_cface *f = &s_faces.m_f[nDynFace];
                        ulong nf = PHS_GetObjectFacesCollidingSphere(g_103384b8[j]->m_do, &s, f,
                                                                     10000 - nDynFace);
                        if (nFaces + nf > 10000) {
                            COM_message("COL_OBJ_DoTick(%s) failed: S DO [%s][%d / %d] (%2.2f,%2.2f,%2.2f /  %2.2f)",
                                        name, g_103384b8[j]->m_name, nFaces, nf, s.m_pos.x, s.m_pos.y, s.m_pos.z,
                                        s.m_r);
                            goto done;
                        }
                        for (ulong c = 0; c < nf; c++)
                            g_1025fd08[nFaces + c] = &f[c];
                        nFaces += nf;
                        nDynFace += nf;
                    }
                }
                info.m_end[i] = nFaces;
            }
        done:
            info.m_nFace = nFaces;
            info.m_face = g_1025fd08;
            info.m_dt = dt;
            info.m_t = dt * k;
            if (nFaces <= 999)
                break;
            if (--tries == 0) {
                COM_message("s_COL_obj::DoTick() [%s] : info2.faces>999\nfaces: %d\npos: %2.2f %2.2f %2.2f\nspeed: %2.2f %2.2f %2.2f\ntime: %2.3f",
                            name, nFaces, ob->m_pos.x, ob->m_pos.y, ob->m_pos.z, ob->m_speed.x, ob->m_speed.y,
                            ob->m_speed.z, dt);
                info.m_nFace = 999;
                break;
            }
            dt = dt * 0.7f * (1000.0f / nFaces);
        }
        LOG_10036910(&info, past);
        ob->m_pos = V_Sub(info.m_pos, ob->m_sph->m_pos);
        ob->m_speed = info.m_speed;
        break;
    }
    case 1: {
        s_COL_single info;
        c_Vector3 p = V_Add(ob->m_pos, ob->m_sph->m_pos);
        info.m_sph.m_pos = p;
        info.m_sph.m_r = ob->m_sph->m_r;
        ulong cnt = 10000;
        info.m_dir = V_Mul(dt, ob->m_speed);
        info.m_nDyn = 0;
        info.m_dyn = g_10269a58;
        s_sphere s;
        s.m_pos = V_Add(p, V_Mul(0.5f, info.m_dir));
        s.m_r = V_Len(info.m_dir) * 0.5f + info.m_sph.m_r;
        g_10269e58.GetSphere(&s.m_pos, s.m_r, g_1025fd08, &cnt);
        ulong c1 = cnt;
        cnt = 10000 - c1;
        g_10275350.GetSphere(&s.m_pos, s.m_r, &g_1025fd08[c1], &cnt);
        cnt += c1;

        ulong n = 500;
        PHS_GetObjects(&s, g_103384b8, &n, 0);
        ulong nDynFace = 0;
        s_sphere *ds = s_dyn.m_s;
        for (ulong j = 0; j < n; j++) {
            if (g_103384b8[j]->m_do->m_10 & 1)
                continue;
            if (PHS_GetObjectGhostFlag(g_103384b8[j]->m_do)
                && !PHS_IsObjectWithZeroWeight(g_103384b8[j]->m_do))
                continue;
            if (PHS_GetObjectColSphere(g_103384b8[j]->m_do, ds)) {
                info.m_dyn[info.m_nDyn] = ds;
                info.m_nDyn++;
                ds++;
            } else {
                c_cface *f = &s_faces.m_f[nDynFace];
                ulong nf = PHS_GetObjectFacesCollidingSphere(g_103384b8[j]->m_do, &s, f, 10000 - nDynFace);
                if (cnt + nf > 10000) {
                    COM_message("COL_OBJ_DoTick(%s) failed: S DO [%s][%d / %d] (%2.2f,%2.2f,%2.2f /  %2.2f)",
                                name, g_103384b8[j]->m_name, cnt, nf, s.m_pos.x, s.m_pos.y, s.m_pos.z, s.m_r);
                    break;
                }
                for (ulong c = 0; c < nf; c++)
                    g_1025fd08[cnt + c] = &f[c];
                cnt += nf;
                nDynFace += nf;
            }
        }
        info.m_t = dt * k;
        info.m_nFace = cnt;
        info.m_face = g_1025fd08;
        LOG_10035450(&info, past);
        ob->m_pos = V_Sub(info.m_pos, ob->m_sph->m_pos);
        ob->m_speed = info.m_speed;
        break;
    }
    case 0:
        COM_message("COL_OBJ_DoTick : ob->spheres==0");
        break;
    }
}

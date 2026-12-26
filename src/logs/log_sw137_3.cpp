// logs.dll: physics engine, removal of degenerated triangles from a new object's meshes.
#include "log_phs.h"

struct s_PHS_testTri { c_Vector3 v[3]; };

struct s_PHS_named { int _00[2]; char m_name[80]; };

struct s_PHS_CreateDO {
    int _00[2];
    s_PHS_named *m_8;           // +0x08  scene object, only its name is used here
    int _0c[9];
    unsigned int m_30;          // +0x30  collision triangles
    s_PHS_testTri *m_34;        // +0x34
    int _38[2];
    unsigned int m_40;          // +0x40  missile triangles
    s_PHS_testTri *m_44;        // +0x44
};

void LG(unsigned long lvl, char *fmt, ...); // 0x10138220

static inline float LenSqT(const c_Vector3 &a) { return a.x * a.x + a.y * a.y + a.z * a.z; }

static inline c_Vector3 SubT(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

// STUB: LOGS 0x100a2510 order of the two counter slots and index operand order
void M_100a2510(s_PHS_CreateDO *p)
{
    unsigned int num = 0;
    unsigned int i;
    for (i = 0; i < p->m_30; i++) {
        s_PHS_testTri *t = &p->m_34[i];
        c_Vector3 a = SubT(t->v[1], t->v[0]);
        c_Vector3 b = SubT(t->v[2], t->v[1]);
        c_Vector3 c = SubT(t->v[0], t->v[2]);
        if (LenSqT(a) < 0.000001f || LenSqT(b) < 0.000001f || LenSqT(c) < 0.000001f) {
            p->m_34[i].v[0] = p->m_34[p->m_30 - 1].v[0];
            p->m_34[i].v[1] = p->m_34[p->m_30 - 1].v[1];
            p->m_34[i].v[2] = p->m_34[p->m_30 - 1].v[2];
            p->m_30--;
            num++;
            i--;
        }
    }
    if (num > 0)
        LG(1, "PHS_DO_CreateTest(): %d Degenerated col triangles in object %s", num, p->m_8->m_name);
    num = 0;
    for (i = 0; i < p->m_40; i++) {
        s_PHS_testTri *t = &p->m_44[i];
        c_Vector3 a = SubT(t->v[1], t->v[0]);
        c_Vector3 b = SubT(t->v[2], t->v[1]);
        c_Vector3 c = SubT(t->v[0], t->v[2]);
        if (LenSqT(a) < 0.000001f || LenSqT(b) < 0.000001f || LenSqT(c) < 0.000001f) {
            p->m_44[i].v[0] = p->m_44[p->m_40 - 1].v[0];
            p->m_44[i].v[1] = p->m_44[p->m_40 - 1].v[1];
            p->m_44[i].v[2] = p->m_44[p->m_40 - 1].v[2];
            p->m_40--;
            num++;
            i--;
        }
    }
    if (num > 0)
        LG(1, "PHS_DO_CreateTest(): %d Degenerated mis triangles in object %s", num, p->m_8->m_name);
}

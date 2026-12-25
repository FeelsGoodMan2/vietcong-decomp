// logs.dll: turning the bones of a skeleton after the points of an animation.
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};

struct s_NOD;

struct s_SKEframe {
    int _00[7];
    c_Vector3 m_1c;             // +0x1c
    c_Vector3 m_28;             // +0x28
    int _34[14];
};

// one track; size and place of the points depend on the kind of the track
struct s_SKEtrack {
    unsigned char m_flags;      // +0x00
    int _04[13];
    c_Vector3 m_38;             // +0x38
    c_Vector3 m_44;             // +0x44
    int _50[2];
    int m_58;                   // +0x58
    int _5c;
    s_SKEframe *m_60;           // +0x60
};

struct s_SKEtracks {
    s_SKEtrack *m_0;            // +0x00
    s_SKEtrack *m_4;            // +0x04
    s_SKEtrack *m_8;            // +0x08
    s_SKEtrack *m_c;            // +0x0c
};

// node with its place at +0x4c
struct s_SKEplace {
    int _00[19];
    c_Vector3 m_4c;             // +0x4c
};

struct s_SKEbones {
    int _00[2];
    s_NOD *m_8;                 // +0x08
    int _0c[4];
    s_NOD *m_1c;                // +0x1c
    int _20[14];
    s_SKEplace *m_58;           // +0x58
    s_NOD *m_5c;                // +0x5c
};

struct s_SKEobj {
    int _00[7];
    s_SKEbones *m_1c;           // +0x1c
};

static inline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

#define ABS(a) ((a) < 0.0f ? -(a) : (a))

class c_LOG_10059190 {
public:
    int _00[4];
    s_SKEtracks *m_10;          // +0x10
    s_SKEobj **m_14;            // +0x14
    int _18[2];
    float m_20;                 // +0x20
    int _24[9];
    c_Vector3 *m_48;            // +0x48

    void M_10059190(s_NOD *nod, c_Vector3 *from, c_Vector3 *to); // 0x10059190
    void M_1005a230(int kind); // 0x1005a230
};

// STUB: LOGS 0x1005a230 scheduling of the vector temporaries; emutest OK
void c_LOG_10059190::M_1005a230(int kind)
{
    switch (kind) {
    case 0: {
        s_SKEtrack *t = m_10->m_0;
        if (t->m_flags & 1) {
            s_SKEframe *f = &t->m_60[t->m_58];
            c_Vector3 d = V_Sub(f->m_28, f->m_1c);
            c_Vector3 *p = m_48;
            p->x += d.x;
            p->y += d.y;
            p->z += d.z;
            m_20 += ABS(d.x) + ABS(d.y) + ABS(d.z);
        }
        break;
    }
    case 1: {
        s_SKEtrack *t = m_10->m_4;
        if (t->m_flags & 1) {
            c_Vector3 from = V_Sub(t->m_38, *m_48);
            c_Vector3 to = V_Sub(t->m_44, *m_48);
            M_10059190((s_NOD *)(*m_14)->m_1c->m_58, &from, &to);
            c_Vector3 d = V_Sub(t->m_38, t->m_44);
            m_20 += ABS(d.x) + ABS(d.y) + ABS(d.z);
        }
        break;
    }
    case 3: {
        s_SKEtrack *t = m_10->m_c;
        if (t->m_flags & 1) {
            c_Vector3 from = V_Sub(t->m_38, (*m_14)->m_1c->m_58->m_4c);
            c_Vector3 to = V_Sub(t->m_44, (*m_14)->m_1c->m_58->m_4c);
            M_10059190((*m_14)->m_1c->m_5c, &from, &to);
            c_Vector3 d = V_Sub(t->m_38, t->m_44);
            m_20 += ABS(d.x) + ABS(d.y) + ABS(d.z);
        }
        break;
    }
    case 2: {
        s_SKEtrack *t = m_10->m_8;
        if (t->m_flags & 1) {
            c_Vector3 from = V_Sub(t->m_60[t->m_58].m_1c, *m_48);
            c_Vector3 to = V_Sub(t->m_60[t->m_58].m_28, *m_48);
            M_10059190((*m_14)->m_1c->m_8, &from, &to);
            M_10059190((*m_14)->m_1c->m_1c, &from, &to);
            s_SKEframe *f = &t->m_60[t->m_58];
            c_Vector3 d = V_Sub(f->m_1c, f->m_28);
            m_20 += ABS(d.x) + ABS(d.y) + ABS(d.z);
        }
        break;
    }
    }
}

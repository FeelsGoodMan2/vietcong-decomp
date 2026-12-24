// logs.dll: swinging / falling segments of one node of the inverse kinematics object.
typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3 operator-(c_Vector3 b) const { c_Vector3 r; r.x = x - b.x; r.y = y - b.y; r.z = z - b.z; return r; }
    c_Vector3 operator+(c_Vector3 b) const { c_Vector3 r; r.x = x + b.x; r.y = y + b.y; r.z = z + b.z; return r; }
    c_Vector3 operator*(float f) const { c_Vector3 r; r.x = x * f; r.y = y * f; r.z = z * f; return r; }
};

struct c_cface {
    c_Vector3 m_v[3];           // +0x00
    c_Vector3 m_n;              // +0x24
};

int CALC_InterSphereMovCface(c_Vector3 *a, c_Vector3 *b, float r, c_cface *f, float *t, c_Vector3 *v, int *k); // 0x10028d30

struct s_IKSeg {                // 0x6c
    int m_0;                    // +0x00
    int _04[3];
    c_Vector3 m_10;             // +0x10
    c_Vector3 m_1c;             // +0x1c
    c_Vector3 m_28;             // +0x28
    c_Vector3 m_34;             // +0x34
    float m_40;                 // +0x40
    float m_44;                 // +0x44
    float m_48;                 // +0x48
    int m_4c;
    float m_50;                 // +0x50
    c_Vector3 m_54;             // +0x54
    c_Vector3 m_60;             // +0x60
};

struct s_IKRope {
    int m_0;                    // +0x00
    float m_4;                  // +0x04
    c_Vector3 m_8;              // +0x08
    c_Vector3 m_14;             // +0x14
    int _20[3];
    c_Vector3 m_2c;             // +0x2c
    c_Vector3 m_38;             // +0x38
    c_Vector3 m_44;             // +0x44
    float m_50;                 // +0x50
    float m_54;                 // +0x54
    unsigned int m_58;          // +0x58
    unsigned int m_n;           // +0x5c
    s_IKSeg *m_seg;             // +0x60
};

struct s_IKRopes {
    int _00[4];
    s_IKRope **m_10;            // +0x10
    int m_14;                   // +0x14
    float m_18;                 // +0x18

    int M_10059870(int idx, c_cface **faces, unsigned int nFaces, int use);
};

// STUB: LOGS 0x10059870 register allocation (this/index/node in other registers); emutest OK
int s_IKRopes::M_10059870(int idx, c_cface **faces, unsigned int nFaces, int use)
{
    s_IKRope *r = m_10[idx];
    s_IKSeg *s = r->m_seg;
    r->m_4 = 1.0f;
    r->m_0 &= ~1;
    int hit = 0;
    float w;
    for (unsigned int i = 0; i < r->m_n; i++, s++) {
        s->m_0 &= ~1;
        c_Vector3 d;
        if (use)
            d = s->m_34 - s->m_10;
        else {
            d = s->m_1c - s->m_10;
            if (idx == 0)
                d.z += r->m_50;
            else
                d.z += s->m_48;
        }
        float best = 1.0f;
        float t;
        c_Vector3 v;
        unsigned int j;
        for (j = 0; j < nFaces; j++) {
            int k;
            if (CALC_InterSphereMovCface(&s->m_10, &d, s->m_40, faces[j], &t, &v, &k)) {
                if (t < 0.0f)
                    t = 0.0f;
                else if (t == 1.0f)
                    continue;
                if (t < best) {
                    s->m_50 = t;
                    w = s->m_48;
                    s->m_54 = v;
                    s->m_60 = faces[j]->m_n;
                    s->m_0 |= 1;
                    best = t;
                    hit = 1;
                }
            }
        }
        if (best < r->m_4) {
            s->m_44 = 0;
            r->m_0 |= 1;
            r->m_58 = i;
            r->m_4 = t;
            r->m_8 = v;
            r->m_14 = faces[j]->m_n;
        } else {
            s->m_44 -= m_18 * 0.981f;
            s->m_48 += s->m_44 * m_18;
        }
    }
    if (r->m_0 & 1) {
        float k = r->m_4 * 0.9f;
        r->m_54 = 0;
        s_IKSeg *g = r->m_seg;
        for (unsigned int n = 0; n < r->m_n; n++, g++) {
            c_Vector3 d = g->m_1c - g->m_10;
            d.z += r->m_50;
            c_Vector3 q;
            q.x = d.x * k + g->m_10.x;
            float ky = d.y * k;
            float kz = d.z * k;
            q.y = ky + g->m_10.y;
            q.z = kz + g->m_10.z;
            g->m_28 = q;
            g->m_0 |= 1;
        }
        r->m_44 = r->m_38 - r->m_2c;
        r->m_44.z += w;
        r->m_44.x *= k;
        r->m_44.y *= k;
        r->m_44.z *= k;
        r->m_44 = r->m_2c + r->m_44;
    } else {
        r->m_54 -= m_18 * 0.981f;
    }
    r->m_50 += m_18 * r->m_54;
    return hit;
}

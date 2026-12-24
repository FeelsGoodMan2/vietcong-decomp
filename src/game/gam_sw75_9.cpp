// object animation: transform of one animated node at time t (0..1)
#include <math.h>
#include <string.h>

class c_Matrix;
struct s_GAM_quat { float w, x, y, z; };
struct s_GAM_mtx { float m[16]; };
void GAM_QuatSlerp(s_GAM_quat *a, s_GAM_quat *b, float t, s_GAM_quat *out); // 0x100332e0
void GAM_QuatToMtx(s_GAM_quat *q, s_GAM_mtx *m);    // 0x10033410

class c_GAM_mat44 {
public:
    void Identity();                                // 0x10029b70
    float m[16];
};
class c_GAM_mtx4 {
public:
    c_GAM_mtx4 operator*(const c_GAM_mtx4 &b) const; // 0x10033f80
    void Ident()
    {
        memset(this, 0, sizeof(*this));
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    }
    float m[4][4];
};

struct s_ED_key5 { int m_0; int m_t; float x, y, z; };
struct s_ED_key6 { int m_0; int m_t; float x, y, z, w; };
struct s_ED_animHdr { int _00[5]; int m_start; int m_18; int m_len; };
struct s_ED_anim { s_ED_animHdr *m_hdr; };
class c_ED_anims {
public:
    int SampleA(unsigned int i, int t, s_ED_key5 *out); // 0x10034220
    int SampleR(unsigned int i, int t, s_ED_key6 *out); // 0x100343b0
};
class c_ED_anim {
public:
    int GetKey(unsigned int i, int t, s_ED_key5 *out); // 0x10034580
};

class c_GAM_manm {
public:
    int Func_10033970(int idx, float t, c_Matrix *m, int n); // 0x10033970
    s_ED_anim **m_items;
    int _04;
    unsigned int m_num;
};

// STUB: GAME 0x10033970 matrix locals overlap (frame 0x1b8 vs 0x200); logic complete
int c_GAM_manm::Func_10033970(int idx, float t, c_Matrix *m, int n)
{
    if ((unsigned int)idx >= m_num)
        return 0;
    s_ED_animHdr *h = m_items[idx]->m_hdr;
    float ft = (float)h->m_len * t + h->m_start;
    int a = (int)floor(ft);
    int b = (int)ceil(ft);
    float f = ft - a;

    c_GAM_mtx4 mp;
    if (n & 1) {
        s_ED_key5 k0, k1;
        int ra = ((c_ED_anims *)this)->SampleA(idx, a, &k0);
        int rb = ((c_ED_anims *)this)->SampleA(idx, b, &k1);
        float x0 = k0.x, y0 = k0.y, z0 = k0.z;
        float x1 = k1.x, y1 = k1.y, z1 = k1.z;
        if (ra && rb) {
            mp.Ident();
            mp.m[3][0] = x0 + (x1 - x0) * f;
            mp.m[3][1] = y0 + (y1 - y0) * f;
            mp.m[3][2] = z0 + (z1 - z0) * f;
        } else if (ra) {
            mp.Ident();
            mp.m[3][0] = x0;
            mp.m[3][1] = y0;
            mp.m[3][2] = z0;
        } else if (rb) {
            ((c_GAM_mat44 *)&mp)->Identity();
            mp.m[3][0] = x1;
            mp.m[3][1] = y1;
            mp.m[3][2] = z1;
        } else
            mp.Ident();
    } else
        mp.Ident();

    c_GAM_mtx4 mr;
    if (n & 2) {
        s_ED_key6 k0, k1;
        int ra = ((c_ED_anims *)this)->SampleR(idx, a, &k0);
        int rb = ((c_ED_anims *)this)->SampleR(idx, b, &k1);
        s_GAM_quat q0, q1, q;
        q0.w = k0.w;
        q0.x = k0.x;
        q0.y = k0.y;
        q0.z = k0.z;
        q1.w = k1.w;
        q1.x = k1.x;
        q1.y = k1.y;
        q1.z = k1.z;
        if (ra && rb) {
            GAM_QuatSlerp(&q0, &q1, f, &q);
            float l = 1.0f / (float)sqrt(q.z * q.z + q.y * q.y + q.x * q.x + q.w * q.w);
            q.w *= l;
            q.x *= l;
            q.y *= l;
            q.z *= l;
            GAM_QuatToMtx(&q, (s_GAM_mtx *)&mr);
        } else if (ra)
            GAM_QuatToMtx(&q0, (s_GAM_mtx *)&mr);
        else if (rb)
            GAM_QuatToMtx(&q1, (s_GAM_mtx *)&mr);
        else
            mr.Ident();
    } else
        mr.Ident();

    c_GAM_mtx4 ms;
    if (n & 4) {
        s_ED_key5 k0, k1;
        int ra = ((c_ED_anim *)this)->GetKey(idx, a, &k0);
        int rb = ((c_ED_anim *)this)->GetKey(idx, b, &k1);
        float x0 = k0.x, y0 = k0.y, z0 = k0.z;
        float x1 = k1.x, y1 = k1.y, z1 = k1.z;
        if (ra && rb) {
            memset(&ms, 0, sizeof(ms));
            ms.m[3][3] = 1.0f;
            ms.m[0][0] = x0 + (x1 - x0) * f;
            ms.m[1][1] = y0 + (y1 - y0) * f;
            ms.m[2][2] = z0 + (z1 - z0) * f;
        } else if (ra) {
            memset(&ms, 0, sizeof(ms));
            ms.m[0][0] = x0;
            ms.m[1][1] = y0;
            ms.m[2][2] = z0;
            ms.m[3][3] = 1.0f;
        } else if (rb) {
            memset(&ms, 0, sizeof(ms));
            ms.m[0][0] = x1;
            ms.m[1][1] = y1;
            ms.m[2][2] = z1;
            ms.m[3][3] = 1.0f;
        } else
            ms.Ident();
    } else
        ms.Ident();

    *(c_GAM_mtx4 *)m = ms * mr * mp;
    return 1;
}

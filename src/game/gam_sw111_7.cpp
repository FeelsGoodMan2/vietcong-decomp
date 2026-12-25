// Camera animation: the view at a time between two frames.
#include <math.h>

class c_Vector3 {
public:
    c_Vector3() {}
    c_Vector3 operator+(c_Vector3 v) const;         // 0x10020a10
    c_Vector3 operator-(c_Vector3 v) const;         // 0x100249b0
    c_Vector3 Cross(c_Vector3 v) const;             // 0x10024fc0
    void Normalize();                               // 0x10025020
    float x, y, z;
};
c_Vector3 GAM_VecScale(float s, const c_Vector3 &v); // 0x10020f80

// inline copies of the functions above
__forceinline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
__forceinline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
__forceinline c_Vector3 V_Scale(float s, const c_Vector3 &v)
{
    c_Vector3 r;
    r.x = v.x * s;
    r.y = v.y * s;
    r.z = v.z * s;
    return r;
}
__forceinline c_Vector3 V_Cross(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = b.z * a.y - b.y * a.z;
    r.y = b.x * a.z - b.z * a.x;
    r.z = b.y * a.x - b.x * a.y;
    return r;
}
__forceinline float V_Len(float x, float y, float z) { return (float)sqrt(x * x + y * y + z * z); }
__forceinline void V_Normalize(c_Vector3 *v)
{
    float l = V_Len(v->x, v->y, v->z);
    if (l > 0.0f) {
        float inv = 1.0f / l;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

class c_GAM_self { public: c_GAM_self(); };         // 0x100256e0
struct s_GAM_par20 : c_GAM_self {
    c_Vector3 m_dir, m_up;
    float m_fov;
    int _1c;
};
struct s_GAM_mtl30 { int m_t; c_Vector3 m_pos; s_GAM_par20 m_10; };
struct s_GAM_key5 { int m_t; c_Vector3 m_04; float m_10; };
struct s_GUI_k30;
class c_GUI_track { public: int Sample(int t, s_GUI_k30 *out); }; // 0x10026a50
class c_ED_tracks { public: int SampleKey(int t, s_GAM_mtl30 *out, s_GAM_key5 *k); }; // 0x10026b40

struct s_GAM_range {
    int _000[0x62];
    int m_188;                                      // first frame
    int m_18c;
    int _190[3];
    float m_19c;                                    // frames per second
    int _1a0;
    int m_1a4;                                      // kind of the animation
};
struct s_GAM_viewKey { c_Vector3 m_pos, m_dir, m_up; float m_fov; };

__forceinline int GAM_FrameLo(s_GAM_range *r, float t)
{
    int s = r->m_188;
    return s + (int)floor((double)r->m_19c * t);
}
__forceinline int GAM_FrameHi(s_GAM_range *r, float t)
{
    int s = r->m_188;
    return s + (int)ceil((double)r->m_19c * t);
}

// out: view, extra: value of the second track (kind 2) or 0. Returns 1 if the later frame exists.
// STUB: GAME 0x10032460 frame size and operand order of the interpolation
int GAM_RangeSample(s_GAM_range *r, float t, float *out, int extra)
{
    s_GAM_mtl30 a, b, u0, u1, u2;
    s_GAM_key5 ka, kb;
    int res;                                        // undefined for other kinds, as in the original
    int lo, hi;
    float f;
    s_GAM_viewKey *o = (s_GAM_viewKey *)out;
    c_Vector3 *e = (c_Vector3 *)extra;

    if (!r || !o)
        return 0;
    switch (r->m_1a4) {
    case 2: {
        lo = GAM_FrameLo(r, t);
        hi = GAM_FrameHi(r, t);
        f = r->m_188 + (float)((double)r->m_19c * t) - lo;
        ((c_ED_tracks *)r)->SampleKey(lo, &a, &ka);
        res = ((c_ED_tracks *)r)->SampleKey(hi, &b, &kb);
        o->m_pos = V_Add(a.m_pos, V_Scale(f, V_Sub(b.m_pos, a.m_pos)));
        o->m_dir = a.m_10.m_dir + V_Scale(f, V_Sub(b.m_10.m_dir, a.m_10.m_dir));
        o->m_up = a.m_10.m_up + GAM_VecScale(f, b.m_10.m_up - a.m_10.m_up);
        c_Vector3 right = o->m_dir.Cross(o->m_up);
        o->m_up = right.Cross(o->m_dir);
        o->m_dir.Normalize();
        o->m_up.Normalize();
        o->m_fov = (b.m_10.m_fov - a.m_10.m_fov) * f + a.m_10.m_fov;
        if (e)
            *e = ka.m_04 + GAM_VecScale(f, kb.m_04 - ka.m_04);
        break;
    }
    case 1: {
        lo = r->m_188;
        lo += (int)floor((double)r->m_19c * t);
        hi = r->m_188;
        hi += (int)ceil((double)r->m_19c * t);
        f = (float)((double)r->m_19c * t + r->m_188 - lo);
        ((c_GUI_track *)r)->Sample(lo, (s_GUI_k30 *)&a);
        res = ((c_GUI_track *)r)->Sample(hi, (s_GUI_k30 *)&b);
        o->m_pos = V_Add(a.m_pos, V_Scale(f, V_Sub(b.m_pos, a.m_pos)));
        o->m_dir = V_Add(a.m_10.m_dir, V_Scale(f, V_Sub(b.m_10.m_dir, a.m_10.m_dir)));
        o->m_up = V_Add(a.m_10.m_up, V_Scale(f, V_Sub(b.m_10.m_up, a.m_10.m_up)));
        o->m_up = V_Cross(V_Cross(o->m_dir, o->m_up), o->m_dir);
        V_Normalize(&o->m_dir);
        V_Normalize(&o->m_up);
        o->m_fov = (b.m_10.m_fov - a.m_10.m_fov) * f + a.m_10.m_fov;
        break;
    }
    }
    return res == 0;
}

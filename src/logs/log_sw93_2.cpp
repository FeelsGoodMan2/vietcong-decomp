// logs.dll: bounding sphere of the camera frustum.
#include <math.h>

struct I3D_CameraProp {
    int _00[3];
    int m_cam;                  // +0x0c
};

class c_Vector3 {
public:
    float x, y, z;

    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) { x = ax; y = ay; z = az; }

    void Inc(c_Vector3 b); // 0x100298c0
    float Dot(c_Vector3 b); // 0x10029920
    float Length(); // 0x1002e440
    c_Vector3 Add(c_Vector3 b); // 0x10029dc0
    c_Vector3 operator-(c_Vector3 b); // 0x10010ec0
    void operator/=(float k); // 0x100549d0
};

static inline c_Vector3 V_Add(const c_Vector3 &a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }
static inline c_Vector3 V_Sub(const c_Vector3 &a, const c_Vector3 &b) { c_Vector3 r; r.x = a.x - b.x; r.y = a.y - b.y; r.z = a.z - b.z; return r; }
static inline c_Vector3 V_Neg(const c_Vector3 &a) { c_Vector3 r; r.x = -a.x; r.y = -a.y; r.z = -a.z; return r; }
static inline c_Vector3 V_Cross(const c_Vector3 &a, const c_Vector3 &b)
{ c_Vector3 r; r.x = a.y * b.z - a.z * b.y; r.y = a.z * b.x - a.x * b.z; r.z = a.x * b.y - a.y * b.x; return r; }
static inline void V_Scale(c_Vector3 &a, float k)
{
    a.x *= k;
    a.y *= k;
    a.z *= k;
}

c_Vector3 LOG_1002e470(float k, const c_Vector3 &a); // 0x1002e470

class c_RenDev {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30();
    virtual void GetFrustum(I3D_CameraProp *cam, c_Vector3 *pos, c_Vector3 *dir, c_Vector3 *up, float *width,
                            float *height, float *zNear, float *zFar); // +0x7c
};

struct s_Sphere {
    c_Vector3 m_c;              // +0x00
    float m_r;                  // +0x0c
};

extern c_RenDev *g_1036f8a0;
extern I3D_CameraProp g_10ff0a10;

// FUNCTION: LOGS 0x100544d0
int __stdcall LOG_100544d0(float dist, s_Sphere *out)
{
    c_Vector3 pos, dir, up;
    c_Vector3 right;
    float w, h;
    float zn;
    float zf;
    int i;
    g_1036f8a0->GetFrustum(&g_10ff0a10, &pos, &dir, &up, &w, &h, &zn, &zf);
    right = V_Cross(up, dir);
    V_Scale(right, w);
    V_Scale(up, h);
    V_Scale(dir, zn);
    c_Vector3 p[8];
    p[0] = V_Add(V_Add(up, right), dir);
    p[1] = V_Add(V_Sub(right, up), dir);
    p[2] = V_Add(V_Add(V_Neg(right), up), dir);
    p[3] = V_Add(V_Sub(V_Neg(right), up), dir);
    zf /= p[0].Dot(dir);
    zn = dist / p[0].Length();
    if (zn > zf)
        zn = zf;
    p[4] = LOG_1002e470(zn, p[0]);
    p[5] = LOG_1002e470(zn, p[1]);
    p[6] = LOG_1002e470(zn, p[2]);
    p[7] = LOG_1002e470(zn, p[3]);
    right.x = 0.0f;
    right.y = 0.0f;
    right.z = 0.0f;
    for (i = 0; i < 8; i++)
        right.Inc(p[i]);
    right /= 8.0f;
    zn = 0.0f;
    for (i = 0; i < 8; i++) {
        up = p[i] - right;
        zf = up.Dot(up);
        if (zf > zn)
            zn = zf;
    }
    out->m_c = pos.Add(right);
    out->m_r = (float)sqrt(zn);
    return 0;
}

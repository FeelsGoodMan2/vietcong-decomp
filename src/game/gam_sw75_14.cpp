// track editor: rotate all keys of the track (and its curve) around its centre
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
class c_GAM_vec : public c_Vector3 {
public:
    void Add(float a, float b, float c);            // 0x100264c0
    void Sub(float a, float b, float c);            // 0x10029b50
};
class c_GAM_vec3f {
public:
    void Normalize();                               // 0x10025020
};
c_Vector3 GUI_Project(const c_Vector3 &v, const float *m); // 0x10025340

struct s_ED_key {
    int m_0;
    c_GAM_vec m_4;
    c_GAM_vec m_10;
    c_GAM_vec m_1c;
    float m_28;
    float m_2c;
};
class c_GAM_self : public s_ED_key {
public:
    c_GAM_self();                                   // 0x100256e0
};
int ED_KeyAdd(s_ED_key *a, s_ED_key *b, s_ED_key *out); // 0x1002a650

class c_GAM_mat44 {
public:
    float m[16];
    void Identity();                                // 0x10029b70
};
inline c_GAM_mat44 ED_Mul(const c_GAM_mat44 &a, const c_GAM_mat44 &b)
{
    c_GAM_mat44 r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r.m[i * 4 + j] += a.m[i * 4 + k] * b.m[k * 4 + j];
    return r;
}
inline void ED_Euler(c_GAM_mat44 &r, float x, float y, float z)
{
    r.m[3] = 0;
    r.m[7] = 0;
    r.m[11] = 0;
    r.m[12] = 0;
    float cx = (float)cos(x), cz = (float)cos(z);
    float sx = (float)sin(x), sz = (float)sin(z);
    float cy = (float)cos(y), sy = (float)sin(y);
    r.m[0] = cy * cz;
    r.m[1] = -(cy * sz);
    r.m[2] = sy;
    r.m[4] = sx * sy * cz + sz * cx;
    r.m[5] = cz * cx - sz * sy * sx;
    r.m[6] = -(sx * cy);
    r.m[8] = sz * sx - cz * sy * cx;
    r.m[9] = sz * sy * cx + sx * cz;
    r.m[10] = cy * cx;
    r.m[13] = 0;
    r.m[14] = 0;
    r.m[15] = 1.0f;
}

struct s_GUI_v3;
class c_GUI_curve {
public:
    int SetPos(unsigned int i, s_GUI_v3 *v, int mode);  // 0x10020d40
    int SetTan(unsigned int i, s_GUI_v3 *v, int mode);  // 0x10020e00
    int GetPos(unsigned int i, s_GUI_v3 *v, int mode);  // 0x10020ec0
    int GetTan(unsigned int i, s_GUI_v3 *v, int mode);  // 0x10020fd0
};

struct s_ED_rotArg {
    int _00[6];
    int m_18;
    int _1c;
    int m_20;
};

class c_ED_tracks {
public:
    unsigned int Count(int type);                   // 0x10025d20
    int Find(int id, int type);                     // 0x10025dc0
    int SetKey(int id, s_ED_key *in, int rel);      // 0x10024820
    int Center(c_Vector3 *out);                     // 0x100256f0
    int Rotate(s_ED_rotArg *a);                     // 0x10029500

    void GetBase(s_ED_key *out)
    {
        if (out)
            *out = m_100;
    }
    int GetId(unsigned int i)
    {
        if (i >= Count(1))
            return -6;
        return m_1b0[i]->m_0;
    }
    void GetKey(int id, s_ED_key *out)
    {
        c_GAM_self base;
        if (out) {
            int k = Find(id, 1);
            if (k != 0x80000001) {
                *out = *m_1b0[k];
                GetBase(&base);
                ED_KeyAdd(out, &base, out);
            }
        }
    }
    unsigned int Num(int type)
    {
        switch (type) {
        case 1:
            return m_1b8;
        case 2:
            if (m_1a4 == 2)
                return m_1c4;
            break;
        }
        return 0;
    }

    int _000[0x40];
    s_ED_key m_100;                 // +0x100
    int _130[0x1d];
    int m_1a4;                      // +0x1a4
    int m_1a8;                      // +0x1a8
    int _1ac;
    s_ED_key **m_1b0;               // +0x1b0
    int _1b4;
    unsigned int m_1b8;             // +0x1b8
    int _1bc[2];
    unsigned int m_1c4;             // +0x1c4
    c_GUI_curve m_1c8;              // +0x1c8
};

// STUB: GAME 0x10029500 prologue shrink-wrapped and matrix temporaries placed differently; logic reread (emutest WEAK)
int c_ED_tracks::Rotate(s_ED_rotArg *a)
{
    if (!a->m_18)
        return 0;
    c_Vector3 c;
    Center(&c);
    float ang = a->m_20 * 0.01f;
    c_Vector3 neg;
    neg.x = -c.x;
    neg.y = -c.y;
    neg.z = -c.z;
    c_GAM_mat44 t1;
    t1.Identity();
    *(c_Vector3 *)&t1.m[12] = neg;
    double zero = 0.0;
    c_GAM_mat44 r;
    ED_Euler(r, (float)zero, (float)zero, ang);
    c_GAM_mat44 t2;
    t2.Identity();
    *(c_Vector3 *)&t2.m[12] = c;
    c_GAM_mat44 m = ED_Mul(ED_Mul(t1, r), t2);

    s_ED_key base;
    GetBase(&base);
    int type = m_1a8;
    unsigned int n = Num(type);
    if (type == 1) {
        for (unsigned int i = 0; i < n; i++) {
            int id = GetId(i);
            s_ED_key key;
            GetKey(id, &key);

            key.m_10.x += key.m_4.x;
            key.m_10.y += key.m_4.y;
            key.m_10.z += key.m_4.z;
            key.m_1c.Add(key.m_4.x, key.m_4.y, key.m_4.z);
            *(c_Vector3 *)&key.m_10 = GUI_Project(key.m_10, m.m);
            *(c_Vector3 *)&key.m_1c = GUI_Project(key.m_1c, m.m);
            *(c_Vector3 *)&key.m_4 = GUI_Project(key.m_4, m.m);
            key.m_10.Sub(key.m_4.x, key.m_4.y, key.m_4.z);
            key.m_1c.Sub(key.m_4.x, key.m_4.y, key.m_4.z);
            ((c_GAM_vec3f *)&key.m_10)->Normalize();
            ((c_GAM_vec3f *)&key.m_1c)->Normalize();
            SetKey(id, &key, 1);

            c_GAM_vec pos, tan;
            m_1c8.GetPos(i, (s_GUI_v3 *)&pos, 5);
            m_1c8.GetTan(i, (s_GUI_v3 *)&tan, 5);
            pos.Add(base.m_4.x, base.m_4.y, base.m_4.z);
            tan.Add(pos.x, pos.y, pos.z);
            *(c_Vector3 *)&tan = GUI_Project(tan, m.m);
            *(c_Vector3 *)&pos = GUI_Project(pos, m.m);
            tan.Sub(pos.x, pos.y, pos.z);
            pos.Sub(base.m_4.x, base.m_4.y, base.m_4.z);
            m_1c8.SetPos(i, (s_GUI_v3 *)&pos, 4);
            m_1c8.SetTan(i, (s_GUI_v3 *)&tan, 4);
        }
    }
    return type;
}

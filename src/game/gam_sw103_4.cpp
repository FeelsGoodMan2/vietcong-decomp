// Editor/scene: prepares an entity slot after its node was made: light data of the sectors and the bounding box.
#include <windows.h>
#include <float.h>
#include <math.h>
#include <string.h>

struct s_BES_Sector;
struct s_NOD;
struct s_GAM_mat44 {
    float m[4][4];

    s_GAM_mat44() {}
    s_GAM_mat44(const s_GAM_mat44 &a) { memcpy(this, &a, sizeof(*this)); }
};
struct s_GAM_xform {
    float m_pos[3];
    float m_rot[3];
    float m_scale[3];
};
class c_GAM_tree {
public:
    int IsHidden();                                 // 0x100332c0
};
s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b);      // 0x10033250
void GAM_101d00d0(float *a, int *indx, float *d);   // 0x101d00d0, LU decomposition

__declspec(dllimport) void *SPO_GetSectorUserData(void *s);
__declspec(dllimport) void *SPO_SetSectorUserData(void *s, void *d);
__declspec(dllimport) void COM_SPO_UpdateSectorDependances(s_BES_Sector *s);
__declspec(dllimport) void BES_UpdateSecList(s_NOD *n);

__forceinline void ED_FromAngles(s_GAM_mat44 *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx, float ty, float tz)
{
    float cx = (float)cos(rx);
    float cy = (float)cos(ry);
    float cz = (float)cos(rz);
    float nx = (float)sin(rx);
    float ny = (float)sin(ry);
    float nz = (float)sin(rz);
    m->m[0][0] = cz * cy * sx;
    m->m[0][1] = -nz * cy * sx;
    m->m[0][2] = ny * sx;
    m->m[0][3] = 0;
    m->m[1][0] = ny * nx * cz * sy + nz * cx * sy;
    m->m[1][1] = cz * cx * sy - nz * ny * nx * sy;
    m->m[1][2] = -nx * cy * sy;
    m->m[1][3] = 0;
    m->m[2][0] = nz * nx * sz - ny * cz * cx * sz;
    m->m[2][1] = nz * ny * cx * sz + nx * cz * sz;
    m->m[2][2] = cy * cx * sz;
    m->m[2][3] = 0;
    m->m[3][0] = tx;
    m->m[3][1] = ty;
    m->m[3][2] = tz;
    m->m[3][3] = 1.0f;
}

class c_GAM_wnode {
public:
    s_GAM_mat44 World();                            // 0x10032ee0
    __forceinline int Changed()
    {
        return (m_64 & 4) ? 1 : m_parent ? ((c_GAM_tree *)m_parent)->IsHidden() : 0;
    }
    __forceinline void Update()
    {
        if (!(m_64 & 2) && Changed()) {
            for (unsigned int i = 0; i < m_4; i++)
                *m_8[i] |= 4;
            m_64 &= ~4;
            if (m_parent) {
                if (m_xf) {
                    s_GAM_mat44 local;
                    ED_FromAngles(&local, m_xf->m_rot[0], m_xf->m_rot[1], m_xf->m_rot[2], m_xf->m_scale[0], m_xf->m_scale[1],
                                  m_xf->m_scale[2], m_xf->m_pos[0], m_xf->m_pos[1], m_xf->m_pos[2]);
                    m_c = GAM_MatMul(m_parent->World(), local);
                } else {
                    m_c = GAM_MatMul(m_parent->World(), *m_68);
                }
            } else {
                if (m_xf)
                    ED_FromAngles(&m_c, m_xf->m_rot[0], m_xf->m_rot[1], m_xf->m_rot[2], m_xf->m_scale[0], m_xf->m_scale[1],
                                  m_xf->m_scale[2], m_xf->m_pos[0], m_xf->m_pos[1], m_xf->m_pos[2]);
                else
                    m_c = *m_68;
            }
        }
    }
    __forceinline s_GAM_mat44 *Mat()
    {
        Update();
        return &m_c;
    }
    c_GAM_wnode *m_parent;
    unsigned int m_4;               // children
    unsigned int **m_8;
    s_GAM_mat44 m_c;
    int _4c[4];
    s_GAM_xform *m_xf;              // +0x5c
    int _60;
    unsigned int m_64;              // +0x64
    s_GAM_mat44 *m_68;
};

struct s_ED_secDat { void *m_0; };
struct s_NOD {
    s_NOD *m_0;
    c_GAM_wnode *m_4;
    int _08[24];
    unsigned int m_68;
    s_NOD **m_6c;
    int _70[3];
    int m_7c;
    void *m_80;
};
struct s_ED_bound { float m_0, m_4, m_8, m_c, m_10, m_14; }; // min x, max x, min y, max y, min z, max z
void ED_AddBound(s_NOD *n, s_ED_bound *b, s_GAM_mat44 *inv); // 0x10043780

struct s_ED_V3 { float x, y, z; };
struct s_ED_lightFog {
    s_ED_V3 m_0, m_c, m_18;
    int m_24;
    int _28;
    unsigned int m_2c;                              // color
    float m_30, m_34;
};
extern s_ED_lightFog g_106a5240;
extern int g_101fc404;
extern HANDLE g_1077774c;

struct s_GAM_sectorRec {
    void *m_0;                                      // sector
    int m_4;
    s_ED_V3 m_8;
    int m_14;
    s_ED_V3 m_18;
    s_ED_V3 m_24;
    int m_30;
    float m_34, m_38, m_3c;                         // fog color
    float m_40, m_44;
};

inline void ED_DefaultSectorLight(void **sec)
{
    s_GAM_sectorRec *r = (s_GAM_sectorRec *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_sectorRec));
    r->m_0 = *sec;
    SPO_SetSectorUserData(*sec, r);
    r->m_4 = 1;
    r->m_8.x = g_106a5240.m_0.x;
    r->m_8.y = g_106a5240.m_0.y;
    r->m_8.z = g_106a5240.m_0.z;
    r->m_14 = 1;
    r->m_24.x = g_106a5240.m_18.x;
    r->m_24.y = g_106a5240.m_18.y;
    r->m_24.z = g_106a5240.m_18.z;
    r->m_18.x = g_106a5240.m_c.x;
    r->m_18.y = g_106a5240.m_c.y;
    r->m_18.z = g_106a5240.m_c.z;
    r->m_30 = 1;
    r->m_34 = (g_106a5240.m_2c >> 16 & 0xff) * 0.00392156886f;
    r->m_38 = (g_106a5240.m_2c >> 8 & 0xff) * 0.00392156886f;
    r->m_3c = (g_106a5240.m_2c & 0xff) * 0.00392156886f;
    if (!g_106a5240.m_24) {
        r->m_40 = 100000.0f;
        r->m_44 = 1e10f;
    } else {
        r->m_40 = g_106a5240.m_30;
        r->m_44 = g_106a5240.m_34;
    }
}

__forceinline void ED_LuSolve(float (*a)[4], int *indx, float *b)
{
    int ii = -1;
    int i, k;
    for (i = 0; i < 4; i++) {
        int ip = indx[i];
        float sum = b[ip];
        b[ip] = b[i];
        if (ii >= 0)
            for (k = ii; k <= i - 1; k++)
                sum -= a[i][k] * b[k];
        else if (sum != 0.0)
            ii = i;
        b[i] = sum;
    }
    for (i = 3; i >= 0; i--) {
        float sum = b[i];
        for (k = i + 1; k < 4; k++)
            sum -= a[i][k] * b[k];
        b[i] = sum / a[i][i];
    }
}
inline s_GAM_mat44 ED_Inverse(const s_GAM_mat44 *src)
{
    s_GAM_mat44 a = *src;
    s_GAM_mat44 out;
    int indx[4];
    float d;
    GAM_101d00d0(&a.m[0][0], indx, &d);
    for (int j = 0; j < 4; j++) {
        float col[4];
        int i;
        memset(col, 0, sizeof(col));
        col[j] = 1.0f;
        ED_LuSolve(a.m, indx, col);
        for (i = 0; i < 4; i++)
            out.m[i][j] = col[i];
    }
    return out;
}
inline s_GAM_mat44 ED_Identity()
{
    s_GAM_mat44 m;
    memset(&m, 0, sizeof(m));
    for (int i = 0; i < 4; i++)
        m.m[i][i] = 1.0f;
    return m;
}

class c_ED_slotC {
public:
    void Init();                                    // 0x100428d0
    char *m_0;                                      // BES file
    s_ED_bound *m_4;
    s_NOD *m_8;
};

// FUNCTION: GAME 0x100428d0
void c_ED_slotC::Init()
{
    if (m_0) {
        if (m_8->m_7c == 0xd) {
            void **sec = (void **)m_8->m_80;
            if (!SPO_GetSectorUserData(*sec))
                ED_DefaultSectorLight(sec);
        }
        if (m_8->m_68 > 0) {
            for (unsigned int i = 0; i < m_8->m_68; i++) {
                s_NOD *k = m_8->m_6c[i];
                if (k->m_7c == 0xd) {
                    void **sec = (void **)k->m_80;
                    COM_SPO_UpdateSectorDependances((s_BES_Sector *)sec);
                    if (!SPO_GetSectorUserData(*sec))
                        ED_DefaultSectorLight(sec);
                }
            }
        }
        if (g_101fc404 == 1)
            BES_UpdateSecList(m_8);
    }
    m_4->m_10 = FLT_MAX;
    m_4->m_8 = FLT_MAX;
    m_4->m_0 = FLT_MAX;
    m_4->m_14 = -FLT_MAX;
    m_4->m_c = -FLT_MAX;
    m_4->m_4 = -FLT_MAX;
    s_GAM_mat44 inv;
    if (!m_8->m_4)
        inv = ED_Identity();
    else
        inv = ED_Inverse(m_8->m_4->Mat());
    ED_AddBound(m_8, m_4, &inv);
}

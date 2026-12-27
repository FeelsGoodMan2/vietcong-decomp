// Swarm 101, part 6: missile spawn, grow type load.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_GAM_mat44 {
    float m[4][4];
    __forceinline void Identity()
    {
        memset(m, 0, sizeof(m));
        for (int i = 0; i < 4; i++)
            m[i][i] = 1.0f;
    }
};
struct s_ED_mat { s_GAM_mat44 m; };
s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b); // 0x10033250
s_GAM_mat44 GAM_RotZ(float a);                      // 0x100d6f60
c_Vector3 ED_TransformPoint(c_Vector3 *p, s_ED_mat *m); // 0x1004e0f0

struct s_WEAP_def;
class c_GAM_player;
struct s_WEAP_missile {
    int m_0;
    s_WEAP_def *m_4;
    c_GAM_player *m_8;
    c_Vector3 m_c;                  // from
    c_Vector3 m_18;                 // to
    c_Vector3 m_24;                 // speed
    c_Vector3 m_30;
    c_Vector3 m_3c;
    int _48[8];
    int m_68;
    float m_6c;
    float m_70;
    float m_74;
};
extern float g_106aa314;
extern unsigned int g_1071ba8c;
extern s_WEAP_missile g_10718b78[100];

// STUB: GAME 0x100d3ee0 stack slots of the vector and matrix temporaries
void GAM_100d3ee0(s_WEAP_missile *m, s_WEAP_def *w, c_Vector3 *a, c_Vector3 *b, c_GAM_player *p, int send)
{
    if (g_106aa314 == 0.0f)
        return;
    if (g_1071ba8c == 100)
        return;
    s_WEAP_missile *e = &g_10718b78[g_1071ba8c++];
    e->m_8 = p;
    e->m_0 = (int)m;
    e->m_4 = w;
    c_Vector3 from = *a;
    c_Vector3 dir;
    dir.x = b->x - from.x;
    dir.y = b->y - from.y;
    dir.z = b->z - from.z;
    e->m_24 = dir;
    float l = (float)sqrt(e->m_24.x * e->m_24.x + e->m_24.y * e->m_24.y + e->m_24.z * e->m_24.z);
    if (l > 0.0f) {
        l = 1.0f / l;
        e->m_24.x *= l;
        e->m_24.y *= l;
        e->m_24.z *= l;
    }
    e->m_c = *a;
    if (!send) {
        c_Vector3 u = e->m_24;
        e->m_c.x = u.x + e->m_c.x;
        e->m_c.y = u.y + e->m_c.y;
        e->m_c.z = u.z + e->m_c.z;
    }
    e->m_18 = *b;
    e->m_68 = 0;
    int r = rand();
    c_Vector3 start = e->m_c;
    e->m_74 = 5.0f;
    e->m_70 = (r * 6.103701889514923e-05f - 1.0f) * 20.0f + 200.0f;
    c_Vector3 way;
    way.x = b->x - start.x;
    way.y = b->y - start.y;
    way.z = b->z - start.z;
    e->m_24 = way;
    float len = (float)sqrt(e->m_24.x * e->m_24.x + e->m_24.y * e->m_24.y + e->m_24.z * e->m_24.z);
    e->m_6c = len;
    c_Vector3 n;
    n.x = e->m_24.x / len;
    n.y = e->m_24.y / len;
    n.z = e->m_24.z / len;
    e->m_24 = n;

    float yaw = (float)atan2(e->m_24.x, e->m_24.y);
    float pitch = -(float)atan2(e->m_24.z, sqrt(e->m_24.x * e->m_24.x + e->m_24.y * e->m_24.y));
    s_GAM_mat44 rx;
    rx.Identity();
    float c = (float)cos(pitch);
    float s = (float)sin(pitch);
    rx.m[1][1] = c;
    rx.m[1][2] = -s;
    rx.m[2][1] = s;
    rx.m[2][2] = c;
    s_GAM_mat44 mat = GAM_MatMul(GAM_RotZ(yaw), rx);
    c_Vector3 sm;
    sm.x = 0.005f;
    sm.y = 0;
    sm.z = 0;
    c_Vector3 side;
    s_GAM_mat44 *pm = &mat;
    if (!pm) {
        side = sm;
    } else {
        float k = 1.0f / (pm->m[0][3] * 0.005f + pm->m[3][3]);
        side.x = (pm->m[0][0] * 0.005f + pm->m[3][0]) * k;
        side.y = (pm->m[0][1] * 0.005f + pm->m[3][1]) * k;
        side.z = (pm->m[0][2] * 0.005f + pm->m[3][2]) * k;
    }
    e->m_30 = side;
    c_Vector3 up;
    up.x = 0;
    up.y = 0;
    up.z = 0.005f;
    e->m_3c = ED_TransformPoint(&up, (s_ED_mat *)&mat);
}

__declspec(dllimport) void COM_message(char *fmt, ...);
struct s_BF_FindFile { char m[0x50]; };
struct s_NOD;
class c_POS;
__declspec(dllimport) char *BF_FindFirstFile(char *mask, int a, s_BF_FindFile *f);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *f);
__declspec(dllimport) void BF_FindFileStop(s_BF_FindFile *f);
__declspec(dllimport) s_NOD *BES_Load(char *name, unsigned long fl, void *p);
__declspec(dllimport) s_NOD *BES_NOD_Duplicate(s_NOD *n, s_NOD *p, c_POS *pos, unsigned long fl);
__declspec(dllimport) void BES_RenderNOD(s_NOD *n, unsigned long fl);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
char *GAM_10139390();                               // 0x10139390
extern HANDLE g_1077774c;

class c_GAM_GROW_type {
public:
    void Load(char *set);                           // 0x100d4f10
    void Func_100dbfc0(unsigned int i);             // 0x100dbfc0
    void InitSqs();                                 // 0x100d51a0

    char *m_0;
    unsigned int m_4;
    s_NOD **m_8;
    char **m_c;
    int *m_10;
    int *m_14;
};

// FUNCTION: GAME 0x100d4f10
void c_GAM_GROW_type::Load(char *set)
{
    char names[64][256];
    char path[512];
    m_0 = set;
    s_NOD **nods = (s_NOD **)HeapAlloc(g_1077774c, 0, 0x190);
    sprintf(path, "%s\\grow\\%c\\*.bes", GAM_10139390(), *set);
    {
        s_BF_FindFile ff;
        char *name = BF_FindFirstFile(path, 0, &ff);
        while (name) {
            strcpy(names[m_4], name);
            s_NOD *n = BES_Load(name, 4, 0);
            nods[m_4] = BES_NOD_Duplicate(n, 0, 0, 0);
            BES_RenderNOD(nods[m_4], 0);
            if (nods[m_4])
                m_4++;
            BES_ReleaseNOD(n);
            name = BF_FindNextFile(&ff);
            if (m_4 == 0x40) {
                COM_message("Growtype files limit reached: 64");
                BF_FindFileStop(&ff);
                break;
            }
        }
    }
    if (m_4 > 0) {
        m_8 = (s_NOD **)HeapAlloc(g_1077774c, 0, m_4 * 4);
        m_c = (char **)HeapAlloc(g_1077774c, 0, m_4 * 4);
        for (unsigned int i = 0; i < m_4; i++) {
            m_c[i] = (char *)HeapAlloc(g_1077774c, 0, strlen(names[i]) + 1);
            strcpy(m_c[i], names[i]);
        }
        memcpy(m_8, nods, m_4 * 4);
        m_10 = (int *)HeapAlloc(g_1077774c, 0, m_4 * 4);
        m_14 = (int *)HeapAlloc(g_1077774c, 0, m_4 * 4);
        memset(m_14, 0, m_4 * 4);
        struct { int _00[4]; s_GAM_mat44 m; } mat;
        mat.m.Identity();
        for (unsigned int j = 0; j < m_4; j++)
            Func_100dbfc0(j);
        InitSqs();
    }
    if (nods)
        HeapFree(g_1077774c, 0, nods);
}

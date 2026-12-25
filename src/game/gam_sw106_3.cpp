// Swarm 106: fragment rays and the multiplayer profile page.
#include <windows.h>
#include <math.h>

struct c_Vector3 {
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
};
inline c_Vector3 operator*(float s, const c_Vector3 &v) { return c_Vector3(s * v.x, s * v.y, s * v.z); }
inline c_Vector3 operator+(const c_Vector3 &a, const c_Vector3 &b)
{
    return c_Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}
class c_COM_ColMat;
class c_PHS_do;
__declspec(dllimport) int PHS_GetObjectWorldSpaceColItem(c_PHS_do *o, unsigned long i, void *p, unsigned long *mat);

struct s_GAM_hitInfo {
    int _00[4];
    c_COM_ColMat *m_10;
};
struct s_COM_COL_info_col {                 // one hit, 0x20 bytes
    float m_t;
    unsigned char m_type;                   // 2/4 world, 3 physical object, 5 sphere
    void *m_obj;
    int m_item;
    c_Vector3 m_normal;
    int m_through;
};
struct s_WEAP_missile {
    int _00[0x14];
    unsigned int m_50;
};
struct s_GAM_ray {
    unsigned int m_flags;
    c_Vector3 *m_from;
    c_Vector3 *m_dir;
    void *m_skip;
    unsigned int m_piercing;
    s_WEAP_missile *m_missile;
    int m_mode;
    unsigned int m_max;
    s_COM_COL_info_col *m_hits;
    unsigned int m_num;
};
int GAM_RayTest(s_GAM_ray *r);                                      // 0x101ccbb0
void GAM_MissileHitFx(c_Vector3 *pos, s_WEAP_missile *w, c_Vector3 *dir, c_COM_ColMat *mat); // 0x101cd440
void GAM_WEAP_HitFx(c_Vector3 *pos, c_Vector3 *dir, s_WEAP_missile *mis, void *hit); // 0x101cd5e0

// STUB: GAME 0x101d4860 vector temporaries and frame slots; emutest OK 17/17
void GAM_101d4860(c_Vector3 *from, c_Vector3 *dir, float range, s_WEAP_missile *mis)
{
    s_COM_COL_info_col hits[16];
    float best = 1.0f;
    c_Vector3 v;
    s_GAM_ray r;

    v = range * *dir;
    r.m_flags = 0x1d;
    r.m_from = from;
    r.m_dir = &v;
    r.m_skip = 0;
    r.m_piercing = mis->m_50;
    r.m_missile = mis;
    r.m_mode = 0;
    r.m_max = 16;
    r.m_hits = hits;
    if (GAM_RayTest(&r)) {
        for (unsigned int i = 0; i < r.m_num; i++) {
            s_COM_COL_info_col *h = &hits[i];
            c_Vector3 p;
            p = h->m_t * v + *from;
            if (!h->m_through && h->m_t < best)
                best = h->m_t;
            switch (h->m_type) {
            case 2:
            case 4:
                GAM_WEAP_HitFx(&p, &v, mis, h->m_obj);
                break;
            case 3: {
                unsigned long mat;
                PHS_GetObjectWorldSpaceColItem((c_PHS_do *)h->m_obj, h->m_item, 0, &mat);
                GAM_MissileHitFx(&p, mis, &h->m_normal, (c_COM_ColMat *)mat);
                break;
            }
            case 5: {
                c_Vector3 m(-v.x, -v.y, -v.z);
                c_Vector3 n = m;
                float len = (float)sqrt(m.z * m.z + m.y * m.y + m.x * m.x);
                if (len > 0.0f) {
                    float s = 1.0f / len;
                    n.x = m.x * s;
                    n.y *= s;
                    n.z *= s;
                }
                GAM_MissileHitFx(&p, mis, &n, ((s_GAM_hitInfo *)h->m_obj)->m_10);
                break;
            }
            }
        }
    }
}

int GAM_sprintf(char *buf, const char *fmt, ...);                   // 0x10023370
void GAM_GetRegistryPath(char *dst, char *sub);                     // 0x10128c10
int GAM_WcsToStr(char *dst, const unsigned short *src);             // 0x100239f0
HKEY GAM_RegCreate(const char *key);                                // 0x100238e0
int GAM_RegSetWStr(HKEY k, const char *name, const unsigned short *str); // 0x100237c0
LONG GAM_RegClose(HKEY h);                                          // 0x10023940

extern HANDLE g_1077774c;
extern char g_1071c228[], g_1071c788[];
extern unsigned short g_1071c240[], g_1071c0f0[];
struct s_GAM_capTxt { char m_0[0x30c]; };
extern s_GAM_capTxt g_1071c270, g_1071c890;

class c_GAM_wtext {
public:
    unsigned int Copy(unsigned short *out, unsigned int n);         // 0x1000c410
    int _00[0x41];
    unsigned int m_104;                     // text length
};
class c_GUI_hnode {
public:
    void SetHidden(int on);                                         // 0x10002940
};
class c_GAM_bodyPage {
public:
    void Apply(const char *key, int a, int b, s_GAM_capTxt *out);   // 0x100f81f0
};

class c_GAM_w88c4 {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5();
    virtual void Close();                                           // +0x18
    int Msg(void *who, int msg, int a, int b);

    int _04[0x58];
    c_GAM_wtext *m_164;                     // +0x164
    void *m_168;
    void *m_16c;
    c_GUI_hnode *m_170;
    c_GAM_bodyPage *m_174;
    c_GAM_bodyPage *m_178;
};

// STUB: GAME 0x100f73d0 register order around the result variable; emutest OK 34/34
int c_GAM_w88c4::Msg(void *who, int msg, int a, int b)
{
    int res = 0;

    switch (msg) {
    case 0x802:
        if (who == m_164) {
            unsigned int len = m_164->m_104;
            unsigned short *buf = (unsigned short *)HeapAlloc(g_1077774c, 0, len * 2 + 2);
            m_164->Copy(buf, len);
            int ok = 0;
            for (unsigned int i = 0; i < len; i++) {
                unsigned short c = buf[i];
                if (c >= '0' && c <= '9' || c >= 'a' && c <= 'z' || c >= 'A' && c <= 'Z') {
                    ok = 1;
                    break;
                }
            }
            m_170->SetHidden(ok);
            if (buf)
                HeapFree(g_1077774c, 0, buf);
        }
        break;
    case 0x101:
        if (who == m_16c) {
            Close();
            res = 1;
        }
        if (who == m_170) {
            char path[0x104];
            GAM_GetRegistryPath(g_1071c788, "Multiplayer");
            GAM_sprintf(path, "%s\\US", g_1071c788);
            m_174->Apply(path, (int)g_1071c240, 0x15, &g_1071c270);
            GAM_GetRegistryPath(g_1071c788, "Multiplayer");
            GAM_sprintf(path, "%s\\VC", g_1071c788);
            m_178->Apply(path, (int)g_1071c0f0, 0x15, &g_1071c890);
            unsigned int len = m_164->m_104;
            if (len > 0x14)
                len = 0x14;
            m_164->Copy(g_1071c240, len);
            g_1071c240[len] = 0;
            GAM_WcsToStr(g_1071c228, g_1071c240);
            HKEY k = GAM_RegCreate(path);
            if (k)
                GAM_RegSetWStr(k, "Name", g_1071c240);
            GAM_RegClose(k);
            GAM_GetRegistryPath(g_1071c788, "Multiplayer");
            GAM_sprintf(path, "%s\\US", g_1071c788);
            k = GAM_RegCreate(path);
            if (k)
                GAM_RegSetWStr(k, "Name", g_1071c240);
            GAM_RegClose(k);
            Close();
            return 1;
        }
        break;
    }
    return res;
}

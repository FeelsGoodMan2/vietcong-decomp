#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void GAM_SAV_Get(void *p, char *buf, unsigned long &pos, unsigned long n);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *s);
__declspec(dllimport) int SCR_LoadScript(char *name);
__declspec(dllimport) int SCR_MakeException(int a, unsigned int b, unsigned int c, unsigned int d);
__declspec(dllimport) long SCR_LoadScriptGlobals(int h, char *data);
__declspec(dllimport) char *UNI_UniToAnsi(unsigned short *s, char *d, int n);
__declspec(dllimport) unsigned short *UNI_AnsiToUni(char *s, unsigned short *d);

extern HANDLE g_1077774c;
void GAM_LevelDir(char *out);                           // 0x10139370
void GAM_101c0500(int h);                               // 0x101c0500

struct s_GAM_vec83 { float x, y, z; };
struct s_GAM_mat44 {
    float m[4][4];
    s_GAM_mat44() {}
    s_GAM_mat44(const s_GAM_mat44 &o) { memcpy(m, o.m, sizeof(m)); }
};
struct s_GAM_xform {
    float m_pos[3];
    float m_rot[3];
    float m_scale[3];
};

void ED_MatFromAngles(struct s_ED_mat *m, float rx, float ry, float rz, float sx, float sy, float sz, float tx,
                      float ty, float tz);              // 0x1003a520
s_GAM_mat44 GAM_MatMul(s_GAM_mat44 a, s_GAM_mat44 b);   // 0x10033250

#define GAM_ALLOC83(n) HeapAlloc(g_1077774c, 0, (n))

class c_GAM_wnode {
public:
    s_GAM_mat44 GetWorld();                             // 0x10032ee0
    int IsChanged();                                    // 0x100332c0

    void Init()
    {
        memset(this, 0, sizeof(*this));
        m_parent = 0;
        m_60 = 1;
        m_4 = 0;
        m_8 = 0;
        m_xf = 0;
        m_64 = 0;
        m_68 = 0;
        m_xf = (s_GAM_xform *)GAM_ALLOC83(sizeof(s_GAM_xform));
        memset(m_xf, 0, sizeof(s_GAM_xform));
        m_xf->m_scale[2] = 1.0f;
        m_xf->m_scale[1] = 1.0f;
        m_xf->m_scale[0] = 1.0f;
        memset(&m_c, 0, sizeof(m_c));
        m_c.m[0][0] = 1.0f;
        m_c.m[1][1] = 1.0f;
        m_c.m[2][2] = 1.0f;
        m_c.m[3][3] = 1.0f;
        m_64 |= 0xc;
    }

    void Update()
    {
        if (!(m_64 & 2) && IsChanged()) {
            for (unsigned int i = 0; i < m_4; i++)
                *m_8[i] |= 4;
            m_64 &= ~4;
            if (m_parent) {
                if (m_xf) {
                    s_GAM_mat44 local;
                    ED_MatFromAngles((s_ED_mat *)&local, m_xf->m_rot[0], m_xf->m_rot[1], m_xf->m_rot[2],
                                     m_xf->m_scale[0], m_xf->m_scale[1], m_xf->m_scale[2], m_xf->m_pos[0],
                                     m_xf->m_pos[1], m_xf->m_pos[2]);
                    m_c = GAM_MatMul(m_parent->GetWorld(), local);
                } else {
                    m_c = GAM_MatMul(m_parent->GetWorld(), *m_68);
                }
            } else {
                if (m_xf)
                    ED_MatFromAngles((s_ED_mat *)&m_c, m_xf->m_rot[0], m_xf->m_rot[1], m_xf->m_rot[2],
                                     m_xf->m_scale[0], m_xf->m_scale[1], m_xf->m_scale[2], m_xf->m_pos[0],
                                     m_xf->m_pos[1], m_xf->m_pos[2]);
                else
                    m_c = *m_68;
            }
        }
    }

    s_GAM_mat44 &Mat()
    {
        Update();
        return m_c;
    }

    void SetPos(s_GAM_vec83 p)
    {
        m_4c = p;
    }
    void SetRad(float r) { m_58 = r; }

    c_GAM_wnode *m_parent;          // +0x00
    unsigned int m_4;               // children
    unsigned int **m_8;
    s_GAM_mat44 m_c;                // +0x0c
    s_GAM_vec83 m_4c;
    float m_58;
    s_GAM_xform *m_xf;              // +0x5c
    int m_60;
    unsigned int m_64;              // +0x64
    s_GAM_mat44 *m_68;
};

struct s_GAM_plW {
    int _00[8];
    int m_20;
};

struct s_GAM_plParW {
    int m_0;
    int m_4;
    int m_8, m_c, m_10;
    int m_14;
    char *m_18;                 // name
    unsigned short *m_1c;       // wide name
    char *m_20;
    char *m_24;
    c_GAM_wnode *m_28;
    int m_2c[20];
    unsigned int m_7c;
    char **m_80;
    int _84[16];
};
s_GAM_plW *GAM_PL_Create(s_GAM_plParW *p, int a);       // 0x1014d2e0

class c_GAM_PlScript83 {
public:
    void Load(char *buf, unsigned long &pos);       // 0x101aafa0

    int _00;
    char *m_name;                   // +0x04
    c_GAM_wnode *m_node;            // +0x08
    int m_script;                   // +0x0c
    int m_10;
    int m_14;
    s_GAM_plW *m_pl;                // +0x18
    unsigned int m_num;             // +0x1c
    int m_20[16];
    int m_60[16];
};

#define GAM_RD83() (*(int *)(buf + pos))

#define GAM_RDSTR83(dst) \
    dst = (char *)GAM_ALLOC83(n + 1); \
    memcpy(dst, buf + pos, n); \
    dst[n] = 0; \
    pos += n;

// FUNCTION: GAME 0x101aafa0
void c_GAM_PlScript83::Load(char *buf, unsigned long &pos)
{
    unsigned int n;
    s_GAM_plParW par;
    n = GAM_RD83();
    pos += 4;
    GAM_RDSTR83(m_name)
    m_10 = GAM_RD83();
    pos += 4;
    m_14 = GAM_RD83();
    pos += 4;

    m_node = (c_GAM_wnode *)GAM_ALLOC83(sizeof(c_GAM_wnode));
    m_node->Init();

    GAM_SAV_Get(m_node->m_xf, buf, pos, 12);
    GAM_SAV_Get(&m_node->m_xf->m_rot[0], buf, pos, 4);
    GAM_SAV_Get(&m_node->m_xf->m_rot[1], buf, pos, 4);
    GAM_SAV_Get(&m_node->m_xf->m_rot[2], buf, pos, 4);
    GAM_SAV_Get(&m_node->m_xf->m_scale[0], buf, pos, 4);
    GAM_SAV_Get(&m_node->m_xf->m_scale[1], buf, pos, 4);
    GAM_SAV_Get(&m_node->m_xf->m_scale[2], buf, pos, 4);
    GAM_SAV_Get(&m_node->Mat(), buf, pos, 0x40);
    {
        s_GAM_vec83 p;
        GAM_SAV_Get(&p, buf, pos, 12);
        m_node->SetPos(p);
        GAM_SAV_Get(&p.x, buf, pos, 4);
        m_node->SetRad(p.x);
    }
    GAM_SAV_Get(&n, buf, pos, 4);
    m_node->m_64 = n;

    char path[256];
    GAM_LevelDir(path);
    strcat(path, "\\scripts\\");
    strcat(path, m_name);
    COM_TXT_CutFilenameExtension(path);
    char src[256];
    strcpy(src, path);
    strcat(src, ".c");
    strcat(path, ".scr");

    m_script = SCR_LoadScript(path);
    if (m_script)
        GAM_101c0500(m_script);
    else
        LG(1, "c_GAM_PlScript::Load() failed");
    sprintf(path, "PL: %s", m_name);
    SCR_MakeException(0, 0xffff, m_script, (unsigned int)path);

    n = GAM_RD83();
    pos += 4;
    if (n != (unsigned int)SCR_LoadScriptGlobals(m_script, buf + pos))
        COM_message("c_GAM_PlScript::Load : SCR_LoadScriptGlobals() warning");
    pos += n;

    m_num = GAM_RD83();
    pos += 4;
    for (n = 0; n < m_num; n++) {
        m_20[n] = GAM_RD83();
        pos += 4;
        m_60[n] = GAM_RD83();
        pos += 4;
    }

    n = GAM_RD83();
    pos += 4;
    if (n) {
        par.m_0 = GAM_RD83();
        pos += 4;
        par.m_4 = GAM_RD83();
        pos += 4;
        par.m_8 = GAM_RD83();
        pos += 4;
        par.m_c = GAM_RD83();
        pos += 4;
        par.m_10 = GAM_RD83();
        pos += 4;
        n = GAM_RD83();
        pos += 4;
        if (*(unsigned short *)(buf + pos) == 0xfeff) {
            pos += 2;
            par.m_1c = (unsigned short *)GAM_ALLOC83(n * 2 + 2);
            memcpy(par.m_1c, buf + pos, n * 2);
            par.m_1c[n] = 0;
            pos += n * 2;
            par.m_18 = (char *)GAM_ALLOC83(n + 1);
            UNI_UniToAnsi(par.m_1c, par.m_18, -0x20);
        } else {
            GAM_RDSTR83(par.m_18)
            par.m_1c = (unsigned short *)GAM_ALLOC83(n * 2 + 2);
            UNI_AnsiToUni(par.m_18, par.m_1c);
        }
        n = GAM_RD83();
        pos += 4;
        GAM_RDSTR83(par.m_20)
        n = GAM_RD83();
        pos += 4;
        if (!n) {
            par.m_24 = 0;
        } else {
            GAM_RDSTR83(par.m_24)
        }
        n = GAM_RD83();
        pos += 4;
        memset(par.m_2c, 0, sizeof(par.m_2c));
        for (unsigned int k = 0; k < n; k++) {
            par.m_2c[k] = GAM_RD83();
            pos += 4;
        }
        par.m_28 = m_node;
        par.m_14 = 2;
        par.m_7c = 0;
        par.m_80 = 0;
        m_pl = GAM_PL_Create(&par, 0);
        if (par.m_18) {
            HeapFree(g_1077774c, 0, par.m_18);
            par.m_18 = 0;
        }
        if (par.m_1c) {
            HeapFree(g_1077774c, 0, par.m_1c);
            par.m_1c = 0;
        }
        if (par.m_20) {
            HeapFree(g_1077774c, 0, par.m_20);
            par.m_20 = 0;
        }
        if (par.m_24) {
            HeapFree(g_1077774c, 0, par.m_24);
            par.m_24 = 0;
        }
        m_pl->m_20 = GAM_RD83();
        pos += 4;
    }
}

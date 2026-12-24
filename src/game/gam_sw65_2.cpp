// Controls profile: load cfg\<name>.ctr into the dialog's binding table.
#include <windows.h>

__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long fl, int p);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *buf, unsigned long len);
__declspec(dllimport) unsigned __int64 BF_FileSeek(void *f, unsigned __int64 pos);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void COM_message(char *fmt, ...);

int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
extern unsigned int g_102088a0[60];

struct s_GAM_ctrl14 { unsigned int m_0; int _04[4]; int m_14; };
struct s_GAM_ctrHdr { unsigned int m_0, m_4, m_8; };
struct s_GAM_ctrChunk { unsigned int m_0, m_4, m_8, m_c; };
class c_GAM_nodeEx { public: void SetMode(unsigned int v); }; // 0x1000a700
class c_GAM_slider { public: int SetValue(float v); };        // 0x10014ca0

class c_GAM_dlgCtl {
public:
    int LoadCfg(char *name, int def);               // 0x10109e40
    int Find(unsigned int id)
    {
        for (unsigned int i = 0; i < 60; i++)
            if (m_2b8[i].m_0 == id)
                return i;
        return -1;
    }
    int _00[0xae];
    s_GAM_ctrl14 *m_2b8, *m_2bc;
    int m_2c0;
    int *m_2c4;
    int _2c8[0x18];
    c_GAM_nodeEx *m_328, *m_32c;
    int _330[2];
    c_GAM_slider *m_338, *m_33c;
};

// STUB: GAME 0x10109e40 ebx/ebp swapped for this and the name pointer
int c_GAM_dlgCtl::LoadCfg(char *name, int def)
{
    char path[260];
    int len = GAM_StrLen(name);
    if (!len)
        return -1;
    GAM_ZeroMem(path, sizeof(path));
    GAM_StrCpy(path, "cfg\\");
    int pl = GAM_StrLen("cfg\\");
    GAM_StrCpy(path + pl, name);
    GAM_StrCpy(path + pl + len, ".ctr");
    if (!BF_FileExist(path))
        return -1;
    void *f = BF_FileOpen(path, 0x80000000, 0);
    s_GAM_ctrHdr h;
    BF_FileRead(f, &h, sizeof(h));
    if (h.m_0 != 0x43545253 || h.m_4 != 0xc)
        return -1;
    unsigned int i;
    if (!def) {
        if (m_2b8)
            delete m_2b8;
        if (h.m_8 > 0x200)
            COM_message("c_OPT_Controls::Load() error1");
        m_2b8 = new s_GAM_ctrl14[0x200];
        BF_FileRead(f, m_2b8, h.m_8 * sizeof(s_GAM_ctrl14));
        s_GAM_ctrl14 *buf = new s_GAM_ctrl14[60];
        GAM_ZeroMem(buf, 60 * sizeof(s_GAM_ctrl14));
        for (i = 0; i < 60; i++)
            buf[i].m_0 = g_102088a0[i];
        for (i = 0; i < 60; i++)
            for (unsigned int k = 0; k < h.m_8; k++)
                if (m_2b8[k].m_0 == buf[i].m_0) {
                    buf[i] = m_2b8[k];
                    break;
                }
        if (m_2b8)
            delete m_2b8;
        m_2b8 = buf;
    } else {
        if (m_2bc)
            delete m_2bc;
        if (h.m_8 > 0x200)
            COM_message("c_OPT_Controls::Load() error1");
        m_2bc = new s_GAM_ctrl14[0x200];
        BF_FileRead(f, m_2bc, h.m_8 * sizeof(s_GAM_ctrl14));
        s_GAM_ctrl14 *buf = new s_GAM_ctrl14[60];
        GAM_ZeroMem(buf, 60 * sizeof(s_GAM_ctrl14));
        for (i = 0; i < 60; i++)
            buf[i].m_0 = g_102088a0[i];
        for (i = 0; i < 60; i++)
            for (unsigned int k = 0; k < h.m_8; k++)
                if (m_2bc[k].m_0 == buf[i].m_0) {
                    buf[i] = m_2bc[k];
                    break;
                }
        if (m_2bc)
            delete m_2bc;
        m_2bc = buf;
    }
    m_328->SetMode(m_2b8[Find(0x28)].m_14);
    m_32c->SetMode(m_2b8[Find(0x29)].m_14);
    m_338->SetValue(*(float *)&m_2b8[Find(0x2a)].m_14);
    m_33c->SetValue(*(float *)&m_2b8[Find(0x2b)].m_14);
    if (m_2c4) {
        delete m_2c4;
        m_2c4 = NULL;
        m_2c0 = 0;
    }
    BF_FileSeek(f, h.m_4 + h.m_8 * sizeof(s_GAM_ctrl14));
    s_GAM_ctrChunk c;
    if (BF_FileRead(f, &c, sizeof(c)) && c.m_0 == 0x78686663 && c.m_c) {
        int *p = new int[c.m_c];
        if (BF_FileRead(f, p, c.m_c * 4) == c.m_c * 4) {
            m_2c0 = c.m_c;
            m_2c4 = p;
            BF_FileClose(f);
            return 0;
        }
        delete p;
    }
    BF_FileClose(f);
    return 0;
}

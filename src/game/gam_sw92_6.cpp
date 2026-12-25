// Sound options page: handler of the check boxes, buttons, lists and sliders.
#include <windows.h>

struct s_SNDS_OptionsParams {
    int m_0, m_4, m_8, m_c, m_10, m_14, m_18;
};
struct s_SNDS_SoundCapability { int m_0; int _04[7]; };
struct s_SNDS_SoundCapabilityExt { int _00[0x21]; };
struct s_SNDS_BufferFormat { int m_0, m_4, m_8, m_c; };
struct s_SNDS_RestartData { int m_0, m_4, m_8, m_c, m_10, m_14, m_18, m_1c; };

__declspec(dllimport) int SNDS_GetOptionsParams(s_SNDS_OptionsParams *p);
__declspec(dllimport) int SNDS_SetOptionsParams(s_SNDS_OptionsParams *p);
__declspec(dllimport) int SNDS_Mixer_SetLineLevel(unsigned long a, unsigned long b, unsigned long c);
__declspec(dllimport) int SNDS_Mixer_SetExtControl(unsigned long a, unsigned long b);
__declspec(dllimport) int SNDS_StopCapture();
__declspec(dllimport) int SNDS_ReleaseCaptureBuffer();
__declspec(dllimport) int SNDS_StartCapture();
__declspec(dllimport) int SNDS_CreateCaptureBuffer(void (*f)(void *, unsigned long, void *), void *arg,
                                                   s_SNDS_BufferFormat *fmt, unsigned long n);
__declspec(dllimport) int SNDS_TestSoundCapabilities(HWND w, s_SNDS_SoundCapability *a, s_SNDS_SoundCapabilityExt *b);
__declspec(dllimport) int SNDS_Restart(s_SNDS_RestartData *d);
__declspec(dllimport) void SNDS_DoTick();
__declspec(dllimport) int SNDS_PlaySound(unsigned long a, unsigned long id, void *ctrl, unsigned long b,
                                         unsigned long c, unsigned long d, unsigned long e, unsigned long f);
__declspec(dllimport) int SNDS_PlaySpeech(unsigned long player, unsigned long id, void *ctrl, unsigned long a,
                                          unsigned long b, unsigned long c, unsigned long d);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_WSprintf(unsigned short *dst, const unsigned short *fmt, ...); // 0x10023390
unsigned int GAM_10023a30();                        // 0x10023a30
void GAM_MusicSwitch(int fade, int a);              // 0x100e41a0
int GAM_MusicTick();                                // 0x100e3e50
void GAM_Music_Release();                           // 0x100e40e0
int GAM_LoadSscList();                              // 0x100e3fb0
void GAM_MusicPause(int resume);                    // 0x100e3c60
void GAM_LoadAudioCfg(int def);                     // 0x1010b420
struct s_GAM_sndTest { int m_0[0x165]; };
int GAM_1010b670(int dev, s_GAM_sndTest *t, int *lvl); // 0x1010b670
void GAM_VoiceIn(void *d, unsigned long n, void *g); // 0x1010b970

struct s_GUI_bmpSet { int m_00, m_04, m_08, m_0c, m_10; };
struct s_GAM_sndOpt;

class c_GAM_drv15 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual HWND GetWnd();                          // +0x60
};

class c_GAM_node {
public:
    void SetFlagBits(unsigned int f);               // 0x100018f0
    void ClrFlagBits(unsigned int f);               // 0x10001950
    unsigned long GetFlags();                       // 0x100019b0
    int Forward(int code, int a, int b, int c);     // 0x10002520
};
class c_GAM_nodeEx : public c_GAM_node {
public:
    unsigned int GetMode();                         // 0x1000a740
};
class c_GAM_wndText {
public:
    void SetTextW(const unsigned short *s);         // 0x10002c40
    virtual void V0();
    virtual void SetHint(const unsigned short *s);  // +0x04
};
class c_GUI_picS {
public:
    int SetBitmap(s_GUI_bmpSet *s);                 // 0x10004170
};
class c_GAM_combo {
public:
    int GetData(int i);                             // 0x1000b400
    unsigned int Count();                           // 0x1000b420
    int Pick(unsigned int i, int f);                // 0x1000b440
};
class c_GAM_sndPage {
public:
    void Refresh();                                 // 0x1010e5d0
    void Fill(s_GAM_sndOpt *o);                     // 0x1010e6f0
};
class c_GAM_dirDlg {
public:
    void Start(int lvl);                            // 0x1010e2b0
};

extern c_GAM_drv15 *g_1077748c;
extern int g_1071cbe0[];
extern int g_1071cbe8, g_1071cbec, g_1071cbf0, g_1071cbf4, g_1071cbf8, g_1071cbfc;
extern int g_1071cc00, g_1071cc04, g_1071cc08, g_1071cc0c, g_1071cc10, g_1071cc14, g_1071cc18, g_1071cc1c;
extern int g_1071cda4, g_1071cda8, g_1071cdac, g_1071cdb8, g_1071cdc4;
extern float g_1071cdb0, g_1071cdb4, g_1071cdbc, g_1071cdc0;

class c_GAM_voiceDlg : public c_GAM_node {
public:
    int Notify(c_GAM_node *a, unsigned int msg, int b, int c);

    void StopMic()
    {
        SNDS_StopCapture();
        SNDS_ReleaseCaptureBuffer();
        m_fc = 0;
        m_13c = 0;
        m_1cc->SetTextW(WTXT_Get(0x1c44));
        m_1cc->SetHint(WTXT_Get(0x1c62));
        s_GUI_bmpSet bs;
        GAM_ZeroMem(&bs, sizeof(bs));
        bs.m_00 = 0;
        m_1d0->SetBitmap(&bs);
        GAM_ZeroMem(g_1071cbe0, 8);
    }
    void Status(const unsigned short *text)
    {
        POINT pt;
        pt.x = 0;
        pt.y = 0;
        m_118 = GAM_10023a30() + 2000;
        Forward(0x2a, (int)&pt, (int)text, 0);
    }

    int _00[0x3c];
    int m_f0;
    int m_f4, m_f8;                 // +0xf4
    int m_fc, m_100;
    int _104;
    int m_108;
    int _10c[3];
    int m_118, m_11c, m_120, m_124;
    int _128[5];
    int m_13c;
    int _140[3];
    c_GAM_node *m_14c, *m_150;      // +0x14c
    int _154[15];
    c_GAM_combo *m_190, *m_194;
    c_GAM_node *m_198, *m_19c, *m_1a0, *m_1a4, *m_1a8, *m_1ac;
    c_GAM_node *m_1b0, *m_1b4;
    c_GAM_nodeEx *m_1b8, *m_1bc, *m_1c0;
    c_GAM_node *m_1c4, *m_1c8;
    c_GAM_wndText *m_1cc;
    c_GUI_picS *m_1d0;
    c_GAM_node *m_1d4, *m_1d8;
};

// STUB: GAME 0x1010ce40 complete, 82 % aligned, frame 0x9c smaller
int c_GAM_voiceDlg::Notify(c_GAM_node *a, unsigned int msg, int b, int c)
{
    int res = 0;
    switch (msg) {
    case 0x201:
        if (a == m_1b4) {
            s_SNDS_OptionsParams p;
            SNDS_GetOptionsParams(&p);
            p.m_10 = b == 1;
            SNDS_SetOptionsParams(&p);
            g_1071cc10 = p.m_10;
            res = 1;
        }
        if (a == m_1b8) {
            g_1071cc14 = b == 1;
            ((c_GAM_sndPage *)this)->Refresh();
        }
        if (a == m_1bc) {
            s_SNDS_OptionsParams p;
            SNDS_GetOptionsParams(&p);
            p.m_0 = b == 1;
            SNDS_SetOptionsParams(&p);
            g_1071cc18 = p.m_0;
        }
        if (a == m_1c0) {
            g_1071cc1c = b == 1;
            ((c_GAM_sndPage *)this)->Refresh();
        }
        if (a == m_1b0) {
            g_1071cbfc = b == 1;
            if (g_1071cbfc) {
                m_14c->SetFlagBits(0x20);
                m_150->ClrFlagBits(0x20);
            } else {
                m_14c->ClrFlagBits(0x20);
                m_150->SetFlagBits(0x20);
                if (m_fc)
                    StopMic();
            }
        }
        if (a == m_1c4) {
            g_1071cc04 = b == 1;
            SNDS_Mixer_SetExtControl(1, g_1071cc04);
        }
        break;
    case 0x101:
        if (a == m_1d4) {
            if (m_fc)
                StopMic();
            GAM_LoadAudioCfg(1);
            ((c_GAM_sndPage *)this)->Fill((s_GAM_sndOpt *)&g_1071cbe8);
            s_SNDS_OptionsParams p;
            SNDS_GetOptionsParams(&p);
            p.m_4 = g_1071cbec;
            p.m_8 = g_1071cbe8;
            p.m_10 = g_1071cc10;
            p.m_0 = g_1071cc18;
            SNDS_SetOptionsParams(&p);
            SNDS_Mixer_SetLineLevel(1, 0, g_1071cc08);
            SNDS_Mixer_SetExtControl(1, g_1071cc04);
            res = 1;
        }
        if (a == m_1d8) {
            if (m_fc)
                StopMic();
            int lvl;
            s_GAM_sndTest t;
            s_SNDS_SoundCapability cap;
            s_SNDS_SoundCapabilityExt ext;
            GAM_1010b670(g_1071cbf4, &t, &lvl);
            SNDS_TestSoundCapabilities(g_1077748c->GetWnd(), &cap, &ext);
            s_SNDS_RestartData rd;
            GAM_ZeroMem(&rd, sizeof(rd));
            rd.m_0 = t.m_0[1];
            rd.m_1c = 0x10;
            rd.m_14 = 2;
            rd.m_18 = 0xac44;
            rd.m_10 = t.m_0[6];
            rd.m_c = t.m_0[5];
            rd.m_8 = 1;
            if (!(m_1b8->GetFlags() & 0x40) && !m_1b8->GetMode())
                rd.m_4 = cap.m_0;
            if (!(m_1c0->GetFlags() & 0x40) && !m_1c0->GetMode())
                rd.m_8 = 0;
            m_11c = g_1071cbf4;
            m_124 = !rd.m_4;
            m_120 = rd.m_8;
            GAM_MusicSwitch(200, 200);
            unsigned int end = GAM_10023a30() + 200;
            while (end > GAM_10023a30()) {
                SNDS_DoTick();
                GAM_MusicTick();
            }
            GAM_Music_Release();
            SNDS_Restart(&rd);
            ((c_GAM_sndPage *)this)->Refresh();
            GAM_LoadSscList();
            GAM_MusicPause(1);
            res = 1;
        }
        if (a == m_1c8)
            ((c_GAM_dirDlg *)this)->Start(g_1071cbf8);
        if (a == (c_GAM_node *)m_1cc) {
            if (m_fc) {
                StopMic();
            } else {
                s_SNDS_BufferFormat fmt;
                GAM_ZeroMem(&fmt, sizeof(fmt));
                fmt.m_0 = m_f0;
                fmt.m_4 = 0x10;
                fmt.m_8 = 1;
                if (SNDS_CreateCaptureBuffer(GAM_VoiceIn, this, &fmt, 0x8c) && SNDS_StartCapture()) {
                    m_1cc->SetTextW(WTXT_Get(0x1c45));
                    m_1cc->SetHint(WTXT_Get(0x1c63));
                    m_fc = 1;
                }
            }
        }
        break;
    case 0x701:
        if (a == (c_GAM_node *)m_190) {
            s_SNDS_OptionsParams p;
            SNDS_GetOptionsParams(&p);
            int old = p.m_14;
            p.m_14 = m_190->GetData(b);
            if (!SNDS_SetOptionsParams(&p)) {
                g_1071cbf8 = old;
                for (unsigned int i = 0; i < m_190->Count(); i++)
                    if (m_190->GetData(i) == g_1071cbf8) {
                        m_190->Pick(i, 1);
                        break;
                    }
            } else
                g_1071cbf8 = p.m_14;
            ((c_GAM_sndPage *)this)->Refresh();
            res = 1;
        }
        if (a == (c_GAM_node *)m_194) {
            g_1071cc0c = m_194->GetData(b);
            ((c_GAM_sndPage *)this)->Refresh();
            res = 1;
        }
        break;
    case 0x902:
        if (a == m_1a0) {
            s_SNDS_OptionsParams p;
            SNDS_GetOptionsParams(&p);
            p.m_4 = b;
            SNDS_SetOptionsParams(&p);
            g_1071cbec = p.m_4;
            if (!m_100) {
                g_1071cdb8 = 0x28a;
                g_1071cdb0 = -4.0f;
                g_1071cdb4 = 1.0f;
                g_1071cdc4 = 0x28b;
                g_1071cdbc = 4.0f;
                g_1071cdc0 = 1.0f;
                SNDS_PlaySound(m_f4, 0x28a, (void *)8, (unsigned long)this, 0, 0x8200ffff, 0, 0);
                SNDS_PlaySound(m_f4, 0x28b, (void *)9, (unsigned long)this, 0, 0x8200ffff, 0, 0);
                m_100 = 1;
            }
            unsigned short text[128];
            GAM_WSprintf(text, L"%s: %d%%", WTXT_Get(0x1c36), b);
            Status(text);
            res = 1;
            break;
        }
        if (a == m_1a4) {
            g_1071cda4 = 0;
            g_1071cda8 = 0;
            g_1071cdac = 0xca;
            SNDS_PlaySpeech(m_f8, 0xca, (void *)7, (unsigned long)this, 0, 0x8200ffff, 0);
        }
    case 0x901:
        if (a == m_19c) {
            s_SNDS_OptionsParams p;
            SNDS_GetOptionsParams(&p);
            p.m_8 = b;
            SNDS_SetOptionsParams(&p);
            g_1071cbe8 = p.m_8;
            unsigned short text[128];
            GAM_WSprintf(text, L"%s: %d%%", WTXT_Get(0x1c35), b);
            Status(text);
            res = 1;
        }
        if (a == m_1a0) {
            s_SNDS_OptionsParams p;
            SNDS_GetOptionsParams(&p);
            p.m_4 = b;
            SNDS_SetOptionsParams(&p);
            g_1071cbec = p.m_4;
            if (m_100) {
                g_1071cdc4 = 0xb93;
                g_1071cdbc = 0.0f;
                g_1071cdc0 = 0.0f;
                SNDS_PlaySound(m_f4, 0xb93, (void *)9, (unsigned long)this, 0, 0x8200ffff, 0, 0);
                m_100 = 0;
            }
            unsigned short text[128];
            GAM_WSprintf(text, L"%s: %d%%", WTXT_Get(0x1c36), b);
            Status(text);
            res = 1;
        }
        if (a == m_1a4) {
            s_SNDS_OptionsParams p;
            SNDS_GetOptionsParams(&p);
            p.m_c = b;
            SNDS_SetOptionsParams(&p);
            g_1071cbf0 = p.m_c;
            unsigned short text[128];
            GAM_WSprintf(text, L"%s: %d%%", WTXT_Get(0x1c37), b);
            Status(text);
            res = 1;
        }
        if (a == m_198) {
            g_1071cbf4 = b;
            s_GAM_sndTest t;
            GAM_1010b670(b, &t, &m_108);
            s_SNDS_OptionsParams p;
            SNDS_GetOptionsParams(&p);
            if (!m_108)
                p.m_0 = 0;
            else
                p.m_0 = m_1bc->GetMode() == 1;
            p.m_18 = (unsigned int)(b * 90) / 5 + 10;
            SNDS_SetOptionsParams(&p);
            ((c_GAM_sndPage *)this)->Refresh();
            unsigned short text[128];
            GAM_WSprintf(text, WTXT_Get(0x1c32), t.m_0[1]);
            Status(text);
        }
        if (a == m_1a8) {
            g_1071cc00 = b;
            SNDS_Mixer_SetLineLevel(1, 0, b);
        }
        if (a == m_1ac)
            g_1071cc08 = b;
        break;
    case 0x80001001:
        m_1c8->ClrFlagBits(0x40);
        res = 1;
        break;
    case 0x80001002:
        m_13c = 1;
        res = 1;
        break;
    case 0x80001003:
        m_13c = 0;
        res = 1;
        break;
    }
    return res;
}

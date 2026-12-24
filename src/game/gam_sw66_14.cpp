#include <windows.h>

class c_GAM_self {
public:
    c_GAM_self();                                   // 0x100256e0
    int m_0[12];
};
struct s_GAM_mtl30;
struct s_GUI_k30;
struct s_GAM_key5 { int m_0[5]; };
struct s_GAM_par20;
struct s_ED_key;

class c_GUI_track {
public:
    int Sample(int t, s_GUI_k30 *out);              // 0x10026a50
};
class c_GAM_mtlPair {
public:
    void SetB(s_GAM_mtl30 *m, unsigned int fl);     // 0x10025ec0
};
class c_GAM_par2 {
public:
    int SetB(const s_GAM_par20 *p, int mask);       // 0x10026020
};
class c_GAM_trackS {
public:
    int SetTime(int t);                             // 0x100264e0
};
class c_ED_tracks {
public:
    int Near(int frame, s_ED_key *out, int dir);    // 0x10026090
    int SampleKey(int t, s_GAM_mtl30 *out, s_GAM_key5 *k); // 0x10026b40

    unsigned char _00[0x130];
    int m_130;                      // current frame
    unsigned char _134[0x188 - 0x134];
    int m_188;                      // first frame
    int m_18c;                      // last frame
    int _190;
    int m_194;                      // loop
    int _198[3];
    int m_1a4;                      // kind
};

extern int g_10224354;
extern float g_10224360;

#define APPLY66(frame)                                                                  \
    {                                                                                   \
        c_GAM_self k;                                                                   \
        s_GAM_key5 k5;                                                                  \
        switch (s->m_1a4) {                                                             \
        case 2:                                                                         \
            if (!s->SampleKey(frame, (s_GAM_mtl30 *)&k, &k5)) {                         \
                ((c_GAM_mtlPair *)s)->SetB((s_GAM_mtl30 *)&k, 0xf);                     \
                ((c_GAM_par2 *)s)->SetB((const s_GAM_par20 *)&k5, 0xf);                 \
            }                                                                           \
            break;                                                                      \
        case 1:                                                                         \
            if (!((c_GUI_track *)s)->Sample(frame, (s_GUI_k30 *)&k))                    \
                ((c_GAM_mtlPair *)s)->SetB((s_GAM_mtl30 *)&k, 0xf);                     \
            break;                                                                      \
        }                                                                               \
    }

inline c_ED_tracks *ED_SelTrack66(HWND w)
{
    int sel = SendDlgItemMessageA(w, 0x493, LB_GETCARETINDEX, 0, 0);
    if (sel == -1)
        return 0;
    int d = SendDlgItemMessageA(w, 0x493, LB_GETITEMDATA, sel, 0);
    return (c_ED_tracks *)(d == -1 ? 0 : d);
}

// STUB: GAME 0x1002cfe0 tail merging of the apply blocks, logic complete
int ED_TrackCmd(HWND w, int cmd)
{
    c_ED_tracks *s = ED_SelTrack66(w);
    int frame;
    switch (cmd) {
    case 1:
        frame = s->m_188;
        APPLY66(frame)
        break;
    case 2:
        frame = s->Near(s->m_130 - 1, 0, 1);
        if (frame == (int)0x80000001 || frame == (int)0x80000002)
            return 0;
        APPLY66(frame)
        break;
    case 3:
        frame = s->m_130 - 1;
        if (frame < s->m_188)
            return 0;
        APPLY66(frame)
        break;
    case 4:
        frame = s->Near(s->m_130 + 1, 0, 2);
        if (frame == (int)0x80000001 || frame == (int)0x80000002)
            return 0;
        APPLY66(frame)
        break;
    case 5:
        frame = s->m_130 + 1;
        if (frame > s->m_18c) {
            ED_TrackCmd(w, 1);
            if (!s->m_194) {
                if (g_10224354) {
                    SetDlgItemTextA(w, 0x413, ">");
                    g_10224354 = 0;
                    return 0;
                }
                SetDlgItemTextA(w, 0x413, "| |");
                g_10224354 = 1;
                if (SendDlgItemMessageA(w, 0x493, LB_GETSELCOUNT, 0, 0) != 1)
                    g_10224360 = 0.0f;
            }
            return 0;
        }
        APPLY66(frame)
        break;
    case 6:
        frame = s->m_18c;
        APPLY66(frame)
        break;
    case 7:
        frame = s->Near(s->m_188, 0, 1);
        if (frame == (int)0x80000001 || frame == (int)0x80000002)
            return 0;
        ((c_GAM_trackS *)s)->SetTime(frame);
        break;
    case 8:
        frame = s->Near(s->m_18c, 0, 2);
        if (frame == (int)0x80000001 || frame == (int)0x80000002)
            return 0;
        ((c_GAM_trackS *)s)->SetTime(frame);
        break;
    default:
        return 0;
    }
    SendDlgItemMessageA(w, 0x495, 0x8004, frame, 1);
    return 0;
}

#include <windows.h>
#include <ctype.h>
#include <string.h>

__declspec(dllimport) int SNDS_PlaySound(unsigned long player, unsigned long id, void *p, unsigned long a,
                                         unsigned long b, unsigned long c, unsigned long d, unsigned long e);
__declspec(dllimport) unsigned long COM_SndExt_GetPlayer(unsigned long n);

#define VT10(a) virtual void V##a##0(); virtual void V##a##1(); virtual void V##a##2(); virtual void V##a##3(); virtual void V##a##4(); \
    virtual void V##a##5(); virtual void V##a##6(); virtual void V##a##7(); virtual void V##a##8(); virtual void V##a##9();
class c_GAM_drvN {
public:
    VT10(0) VT10(1) VT10(2) VT10(3) VT10(4) VT10(5) VT10(6) VT10(7) VT10(8) VT10(9)
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void FreeTex(int id);                   // +0x19c
};
extern c_GAM_drvN *g_1077748c;
extern HANDLE g_1077774c;

struct s_GAM_queued { int m_0; int m_4; int _08[4]; float m_18; int m_1c; s_GAM_queued *m_20; };

extern unsigned int g_10224db4;
extern float g_10225404, g_10224dd0, g_10224db0, g_10224ff0, g_10224dd4;
extern int g_102245a4;
extern void *g_10224dbc;
extern int g_10224fec, g_10224dc0, g_10224590, g_10224fe8, g_10224dac, g_10224ff4, g_10224578, g_102253f8;
extern int g_10224db8, g_102245a0;
extern unsigned int g_1022457c;
extern void *g_10224588, *g_10224dcc, *g_10224580;
extern void *g_10224584;
extern char g_10224ff8[];

int GAM_CreditsLine();                                      // 0x100353e0

// STUB: GAME 0x10034e60 block layout of the two switches differs, logic complete
int GAM_CreditsTick(float dt)
{
    if (0 == (g_10224db4 & 1))
        return -1;
    g_10225404 -= dt;
    if (g_10225404 > 0.0f)
        return 0;
    g_10225404 = 0.0f;
    {
        while (0 != (g_10224db4 & 2)) {
            int len = 0;
            g_10224dc0 = 0;
            int esc = 0;
            int cmd = 0;
            for (;;) {
                if (esc) {
                    char *buf = (char *)g_10224dbc;
                    switch (buf[g_102245a4]) {
                    case '*': case 'B': case 'C': case 'D': case 'F': case 'J': case 'M': case 'P': case 'S':
                    case 'Y': case 'b': case 'c': case 'd': case 'f': case 'j': case 'm': case 'p': case 's': case 'y':
                        g_10224ff8[len++] = '\\';
                        cmd = 1;
                        g_10224ff8[len++] = tolower(((char *)g_10224dbc)[g_102245a4]);
                        g_102245a4++;
                        break;
                    case 'N': case 'R': case 'n': case 'r':
                        g_102245a4++;
                        g_10224ff8[len] = 0;
                        goto done;
                    case 'T': case 't': {
                        for (int k = 0; k < g_10224fec; k++)
                            g_10224ff8[len++] = ' ';
                        g_102245a4++;
                        break;
                    }
                    default:
                        g_102245a4++;
                        break;
                    }
                    esc = 0;
                }
                char c = ((char *)g_10224dbc)[g_102245a4];
                switch (c) {
                case 0:
                    g_10224db4 |= 2;
                    g_102245a4 = 0;
                    return 1;
                case '\t': case '\n': case '\r':
                    g_102245a4++;
                    if (cmd) {
                        g_10224ff8[len] = 0;
                        goto done;
                    }
                    break;
                case '\\':
                    g_102245a4++;
                    esc = 1;
                    break;
                default:
                    g_10224ff8[len++] = c;
                    g_102245a4++;
                    break;
                }
            }
        done:
            if (GAM_CreditsLine())
                g_10224db4 &= ~2;
        }
    }

    g_10224dd0 += dt;
    while (g_10224dd0 > g_10224db0) {
        g_10224dd0 -= g_10224db0;
        char c = g_10224ff8[g_10224dc0];
        if (!c) {
            g_10224db4 |= 6;
            break;
        }
        if (c != ' ') {
            if (c == '-')
                SNDS_PlaySound(COM_SndExt_GetPlayer(2), g_10224db8, 0, 5, 0, 0xffff, 0, 0);
            else
                SNDS_PlaySound(COM_SndExt_GetPlayer(2), g_102245a0, 0, 5, 0, 0xffff, 0, 0);
        }
        g_10224dc0++;
    }

    if (g_10224db4 & 4) {
        while (g_10224590 >= g_10224fe8) {
            if (((void **)g_10224588)[g_10224dac]) {
                HeapFree(g_1077774c, 0, ((void **)g_10224588)[g_10224dac]);
                ((void **)g_10224588)[g_10224dac] = 0;
            }
            g_10224dac = (g_10224dac + 1) % (int)g_1022457c;
            g_10224590--;
        }
        ((char **)g_10224588)[g_10224ff4] = (char *)HeapAlloc(g_1077774c, 0, g_10224dc0 + 1);
        if (((char **)g_10224588)[g_10224ff4]) {
            for (int i = 0; i <= g_10224dc0; i++)
                ((char **)g_10224588)[g_10224ff4][i] = g_10224ff8[i];
            ((int *)g_10224dcc)[g_10224ff4] = g_10224578;
            ((int *)g_10224580)[g_10224ff4] = g_102253f8;
            g_10224ff4 = (g_10224ff4 + 1) % (int)g_1022457c;
            g_10224590++;
        }
        g_10224db4 &= ~4;
    }

    if (g_10224584) {
        while (g_10224584 && ((s_GAM_queued *)g_10224584)->m_1c == 4) {
            s_GAM_queued *q = (s_GAM_queued *)g_10224584;
            g_10224584 = q->m_20;
            g_1077748c->FreeTex(q->m_4);
            if (q)
                HeapFree(g_1077774c, 0, q);
        }
        if (g_10224584) {
            s_GAM_queued **pp = &((s_GAM_queued *)g_10224584)->m_20;
            while (*pp) {
                s_GAM_queued *q = *pp;
                if (q->m_1c != 4)
                    break;
                *pp = q->m_20;
                g_1077748c->FreeTex(q->m_4);
                if (q)
                    HeapFree(g_1077774c, 0, q);
                if (!*pp)
                    break;
                pp = &(*pp)->m_20;
            }
        }
    }

    for (s_GAM_queued *q = (s_GAM_queued *)g_10224584; q; q = q->m_20) {
        if (q->m_1c == 0) {
            q->m_18 += dt;
            if (q->m_18 >= g_10224ff0) {
                q->m_1c = 1;
                q->m_18 = 0.0f;
            }
        } else if (q->m_1c == 2) {
            q->m_18 += dt;
            if (q->m_18 >= g_10224dd4) {
                q->m_1c = 4;
                q->m_18 = 0.0f;
            }
        }
    }
    return 0;
}

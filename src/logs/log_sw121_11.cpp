// logs.dll: compiler of the particle and shader text files (ptc.txt, shader_*.txt).
#include <windows.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long ulong;

extern HANDLE g_110cb9f0;

struct s_PtcAnim {              // 0x1c bytes, sprite definition
    ulong *m_data;              // +0x00 frames
    int m_n;                    // +0x04
    float m_u0;                 // +0x08
    float m_v0;                 // +0x0c
    float m_u1;                 // +0x10
    float m_v1;                 // +0x14
    float m_18;                 // +0x18
};

struct s_PtcKey {               // 0x58 bytes
    float m_t0;                 // +0x00
    float m_t1;                 // +0x04
    float m_rate;               // +0x08
    float m_0c[8];              // +0x0c
    float m_2c[2];              // +0x2c
    float m_34[2];              // +0x34
    float m_3c[6];              // +0x3c
    float m_54;                 // +0x54
};

struct s_PtcSpr {               // 0x78 bytes
    char m_name[12];            // +0x00
    float m_t0;                 // +0x0c
    float m_t1;                 // +0x10
    float m_rate;               // +0x14
    float m_invRate;            // +0x18
    float m_life;               // +0x1c
    float m_20;                 // +0x20
    float m_24;                 // +0x24
    float m_28;                 // +0x28
    float m_2c;                 // +0x2c
    int m_30;                   // +0x30
    int m_mode;                 // +0x34
    float m_38[6];              // +0x38
    float m_50[6];              // +0x50
    float m_68;                 // +0x68
    unsigned char m_6c, m_6d, m_6e, m_6f; // +0x6c
    int m_nKey;                 // +0x70
    s_PtcKey *m_key;            // +0x74
};

struct s_PtcDef {               // 0x30 bytes
    char m_name[12];            // +0x00
    int m_n;                    // +0x0c
    s_PtcSpr *m_spr;            // +0x10
    float m_repeat;             // +0x14
    float m_duration;           // +0x18
    float m_radius;             // +0x1c
    float m_maxDist;            // +0x20
    int m_noVis;                // +0x24
    ulong m_sound;              // +0x28
    float m_2c;                 // +0x2c
};

struct s_SHstage {
    unsigned char a, b, c;
};

struct s_SHsrcpass {            // 0x20 bytes
    int _00;
    unsigned char m_c0, m_c1, m_c2, m_c3, m_c4, m_c5, m_c6; // +0x04
    char _0b;
    int m_0c;                   // +0x0c
    int m_stages;               // +0x10
    s_SHstage m_st[4];          // +0x14
};

struct s_SHdesc {
    ulong m_n;                  // +0x00
    s_SHsrcpass m_pass[4];      // +0x04
    int m_84;                   // +0x84
};

extern s_PtcAnim g_10f9b790[200];
extern s_PtcDef g_10fa3ce0[200];
extern s_SHdesc *g_10ff79b0;
extern int g_10fa3870;
extern char *g_10fa3874;
extern int g_10fa3878;
extern int g_10fa387c;
extern int g_10fa38d0;
extern int g_10fa3cd8;

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void COM_message(char *fmt, ...); // 0x101383a0
void *BF_FileOpen(char *name, ulong mode); // 0x1001a0f0
unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
ulong BF_FileRead(void *f, void *buf, ulong n); // 0x1001a7a0
void BF_FileClose(void *f); // 0x1001a2c0
int COM_TXT_strings_same(char *a, char *b); // 0x10138610
void LOG_100dd590(char *token); // 0x100dd590
int LOG_100dd6d0(char *token); // 0x100dd6d0

#define NEXT LOG_100dd590(tok)
#define TOKI (NEXT, atoi(tok))
#define TOKF (NEXT, atof(tok))

static __forceinline int CompFunc(char *s)
{
    if (COM_TXT_strings_same(s, "greater"))
        return 4;
    if (COM_TXT_strings_same(s, "equal"))
        return 2;
    if (COM_TXT_strings_same(s, "less"))
        return 1;
    if (COM_TXT_strings_same(s, "lessequal"))
        return 3;
    if (COM_TXT_strings_same(s, "greaterequal"))
        return 5;
    if (COM_TXT_strings_same(s, "notequal"))
        return 6;
    if (COM_TXT_strings_same(s, "always"))
        return 7;
    LG(1, "COM_CompFunc_Get : %s", s);
    return 4;
}

// STUB: LOGS 0x100dd760 register allocation; reread, 200 random files equal (real/r129a.py)
int LOG_100dd760(char *name)
{
    char tok[100];
    float scale;
    s_PtcDef *def;
    s_PtcSpr *spr;
    s_PtcKey *key;
    s_SHsrcpass *pass;
    s_SHstage *stage;
    g_10fa3878 = 0;
    if (!*name)
        return 0;
    LG(0xd, "COM Compile File : %s", name);
    void *f = BF_FileOpen(name, 0);
    if (!f) {
        LG(1, "File not found: %s", name);
        return 0;
    }
    g_10fa387c = (int)BF_FileSize(f);
    g_10fa3874 = (char *)HeapAlloc(g_110cb9f0, 0, g_10fa387c);
    BF_FileRead(f, g_10fa3874, g_10fa387c);
    BF_FileClose(f);
    g_10fa3cd8 = 0;
    g_10fa3870 = 1;
    while (g_10fa3cd8 < g_10fa387c) {
        g_10fa38d0 = 1;
        NEXT;
        if (g_10fa3cd8 >= g_10fa387c)
            break;
        g_10fa38d0 = 0;
        int cmd = LOG_100dd6d0(tok);
        switch (cmd) {
        case -1:
        case 0x47:
            break;
        case 0: {
            ulong i = TOKI;
            if (i < 200) {
                g_10f9b790[i].m_data = 0;
                float x = (float)TOKF;
                float y = (float)TOKF;
                float s = (float)TOKF;
                g_10f9b790[i].m_n = TOKI;
                float half = s * 0.7f;
                g_10f9b790[i].m_u0 = x - half;
                g_10f9b790[i].m_v0 = y - half;
                g_10f9b790[i].m_u1 = half + x;
                g_10f9b790[i].m_v1 = half + y;
                g_10f9b790[i].m_18 = 1.0f;
            } else {
                LG(1, "ptc_sprite %d out of range <0,%d>", i, 200);
                NEXT;
                NEXT;
                NEXT;
                NEXT;
                g_10fa3878++;
            }
            break;
        }
        case 1: {
            ulong i = TOKI;
            if (i < 200) {
                g_10f9b790[i].m_18 = (float)TOKF;
                ulong n = TOKI;
                g_10f9b790[i].m_n = n;
                g_10f9b790[i].m_data = (ulong *)HeapAlloc(g_110cb9f0, 0, n * 4);
                for (ulong j = 0; j < n; j++)
                    g_10f9b790[i].m_data[j] = TOKI;
            } else {
                LG(1, "ptc_sprite %d out of range <0,%d>", i, 200);
                g_10fa3878++;
            }
            break;
        }
        case 2: {
            ulong i = TOKI;
            if (i < 200) {
                def = &g_10fa3ce0[i];
                for (ulong j = 0; j < (ulong)def->m_n; j++) {
                    if (def->m_spr[j].m_key) {
                        HeapFree(g_110cb9f0, 0, def->m_spr[j].m_key);
                        def->m_spr[j].m_key = 0;
                    }
                }
                if (def->m_spr) {
                    HeapFree(g_110cb9f0, 0, def->m_spr);
                    def->m_spr = 0;
                }
                def->m_n = 0;
                def->m_sound = 0;
                NEXT;
                if (strlen(tok) >= 10)
                    tok[9] = 0;
                strcpy(def->m_name, tok);
                def->m_duration = (float)TOKF;
                NEXT;
                double v = atof(tok);
                def->m_repeat = (float)v;
                if (v < 0.01) {
                    LG(2, "eff repeat to small: %f", v);
                    def->m_repeat = 0.01f;
                }
                scale = 1.0f;
                def->m_2c = 1.0f;
            } else {
                LG(1, "ptc_eff %d out of range <0,%d>", i, 200);
                NEXT;
                NEXT;
                NEXT;
                g_10fa3878++;
            }
            break;
        }
        case 3: {
            def->m_radius = (float)TOKF * scale;
            float d = (float)TOKF * scale;
            def->m_maxDist = d * d;
            def->m_noVis = TOKI == 0;
            break;
        }
        case 4:
            scale = (float)TOKF;
            break;
        case 5:
            def->m_sound = TOKI;
            break;
        case 6: {
            ulong i = TOKI;
            if (i < 200) {
                g_10f9b790[i].m_data = 0;
                g_10f9b790[i].m_u0 = (float)TOKF;
                g_10f9b790[i].m_v0 = (float)TOKF;
                g_10f9b790[i].m_u1 = (float)TOKF;
                g_10f9b790[i].m_v1 = (float)TOKF;
                g_10f9b790[i].m_n = TOKI;
                g_10f9b790[i].m_18 = (g_10f9b790[i].m_v1 - g_10f9b790[i].m_v0) /
                                     (g_10f9b790[i].m_u1 - g_10f9b790[i].m_u0);
            } else {
                LG(1, "ptc_qsprite %d out of range <0,%d>", i, 200);
                NEXT;
                NEXT;
                NEXT;
                NEXT;
                g_10fa3878++;
            }
            break;
        }
        case 7:
            def->m_2c = (float)TOKF;
            break;
        case 0xa: {
            s_PtcSpr *a = (s_PtcSpr *)HeapAlloc(g_110cb9f0, 0, (def->m_n + 1) * sizeof(s_PtcSpr));
            if (def->m_spr) {
                memcpy(a, def->m_spr, def->m_n * sizeof(s_PtcSpr));
                if (def->m_spr) {
                    HeapFree(g_110cb9f0, 0, def->m_spr);
                    def->m_spr = 0;
                }
            }
            def->m_spr = a;
            spr = &a[def->m_n];
            def->m_n++;
            memset(spr, 0, sizeof(*spr));
            NEXT;
            if (strlen(tok) >= 10)
                tok[9] = 0;
            strcpy(spr->m_name, tok);
            spr->m_t0 = (float)TOKF;
            spr->m_t1 = (float)TOKF;
            NEXT;
            double r = atof(tok);
            spr->m_rate = (float)r;
            spr->m_invRate = (float)(1.0f / r);
            spr->m_life = (float)TOKF;
            spr->m_20 = (float)TOKF;
            spr->m_24 = 1.0f;
            spr->m_28 = 1.0f;
            spr->m_2c = 0.0f;
            break;
        }
        case 0xb: {
            spr->m_30 = TOKI;
            switch (TOKI) {
            case 0:
                spr->m_mode = 2;
                break;
            case 1:
                spr->m_mode = 1;
                break;
            default:
                COM_message("`ptc_seff_sprite: Unknown render_type");
                break;
            }
            break;
        }
        case 0xc:
            spr->m_24 = (float)TOKF;
            break;
        case 0xd:
            spr->m_28 = (float)TOKF;
            NEXT;
            spr->m_2c = (float)(atof(tok) - spr->m_28);
            if (spr->m_2c > 0.0f) {
                spr->m_2c *= 0.5f;
                spr->m_28 += spr->m_2c;
            } else {
                spr->m_2c = 0.0f;
                spr->m_28 += spr->m_2c;
            }
            break;
        case 0xf:
            spr->m_6c = TOKI > 0;
            spr->m_6d = (unsigned char)TOKI;
            spr->m_6e = (unsigned char)TOKI;
            spr->m_6f = (unsigned char)TOKI;
            break;
        case 0x10:
            spr->m_38[0] = (float)(TOKF * scale);
            spr->m_38[1] = (float)(TOKF * scale);
            spr->m_38[2] = (float)(TOKF * scale);
            spr->m_38[3] = (float)(TOKF * scale);
            spr->m_38[4] = (float)(TOKF * scale);
            spr->m_38[5] = (float)(TOKF * scale);
            break;
        case 0x11:
            spr->m_50[0] = (float)(TOKF * scale);
            spr->m_50[1] = (float)(TOKF * scale);
            spr->m_50[2] = (float)(TOKF * scale);
            spr->m_50[3] = (float)(TOKF * scale);
            spr->m_50[4] = (float)(TOKF * scale);
            spr->m_50[5] = (float)(TOKF * scale);
            break;
        case 0x14: {
            s_PtcKey *a = (s_PtcKey *)HeapAlloc(g_110cb9f0, 0, (spr->m_nKey + 1) * sizeof(s_PtcKey));
            if (spr->m_key) {
                memcpy(a, spr->m_key, spr->m_nKey * sizeof(s_PtcKey));
                if (spr->m_key) {
                    HeapFree(g_110cb9f0, 0, spr->m_key);
                    spr->m_key = 0;
                }
            }
            key = &a[spr->m_nKey];
            spr->m_nKey++;
            spr->m_key = a;
            memset(key, 0, sizeof(*key));
            key->m_t0 = (float)TOKF;
            NEXT;
            double t = atof(tok);
            key->m_t1 = (float)t;
            key->m_rate = (float)(1.0f / (t - key->m_t0));
            break;
        }
        case 0x19:
            key->m_54 = (float)TOKF;
            key->m_3c[0] = (float)(TOKF * scale);
            key->m_3c[1] = (float)(TOKF * scale);
            key->m_3c[2] = (float)(TOKF * scale);
            key->m_3c[3] = (float)(TOKF * scale);
            key->m_3c[4] = (float)(TOKF * scale);
            key->m_3c[5] = (float)(TOKF * scale);
            break;
        case 0x1e:
            key->m_34[0] = (float)(TOKF * 0.0174532924f);
            key->m_34[1] = (float)(TOKF * 0.0174532924f);
            break;
        case 0x1f:
            key->m_2c[0] = (float)(TOKF * scale);
            key->m_2c[1] = (float)(TOKF * scale);
            break;
        case 0x20:
            key->m_0c[0] = (float)TOKF;
            key->m_0c[1] = (float)TOKF;
            key->m_0c[2] = (float)TOKF;
            key->m_0c[3] = (float)TOKF;
            key->m_0c[4] = (float)TOKF;
            key->m_0c[5] = (float)TOKF;
            key->m_0c[6] = (float)TOKF;
            key->m_0c[7] = (float)TOKF;
            break;
        case 0x21:
            spr->m_68 = (float)(TOKF * 0.0174532924f);
            break;
        case 0x46: {
            pass = &g_10ff79b0->m_pass[g_10ff79b0->m_n];
            memset(pass, 0, sizeof(*pass));
            pass->m_c0 = 2;
            pass->m_c1 = 1;
            pass->m_c2 = 3;
            pass->m_c3 = 2;
            pass->m_c4 = 0;
            pass->m_c5 = 0;
            pass->m_c6 = 0;
            pass->m_0c = 1;
            g_10ff79b0->m_n++;
            break;
        }
        case 0x48:
            pass->m_c0 = (unsigned char)TOKI;
            pass->m_c1 = (unsigned char)TOKI;
            NEXT;
            pass->m_c2 = CompFunc(tok);
            break;
        case 0x49:
            pass->m_c3 = (unsigned char)TOKI;
            NEXT;
            pass->m_c4 = CompFunc(tok);
            pass->m_c5 = (unsigned char)TOKI;
            break;
        case 0x4a:
            pass->m_0c = TOKI;
            break;
        case 0x4b:
            NEXT;
            if (COM_TXT_strings_same(tok, "modulate"))
                pass->m_c6 = 1;
            else if (COM_TXT_strings_same(tok, "add"))
                pass->m_c6 = 2;
            else if (COM_TXT_strings_same(tok, "translucent")) {
                pass->m_c6 = 3;
                g_10ff79b0->m_84++;
            } else if (COM_TXT_strings_same(tok, "default"))
                pass->m_c6 = 0;
            else if (COM_TXT_strings_same(tok, "fntblend"))
                pass->m_c6 = 4;
            else {
                LG(1, "sh_phase_blend: %s", tok);
                pass->m_c6 = 1;
            }
            break;
        case 0x4c: {
            int n = pass->m_stages;
            if (n == 4)
                LG(1, "sh_stage : too many stages, limit is %d", n);
            else {
                stage = &pass->m_st[n];
                pass->m_stages = n + 1;
            }
            break;
        }
        case 0x4d:
            stage->a = (unsigned char)TOKI;
            break;
        case 0x4e:
            NEXT;
            if (COM_TXT_strings_same(tok, "modulate"))
                stage->b = 0xb;
            else if (COM_TXT_strings_same(tok, "modulatenotexalpha"))
                stage->b = 0xf;
            else if (COM_TXT_strings_same(tok, "modulatenodif"))
                stage->b = 0x12;
            else if (COM_TXT_strings_same(tok, "add"))
                stage->b = 0xc;
            else if (COM_TXT_strings_same(tok, "overwrite"))
                stage->b = 0xd;
            else if (COM_TXT_strings_same(tok, "addsmooth"))
                stage->b = 0xe;
            else if (COM_TXT_strings_same(tok, "blendtexalpha"))
                stage->b = 0x10;
            else if (COM_TXT_strings_same(tok, "blenddif"))
                stage->b = 0x11;
            else if (COM_TXT_strings_same(tok, "selarg2"))
                stage->b = 0x13;
            else {
                LG(1, "sh_phase_blend: %s", tok);
                stage->b = 0xb;
            }
            break;
        case 0x4f:
            stage->c = 1;
            break;
        default:
            LG(2, "Unknown command: %d", cmd);
            break;
        }
    }
    if (g_10fa3874) {
        HeapFree(g_110cb9f0, 0, g_10fa3874);
        g_10fa3874 = 0;
    }
    return g_10fa3878;
}

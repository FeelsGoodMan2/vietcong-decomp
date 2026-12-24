// Worker 71: setting up a weapon from its definition.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct s_NOD {
    int m_00;
    void *m_04;
    char m_name[0x60];
    unsigned int m_count;           // +0x68
    s_NOD **m_child;                // +0x6c
};
class c_ISKE;
class c_POS;
__declspec(dllimport) int COM_TXT_strings_same_len(char *a, char *b, unsigned long n);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) s_NOD *BES_NOD_Duplicate(s_NOD *n, s_NOD *p, c_POS *pos, unsigned long f);
__declspec(dllimport) void BES_NOD_SetI3DobjFlags(s_NOD *n, unsigned long f);
__declspec(dllimport) s_NOD *BES_GetNod(s_NOD *n, char *name);
__declspec(dllimport) void BES_ReleaseNOD(s_NOD *n);
__declspec(dllimport) s_NOD *BES_Load(char *name, unsigned long f, void *p);
__declspec(dllimport) unsigned long XBES_Add_Scene(s_NOD *n);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void ISKE_RemAttObjExt(c_ISKE *i, s_NOD *n, void *eqp);
__declspec(dllimport) void EQP_Release(void *eqp);
__declspec(dllimport) int SCR_LoadScript2(int name);
__declspec(dllimport) void *SCR_ExecScript(int h, ...);
__declspec(dllimport) char *SCR_GetExecError(int h);

void GAM_WEAP_BES_AddFlash(s_NOD *t, s_NOD **out, unsigned int *n);     // 0x101ce300
int GAM_100cd610(int a, int b);                                          // 0x100cd610
int GAM_AddAttObj(c_ISKE *iske, char *bes, char *eqp, int load, s_NOD **outNod, void **outEqp, int x); // 0x1016ee70

class c_GAM_wmodel {
public:
    void Load(int a);                               // 0x100ca360
    int _00[11];
};
extern c_GAM_wmodel g_106bf1a8[];
class c_GAM_psOwner {
public:
    void PreloadSounds(int all);                    // 0x101c58b0
};
class c_GAM_wpnDef12 {
public:
    void LoadModels(int fpv);                       // 0x101c59e0
};
class s_GAM_eqpOwner;
class s_GAM_eqpAtt {
public:
    void OnPlayer(s_GAM_eqpOwner *pl);              // 0x100cdcc0
};
class c_GAM_leadList { public: int m_0; };
extern c_GAM_leadList g_106b4508;

struct c_WEAP_missile {
    char m_name[0x58];
    s_NOD *m_58;
};
extern c_WEAP_missile *g_1082cec4[0x20];
extern int g_10777d28;

struct s_GAM_shot71 {
    int m_0;
    int m_4;                        // missile type
    int _08[0x27];
};
struct s_GAM_mode71 {
    int _00[0x2d];
    unsigned int m_b4;
    s_GAM_shot71 *m_b8;
    int _bc[2];
};
struct s_GAM_wpInfo71 {
    int m_0;
    int _04[8];
    char m_24[0x28];                // bes of the model hung on the body
    char m_4c[0x28];                // its eqp
    int m_74;
    int _78;
    int m_7c;
    int _80[0x24];
    unsigned int m_110;
    s_GAM_mode71 *m_114;
    int _118[0xe];
    s_NOD *m_150;
    void *m_154;
    s_NOD *m_158;
    void *m_15c;
    s_NOD *m_160;
    void *m_164;
    int _168[2];
    int m_170;
    int m_174;
};
struct s_GAM_owner71 {
    int _00;
    int m_4;
    int _08[0x41];
    int m_10c;
    int _110[0x9a];
    c_ISKE *m_378;
};

class c_GAM_c5f10 {
public:
    void Func_101c5f10(int a, int b, void *c, int d);
};
class c_weap {
public:
    void StartReload(int first);                    // 0x101c9c50
};
struct s_GAM_weap71 {
    s_GAM_wpInfo71 *m_0;
    s_GAM_owner71 *m_4;
    int m_8;
    s_NOD *m_c;                     // third person model
    s_NOD *m_10;
    s_NOD *m_14;
    s_NOD *m_18;
    void *m_1c;
    int m_20;                       // script
    float m_24;
    int _28[5];
    short m_3c, m_3e;
    int _40[9];
    unsigned int m_64;
    unsigned int m_68;
    s_NOD *m_6c[3];
    s_NOD *m_78[3];
    int m_84;
    int _88[0xe];
    unsigned int m_c0;
    int _c4[4];
    s_NOD *m_d4;
    s_NOD *m_d8;
    int _dc[2];
    int m_e4;
    int m_e8;
    int _ec[5];
};

__forceinline void GAM_AddFlash71(s_NOD *t, s_NOD **out, unsigned int *n)
{
    if (COM_TXT_strings_same_len(t->m_name, "flash", 5)) {
        if (*n < 3) {
            out[*n] = t;
            (*n)++;
        } else {
            LG(2, "GAM_WEAP_BES_AddFlash: max flash count reached");
        }
    }
    for (unsigned int i = 0; i < t->m_count; i++)
        GAM_WEAP_BES_AddFlash(t->m_child[i], out, n);
}
// Loads the model of a missile type on the first use.
__forceinline void GAM_CheckModel71(c_WEAP_missile *mi)
{
    char buf[256];
    if (mi->m_name[0] && !mi->m_58) {
        sprintf(buf, "G\\Weapons\\Missiles\\%s.bes", mi);
        if (BF_FileExist(buf)) {
            mi->m_58 = BES_Load(buf, 1, 0);
            XBES_Add_Scene(mi->m_58);
        } else {
            LG(1, "c_tmissile::CheckModelLoad() : File not found : %s", buf);
            mi->m_name[0] = 0;
        }
    }
}

// STUB: GAME 0x101c5f10 frame 4 bytes smaller, registers in the flash list blocks
void c_GAM_c5f10::Func_101c5f10(int a, int b, void *c, int d)
{
    s_GAM_weap71 *w = (s_GAM_weap71 *)this;
    s_GAM_owner71 *ow = (s_GAM_owner71 *)a;
    s_GAM_wpInfo71 *def = (s_GAM_wpInfo71 *)c;
    memset(w, 0, sizeof(*w));
    w->m_0 = def;
    w->m_4 = ow;
    w->m_8 = b;
    if (b) {
        ((c_GAM_psOwner *)def)->PreloadSounds(1);
    } else {
        int fpv = ow->m_4 == 1;
        ((c_GAM_wpnDef12 *)def)->LoadModels(fpv);
        int k = GAM_100cd610(def->m_0, 0);
        if (k)
            g_106bf1a8[k].Load(k);
        ((c_GAM_psOwner *)def)->PreloadSounds(fpv);
    }

    if (ow) {
        if (ow->m_4 == 1 && def->m_150) {
            w->m_c = BES_NOD_Duplicate(def->m_150, 0, 0, 0);
            BES_NOD_SetI3DobjFlags(w->m_c, 0x400);
            s_NOD *n = w->m_c;
            w->m_64 = 0;
            w->m_84 = 0;
            GAM_AddFlash71(n, w->m_6c, &w->m_64);
            w->m_d4 = BES_GetNod(w->m_c, "col1");
            w->m_d8 = BES_GetNod(w->m_c, "col2");
            if (!w->m_d8)
                w->m_d4 = 0;
            if (def->m_160) {
                w->m_14 = BES_NOD_Duplicate(def->m_160, 0, 0, 0);
                BES_NOD_SetI3DobjFlags(w->m_14, 0x400);
            } else
                w->m_14 = 0;
            if (w->m_0->m_170) {
                int msg[16];
                memset(msg, 0, sizeof(msg));
                msg[0] = 2;
                msg[2] = (int)w->m_0;
                msg[1] = (int)w->m_c;
                COM_EXCP_SetProc(0, 0x63d6fa);
                COM_EXCP_SetProc(7, 0x63d6fa);
                void *r = SCR_ExecScript(w->m_0->m_170, msg);
                COM_EXCP_SetProc(0, 0x63d6fb);
                COM_EXCP_SetProc(7, 0x63d6fb);
                if (!r)
                    COM_message("c_weap::SCR_Init: %s", SCR_GetExecError(w->m_0->m_170));
            }
        } else {
            w->m_c = 0;
            w->m_14 = 0;
        }
        if (def->m_158) {
            w->m_10 = BES_NOD_Duplicate(def->m_158, 0, 0, 0);
            BES_NOD_SetI3DobjFlags(w->m_10, 0x400);
            s_NOD *n = w->m_10;
            w->m_68 = 0;
            w->m_84 = 0;
            GAM_AddFlash71(n, w->m_78, &w->m_68);
        } else
            w->m_10 = 0;

        if (w->m_0->m_74 == 0) {
            w->m_24 = 1.0f;
            short *s = (short *)d;
            if (s) {
                w->m_3c = s[0];
                w->m_3e = s[1];
            } else
                ((c_weap *)w)->StartReload(0);
            for (unsigned int i = 0; i < def->m_110; i++)
                for (unsigned int j = 0; j < def->m_114[i].m_b4; j++)
                    if (def->m_114[i].m_b8[j].m_4)
                        GAM_CheckModel71(g_1082cec4[def->m_114[i].m_b8[j].m_4]);
        }

        if (w->m_18) {
            ISKE_RemAttObjExt(w->m_4->m_378, w->m_18, w->m_1c);
            BES_ReleaseNOD(w->m_18);
            w->m_18 = 0;
            EQP_Release(w->m_1c);
            w->m_1c = 0;
        }
        if (w->m_0->m_24[0] && (!g_10777d28 || !(w->m_0->m_7c & 0x20)))
            GAM_AddAttObj(w->m_4->m_378, w->m_0->m_24, w->m_0->m_4c, 1, &w->m_18, &w->m_1c, 1);
        if (def->m_74 == 4)
            ((s_GAM_eqpAtt *)&g_106b4508)->OnPlayer((s_GAM_eqpOwner *)a);
    } else {
        w->m_24 = 1.0f;
        w->m_c = 0;
        w->m_14 = 0;
        w->m_10 = 0;
    }

    if (def->m_174 && w->m_4) {
        w->m_20 = SCR_LoadScript2(def->m_174);
        if (w->m_20) {
            int msg[8];
            memset(msg, 0, sizeof(msg));
            msg[1] = (int)w->m_10;
            msg[0] = 0;
            msg[2] = (int)w->m_0;
            msg[6] = w->m_4->m_10c;
            if (w->m_0->m_74 != 0xc)
                msg[7] = w->m_e4 * (int)0x80000000 + w->m_e8;
            else
                msg[7] = w->m_c0 < 2 ? 0 : 0x80000000;
            COM_EXCP_SetProc(0, 0x63d6ee);
            COM_EXCP_SetProc(7, 0x63d6ee);
            void *r = SCR_ExecScript(w->m_20, msg);
            COM_EXCP_SetProc(0, 0x63d6ef);
            COM_EXCP_SetProc(7, 0x63d6ef);
            if (!r)
                COM_message("c_weap::Scr3pv_Init: %s", SCR_GetExecError(w->m_20));
        }
    } else
        w->m_20 = 0;
}

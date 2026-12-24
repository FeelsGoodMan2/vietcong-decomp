// Swarm 69, part 2: editor render mode table.
#include <windows.h>
#include <string.h>

struct s_ED_viewMode { int m_0; int m_4; char m_8[0x20]; };
extern s_ED_viewMode g_1054cfc0[22];
struct s_GAM_drvCfg { int m_0; int m_4; int m_8; int m_c, m_10, m_14, m_18, m_1c, m_20, m_24, m_28; int _2c[3]; };
#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); \
    virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
class c_GAM_drvE {
public:
    V10(A)
    virtual void B0();
    virtual void SetCfg(s_GAM_drvCfg *c);           // +0x2c
    virtual void GetCfg(s_GAM_drvCfg *c);           // +0x30
    virtual void B3(); virtual void B4(); virtual void B5(); virtual void B6(); virtual void B7(); virtual void B8(); virtual void B9();
    V10(C) V10(D) V10(E) V10(F) V10(G) V10(H) V10(I)
    virtual void K0(); virtual void K1(); virtual void K2(); virtual void K3();
    virtual void V178(int a);                       // +0x178
};
extern c_GAM_drvE *g_1077748c;

// FUNCTION: GAME 0x10088a80
void ED_InitB()
{
    g_1054cfc0[0].m_0 = 0x9da8;
    g_1054cfc0[1].m_0 = 0x9da9;
    g_1054cfc0[2].m_0 = 0x9daa;
    g_1054cfc0[4].m_0 = 0x9dab;
    g_1054cfc0[5].m_0 = 0x9dac;
    g_1054cfc0[6].m_0 = 0x9dad;
    g_1054cfc0[14].m_0 = 0x9dbb;
    g_1054cfc0[7].m_0 = 0x9daf;
    g_1054cfc0[8].m_0 = 0x9db0;
    g_1054cfc0[9].m_0 = 0x9db1;
    g_1054cfc0[10].m_0 = 0x9db2;
    g_1054cfc0[21].m_0 = 0x9df5;
    g_1054cfc0[11].m_0 = 0x9dae;
    g_1054cfc0[12].m_0 = 0x9db3;
    g_1054cfc0[13].m_0 = 0x9db7;
    g_1054cfc0[15].m_0 = 0x9dbf;
    g_1054cfc0[16].m_0 = 0x9dc0;
    g_1054cfc0[17].m_0 = 0x9dda;
    g_1054cfc0[18].m_0 = 0x9ddb;
    g_1054cfc0[19].m_0 = 0x9ddc;
    g_1054cfc0[20].m_0 = 0x9de8;
    g_1054cfc0[3].m_0 = 0x9e1f;
    strcpy(g_1054cfc0[0].m_8, "ED_MVQ_FILTER");
    strcpy(g_1054cfc0[1].m_8, "ED_MVQ_MIPMAP");
    strcpy(g_1054cfc0[2].m_8, "ED_MVQ_LMS");
    strcpy(g_1054cfc0[4].m_8, "ED_MVQ_FOG");
    strcpy(g_1054cfc0[5].m_8, "ED_MVQ_TEX1");
    strcpy(g_1054cfc0[6].m_8, "ED_MVQ_TEX2");
    strcpy(g_1054cfc0[14].m_8, "ED_MVQ_TEX3");
    strcpy(g_1054cfc0[7].m_8, "ED_MVQ_TEXREFL");
    strcpy(g_1054cfc0[8].m_8, "ED_MVQ_TEXREFR");
    strcpy(g_1054cfc0[9].m_8, "ED_MVQ_SCENE");
    strcpy(g_1054cfc0[10].m_8, "ED_MVQ_COLSCENE");
    strcpy(g_1054cfc0[21].m_8, "ED_MVQ_WATSCENE");
    strcpy(g_1054cfc0[11].m_8, "ED_MVQ_GROW");
    strcpy(g_1054cfc0[12].m_8, "ED_MVQ_CHARACTERS");
    strcpy(g_1054cfc0[13].m_8, "ED_MVQ_RAIN");
    strcpy(g_1054cfc0[15].m_8, "ED_MVQ_FPVWEAPON");
    strcpy(g_1054cfc0[16].m_8, "ED_MVQ_WALLMARKS");
    strcpy(g_1054cfc0[17].m_8, "ED_MVQ_DCOL");
    strcpy(g_1054cfc0[18].m_8, "ED_MVQ_DCOLMIS");
    strcpy(g_1054cfc0[19].m_8, "ED_MVQ_AIGRID");
    strcpy(g_1054cfc0[20].m_8, "ED_MVQ_BURNDOTS");
    strcpy(g_1054cfc0[3].m_8, "ED_MVQ_MLMS");
    for (unsigned int i = 0; i < 22; i++)
        g_1054cfc0[i].m_4 = 1;
    g_1054cfc0[10].m_4 = 0;
    g_1054cfc0[21].m_4 = 0;
    g_1054cfc0[17].m_4 = 0;
    g_1054cfc0[18].m_4 = 0;
    g_1054cfc0[19].m_4 = 0;
    g_1054cfc0[20].m_4 = 0;
    s_GAM_drvCfg c;
    g_1077748c->GetCfg(&c);
    c.m_4 = g_1054cfc0[0].m_4;
    c.m_10 = !g_1054cfc0[4].m_4;
    c.m_c = !g_1054cfc0[1].m_4;
    c.m_14 = !g_1054cfc0[5].m_4;
    c.m_18 = !g_1054cfc0[6].m_4;
    c.m_1c = !g_1054cfc0[14].m_4;
    c.m_20 = !g_1054cfc0[7].m_4;
    c.m_24 = !g_1054cfc0[8].m_4;
    c.m_28 = !g_1054cfc0[3].m_4;
    g_1077748c->SetCfg(&c);
    g_1077748c->V178(g_1054cfc0[2].m_4);
}

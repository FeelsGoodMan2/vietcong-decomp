// Replay state, file sender, preloaded object lists, connection statistics.
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <string.h>

struct s_NOD;
class c_PHS_do;
class c_Vector3;
struct s_PHS_do_static { int m_0; float m_pos[3]; int _10[3]; };
__declspec(dllimport) void PHS_SetObjectStatic(c_PHS_do *o, s_PHS_do_static *a, s_PHS_do_static *b, float t);
__declspec(dllimport) s_NOD *BES_Load(char *name, unsigned long a, void *b);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long a, int b);
__declspec(dllimport) unsigned __int64 BF_FileSeek(void *f, unsigned __int64 pos);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *buf, unsigned long n);
__declspec(dllimport) unsigned __int64 BF_FileSize(char *name);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) void CNS_AddTxt(char *s);

int GAM_NetSend(int id, void *buf, int len, int b, int c); // 0x1014b800
int GAM_CliSend(int id, void *m, int len, int a, int b); // 0x1014b640
extern HANDLE g_1077774c;

struct s_GAM_body {
    int _00[2];
    float m_8;
    float m_c;
    s_PHS_do_static m_10;
    s_PHS_do_static m_2c;
};
struct s_GAM_phs {
    int _00[3];
    s_GAM_body *m_c;
};
struct s_GAM_bodyRec {
    int m_0;
    int m_4;
    s_PHS_do_static m_8;
    s_PHS_do_static m_24;
    float m_40;
    float m_44;
};
struct s_GAM_pos3 { float x, y, z; };
struct s_GAM_dropObj {
    int _00;
    int m_4;
    int m_8;
    int _0c[3];
    s_GAM_phs *m_18;
    int _1c[7];
    int m_38;
    int _3c[0x50];
    s_GAM_pos3 m_17c;
};
extern unsigned int g_106aff10;
extern s_GAM_dropObj **g_106ad2a8;
void GAM_DropReset();                               // 0x100cc910
s_GAM_dropObj *GAM_DropCreate(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j,
                              int k, int l, int m, int n); // 0x100cc2c0

struct s_GAM_blob {
    char *m_data;
    int m_len;
    int m_8;
    void Free()
    {
        if (m_data) {
            HeapFree(g_1077774c, 0, m_data);
            m_data = 0;
        }
        m_len = 0;
        m_8 = 0;
    }
};
extern char g_1077809c[];
extern int g_10797de4;
extern int g_10777f84;
extern int g_10777f88;
extern int g_10777f8c;

class c_GAM_replay {
public:
    void SaveDrops(FILE *f);                        // 0x1016afc0
    void LoadDrops();                               // 0x1016b070
    int Read(void *dst, int *len, int *id, int *type); // 0x1016b1c0
    void Reset();                                   // 0x1016aee0
    int m_0;
    float m_4;
    int _08[4];
    int m_18;
    s_GAM_blob *m_1c;
    s_GAM_blob *m_20;
    int _24[2];
    unsigned int m_2c;
    s_GAM_bodyRec *m_30;
    char m_34[0x20];
    int m_54;
    int m_58;
    int m_5c;
    int m_60;
};

// FUNCTION: GAME 0x1016afc0
void c_GAM_replay::SaveDrops(FILE *f)
{
    s_GAM_bodyRec r;
    fwrite(&g_106aff10, 1, 4, f);
    for (unsigned int i = 0; i < g_106aff10; i++) {
        s_GAM_dropObj *o = g_106ad2a8[i];
        r.m_0 = o->m_4;
        r.m_4 = o->m_8;
        r.m_8 = o->m_18->m_c->m_10;
        r.m_24 = o->m_18->m_c->m_2c;
        r.m_40 = o->m_18->m_c->m_8;
        r.m_44 = o->m_18->m_c->m_c;
        fwrite(&r, 1, sizeof(r), f);
    }
}

// FUNCTION: GAME 0x1016b070
void c_GAM_replay::LoadDrops()
{
    GAM_DropReset();
    for (unsigned int i = 0; i < m_2c; i++) {
        s_GAM_dropObj *o = GAM_DropCreate(m_30[i].m_4, m_30[i].m_0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        o->m_18->m_c->m_10 = m_30[i].m_8;
        o->m_18->m_c->m_2c = m_30[i].m_24;
        o->m_18->m_c->m_8 = m_30[i].m_40;
        o->m_18->m_c->m_c = m_30[i].m_44;
        float t = o->m_18->m_c->m_8 / o->m_18->m_c->m_c;
        if (t >= 1.0f)
            PHS_SetObjectStatic((c_PHS_do *)o->m_18, &o->m_18->m_c->m_2c, 0, 1.0f);
        else
            PHS_SetObjectStatic((c_PHS_do *)o->m_18, &o->m_18->m_c->m_10, &o->m_18->m_c->m_2c, t);
        o->m_17c = *(s_GAM_pos3 *)o->m_18->m_c->m_2c.m_pos;
        o->m_17c.z += 0.25f;
        o->m_38 = 1;
    }
}

// FUNCTION: GAME 0x1016b1c0
int c_GAM_replay::Read(void *dst, int *len, int *id, int *type)
{
    void *v = dst;
    if (m_0 != 2)
        return 0;
    s_GAM_blob *b = m_1c;
    if (!b)
        b = m_20;
    if (m_18 == b->m_len)
        return 0;
    if (*(float *)(b->m_data + m_18) > m_4)
        return 0;
    m_18 += 4;
    *id = *(int *)(b->m_data + m_18);
    m_18 += 4;
    *type = *(int *)(b->m_data + m_18);
    m_18 += 4;
    int n = *(int *)(b->m_data + m_18);
    m_18 += 4;
    *len = n;
    memcpy(v, m_18 + b->m_data, n);
    m_18 += n;
    if (m_18 == b->m_len && m_1c) {
        m_1c->Free();
        if (m_1c) {
            HeapFree(g_1077774c, 0, m_1c);
            m_1c = 0;
        }
        m_18 = 0;
        m_4 = 0;
        Reset();
        LoadDrops();
        strcpy(g_1077809c, m_34);
        g_10797de4 = m_60;
        g_10777f84 = m_54;
        g_10777f88 = m_58;
        g_10777f8c = m_5c;
    }
    return 1;
}

#pragma pack(push, 1)
struct s_GAM_fileMsg {
    unsigned char m_type;
    unsigned char m_sub;
    unsigned char m_id;
    unsigned int m_a;
    char m_data[60000];
};
#pragma pack(pop)
extern s_GAM_fileMsg g_107c104c;
struct s_GAM_msg3 {
    unsigned char m_type;
    unsigned char m_sub;
    unsigned char m_id;
};
extern s_GAM_msg3 g_1079ca84;

class c_GAM_fileSend {
public:
    void SendList();                                // 0x1016c5e0
    int SendPart(unsigned int max);                 // 0x1016cb10
    int m_0;
    int _04;
    unsigned char m_8;
    int m_c;
    int m_10;
    int _14;
    int m_18;
    unsigned int m_1c;
    int m_20[4];
    char **m_30;
    char **m_34;
    unsigned int *m_38;
    unsigned int *m_3c;
    unsigned int m_40;
    unsigned int m_44;
    void *m_48;
    unsigned int m_4c;
    float m_50;
    int _54;
    void (*m_58)(int id, int ok);
};

// FUNCTION: GAME 0x1016c5e0
void c_GAM_fileSend::SendList()
{
    unsigned int n = 11;
    g_107c104c.m_type = 0x80;
    g_107c104c.m_sub = 1;
    g_107c104c.m_id = m_8;
    g_107c104c.m_a = m_18;
    *(unsigned int *)g_107c104c.m_data = m_1c;
    if (m_1c) {
        n = m_1c * 4;
        memcpy(&((char *)&g_107c104c)[11], m_20, n);
        n += 11;
    }
    *(unsigned int *)&((char *)&g_107c104c)[n] = m_40;
    n += 4;
    for (unsigned int i = 0; i < m_40; i++) {
        *(unsigned int *)&((char *)&g_107c104c)[n] = (unsigned int)BF_FileSize(m_30[i]);
        n += 4;
        unsigned int k = strlen(m_30[i]);
        ((unsigned char *)&g_107c104c)[n] = (unsigned char)k;
        unsigned int len = k & 0xff;
        n++;
        memcpy(&((char *)&g_107c104c)[n], m_30[i], len);
        n += len;
        unsigned int k2 = strlen(m_34[i]);
        ((unsigned char *)&g_107c104c)[n] = (unsigned char)k2;
        unsigned int len2 = k2 & 0xff;
        n++;
        memcpy(&((char *)&g_107c104c)[n], m_34[i], len2);
        n += len2;
    }
    GAM_NetSend(m_c, &g_107c104c, n, 1, 0);
}

// FUNCTION: GAME 0x1016cb10
int c_GAM_fileSend::SendPart(unsigned int max)
{
    unsigned int n = m_38[m_44] - m_4c;
    if (n) {
        if (max < n)
            n = max;
        if (n > 60000)
            n = 59998;
        if (!m_48) {
            m_48 = BF_FileOpen(m_30[m_44], 0, 0);
            if (!m_48) {
                if (m_0) {
                    g_1079ca84.m_type = 0x80;
                    g_1079ca84.m_sub = 3;
                    g_1079ca84.m_id = m_8;
                    GAM_NetSend(m_c, &g_1079ca84, 3, 1, 0);
                }
                m_10 = 5;
                return 0;
            }
        }
        g_107c104c.m_a = n;
        g_107c104c.m_type = 0x80;
        g_107c104c.m_sub = 2;
        g_107c104c.m_id = m_8;
        BF_FileSeek(m_48, m_4c);
        BF_FileRead(m_48, g_107c104c.m_data, n);
        GAM_NetSend(m_c, &g_107c104c, n + 7, 1, 0);
        m_4c += n;
    }
    if (m_4c == m_38[m_44]) {
        if (m_48) {
            BF_FileClose(m_48);
            m_48 = 0;
        }
        m_44++;
        if (m_44 == m_40) {
            m_4c = 0;
            if (m_58) {
                m_58(m_c, 1);
                m_58 = 0;
            }
            m_10 = 5;
        } else
            m_4c = m_3c[m_44];
    }
    m_50 = 20.0f;
    return n > 0;
}

class c_POS;
__declspec(dllimport) s_NOD *BES_NOD_Duplicate(s_NOD *n, s_NOD *parent, c_POS *pos, unsigned long f);
__declspec(dllimport) void *EQP_LoadFile(char *name);
__declspec(dllimport) void EQP_AddRef(void *e);

class c_GAM_preload {
public:
    void *AddNod(char *name, int noInit);           // 0x1016ebb0
    void *AddSeq(char *name, int noInit);           // 0x1016ed10
    int m_0;
    char **m_4;
    s_NOD **m_8;
    int m_c;
    char **m_10;
    void **m_14;
};

// FUNCTION: GAME 0x1016ebb0
void *c_GAM_preload::AddNod(char *name, int noInit)
{
    char **p = (char **)HeapAlloc(g_1077774c, 0, (m_0 + 1) * 4);
    if (m_4) {
        memcpy(p, m_4, m_0 * 4);
        if (m_4) {
            HeapFree(g_1077774c, 0, m_4);
            m_4 = 0;
        }
    }
    m_4 = p;
    s_NOD **q = (s_NOD **)HeapAlloc(g_1077774c, 0, (m_0 + 1) * 4);
    if (m_8) {
        memcpy(q, m_8, m_0 * 4);
        if (m_8) {
            HeapFree(g_1077774c, 0, m_8);
            m_8 = 0;
        }
    }
    m_8 = q;
    m_4[m_0] = (char *)HeapAlloc(g_1077774c, 0, strlen(name) + 1);
    strcpy(m_4[m_0], name);
    m_8[m_0] = BES_Load(name, 0, 0);
    void *r;
    if (!noInit)
        r = BES_NOD_Duplicate(m_8[m_0], 0, 0, 0);
    else
        r = 0;
    m_0++;
    return r;
}

// FUNCTION: GAME 0x1016ed10
void *c_GAM_preload::AddSeq(char *name, int noInit)
{
    char **p = (char **)HeapAlloc(g_1077774c, 0, (m_c + 1) * 4);
    if (m_10) {
        memcpy(p, m_10, m_c * 4);
        if (m_10) {
            HeapFree(g_1077774c, 0, m_10);
            m_10 = 0;
        }
    }
    m_10 = p;
    void **q = (void **)HeapAlloc(g_1077774c, 0, (m_c + 1) * 4);
    if (m_14) {
        memcpy(q, m_14, m_c * 4);
        if (m_14) {
            HeapFree(g_1077774c, 0, m_14);
            m_14 = 0;
        }
    }
    m_14 = q;
    m_10[m_c] = (char *)HeapAlloc(g_1077774c, 0, strlen(name) + 1);
    strcpy(m_10[m_c], name);
    m_14[m_c] = EQP_LoadFile(name);
    if (!noInit)
        EQP_AddRef(m_14[m_c]);
    m_c++;
    return m_14[m_c - 1];
}

class c_GAM_conn {
public:
    int GetInfo(int *out);                          // 0x1016e120
};
struct s_GAM_client10 {
    int m_id;
    int _04[0xbe2];
    c_GAM_conn *m_2f8c;
    int _2f90[2];
    float m_2f98;
    int _2f9c[8];
    int m_2fbc;
    int _2fc0;
    int m_2fc4;
};
extern s_GAM_client10 *g_107c0fa0;
extern int g_1020da80;
// GLOBAL: GAME 0x107c0fb4
unsigned long g_107c0fb4;
struct s_GAM_msg2b { unsigned char m_type; unsigned char m_sub; };
extern s_GAM_msg2b g_107ad07e;

// FUNCTION: GAME 0x1016b360
void GAM_PrintConn()
{
    unsigned int info[7];
    char buf[256];
    if (!g_107c0fa0)
        return;
    CNS_AddTxt("Client");
    g_107c0fa0->m_2f8c->GetInfo((int *)info);
    float q = g_107c0fa0->m_2f98;
    int drop = g_107c0fa0->m_2fc4;
    int flow = g_107c0fa0->m_2fbc;
    unsigned int lost = info[0] - info[1];
    unsigned int sent = info[1];
    sprintf(buf, " connection quality: %d%%", (int)((1.0f - q) * 100.0f));
    CNS_AddTxt(buf);
    sprintf(buf, " sent: %d bytes", sent);
    CNS_AddTxt(buf);
    sprintf(buf, " dropped: %d bytes (%1.2f%%)", lost, lost * 100.0f / sent);
    CNS_AddTxt(buf);
    sprintf(buf, " current flow/drop: %d/%d bytes/sec", flow, drop);
    CNS_AddTxt(buf);
    if (!g_1020da80) {
        g_107c0fb4 = timeGetTime();
        g_107ad07e.m_type = 0x65;
        g_107ad07e.m_sub = 0;
        GAM_CliSend(g_107c0fa0->m_id, &g_107ad07e, 2, 1, 0);
    }
}

// GLOBAL: GAME 0x1080bee8
s_GAM_pos3 g_1080bee8[9];

// FUNCTION: GAME 0x1016e8d0
void GAM_InitDirs()
{
#define V3(i, a, b, c) g_1080bee8[i].x = a, g_1080bee8[i].y = b, g_1080bee8[i].z = c
    V3(0, 0.0f, 0.0f, 0.0f);
    V3(1, -1.0f, 0.0f, 0.0f);
    V3(2, 1.0f, 0.0f, 0.0f);
    V3(3, 0.0f, 1.0f, 0.0f);
    V3(4, 0.0f, -1.0f, 0.0f);
    V3(5, 1.0f, 1.0f, 0.0f);
    V3(6, -1.0f, -1.0f, 0.0f);
    V3(7, 1.0f, -1.0f, 0.0f);
    V3(8, -1.0f, 1.0f, 0.0f);
}

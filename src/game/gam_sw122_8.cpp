// swarm worker 122: client traffic status and client info
#include <windows.h>
#include <stdio.h>
#include <string.h>

__declspec(dllimport) void COM_message(char *, ...);
__declspec(dllimport) void COM_TXT_RemoveWrongCharsFromFilename(char *s);
__declspec(dllimport) void COM_CreateDirForFile(char *s);
__declspec(dllimport) void CNS_AddTxt(char *s);

class c_GAM_netConn {
public:
    int GetInfo(int *out);                          // 0x1016e120
};
struct s_GAM_cliRec122 {
    int m_id;
    int _04;
    c_GAM_netConn *m_8;
    int _0c[2];
    float m_14;
    int _18[8];
    int m_38;
    int _3c;
    int m_40;
    int _44[3];
};
extern int g_107bddf8;
extern s_GAM_cliRec122 g_107bde00[32];

struct c_GAM_netPl122b {
    int m_id;
    int _04[3];
    int m_10;
    int _14[5];
    char m_name[4];
};
extern c_GAM_netPl122b *g_107ae9c8[64];

inline c_GAM_netPl122b *GAM_FindPl122b(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}

#pragma pack(push, 1)
struct s_GAM_trafMsg122 {
    unsigned char m_type;
    unsigned char m_1;
    float m_2;
    int m_6;
    int m_a;
    int m_e;
    int m_12;
};
#pragma pack(pop)

extern unsigned char g_107c104c[];
extern float g_10777940[10];
int GAM_1014b800(int to, void *buf, int len, int b, int c); // 0x1014b800
int GNET_CLN_TraficStatus(int from, unsigned char *m); // 0x1016b6c0

static __forceinline float GAM_GetFloat122(float v)
{
    return v;
}

// FUNCTION: GAME 0x1016b4b0
void GAM_1016b4b0(int a, int b)
{
    switch (b & 0xff) {
    case 1: {
        g_107c104c[0] = 0x66;
        g_107c104c[1] = 1;
        int pos = 2;
        for (unsigned int i = 0; i < (unsigned int)g_107bddf8; i++) {
            c_GAM_netPl122b *pl = GAM_FindPl122b(g_107bde00[i].m_id);
            if (pl && pl->m_10 != 2) {
                *(int *)(g_107c104c + pos) = pl->m_id;
                pos += 4;
                *(float *)(g_107c104c + pos) = GAM_GetFloat122(g_107bde00[i].m_14);
                pos += 4;
                *(int *)(g_107c104c + pos) = g_107bde00[i].m_38;
                pos += 4;
                *(int *)(g_107c104c + pos) = g_107bde00[i].m_40;
                pos += 4;
                int out[7];
                g_107bde00[i].m_8->GetInfo(out);
                *(int *)(g_107c104c + pos) = out[1];
                pos += 4;
                *(int *)(g_107c104c + pos) = out[0] - out[1];
                pos += 4;
            }
        }
        *(int *)(g_107c104c + pos) = 0;
        pos += 4;
        for (unsigned int k = 0; k < 10; k++) {
            if (g_10777940[k] > 255.0f)
                g_107c104c[pos] = 0xff;
            else
                g_107c104c[pos] = (unsigned char)g_10777940[k];
            pos++;
        }
        if (a)
            GAM_1014b800(a, g_107c104c, pos, 1, 0);
        else
            GNET_CLN_TraficStatus(0, g_107c104c);
        break;
    }
    case 0: {
        unsigned int i;
        for (i = 0; i < (unsigned int)g_107bddf8; i++)
            if (g_107bde00[i].m_id == a)
                break;
        if (i >= (unsigned int)g_107bddf8)
            return;
        s_GAM_trafMsg122 msg;
        msg.m_2 = GAM_GetFloat122(g_107bde00[i].m_14);
        msg.m_type = 0x66;
        msg.m_1 = 0;
        int out[7];
        if (g_107bde00[i].m_8)
            g_107bde00[i].m_8->GetInfo(out);
        else
            memset(out, 0, sizeof(out));
        msg.m_6 = out[1];
        msg.m_a = out[0] - out[1];
        msg.m_e = g_107bde00[i].m_38;
        msg.m_12 = g_107bde00[i].m_40;
        GAM_1014b800(a, &msg, 0x16, 1, 0);
        break;
    }
    }
}

extern unsigned char g_107c1054[];
void GAM_10149440(unsigned char *out, unsigned int *len); // 0x10149440
int GAM_100d3be0(int a, int b, unsigned char *c, char *name); // 0x100d3be0
int GAM_1014b640(int to, void *buf, int len, int b, int c); // 0x1014b640

// STUB: GAME 0x1016ba20 register allocation
int GAM_1016ba20(int a, unsigned char *m)
{
    switch (m[3]) {
    case 0: {
        unsigned int len;
        g_107c104c[0] = 0x68;
        *(unsigned short *)(g_107c104c + 1) = *(unsigned short *)(m + 1);
        GAM_10149440(g_107c1054, &len);
        if (len > 0x800)
            len = 0x800;
        int n = len + 8;
        *(int *)(g_107c104c + 4) = n;
        if (GAM_100d3be0(0, 0, g_107c104c + n + 1, 0)) {
            g_107c104c[n] = 0xd;
            *(int *)(g_107c104c + 4) += 0x65;
            n += 0x65;
        }
        GAM_1014b640(a, g_107c104c, n, 1, 0);
        return 4;
    }
    case 1: {
        int len = *(int *)(m + 4);
        int id = *(unsigned short *)(m + 1);
        c_GAM_netPl122b *pl = GAM_FindPl122b(id);
        char *name = pl ? pl->m_name : "unknown";
        SYSTEMTIME t;
        GetLocalTime(&t);
        char path[0x100];
        char txt[0x100];
        sprintf(path, "dev\\mplogs\\%s-%d-%02d-%02d_%02d-%02d-%02d.txt", name, t.wYear, t.wMonth, t.wDay,
                t.wHour, t.wMinute, t.wSecond);
        COM_TXT_RemoveWrongCharsFromFilename(path);
        COM_CreateDirForFile(path);
        FILE *f = fopen(path, "wb");
        if (f) {
            fwrite(m + 8, 1, len - 8, f);
            fclose(f);
            sprintf(txt, "Status of %s [%d] saved to %s", name, id, path);
            CNS_AddTxt(txt);
            return len;
        }
        sprintf(txt, "Failed to save status to: %s", path);
        CNS_AddTxt(txt);
        return len;
    }
    }
    COM_message("GNET_CLN_GetClInfo() error");
    return 0;
}

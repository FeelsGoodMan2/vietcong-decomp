// Loading start, effect list dialog, chat input line, weapon cheats, bit packing.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

__declspec(dllimport) void COM_LDR_Start(unsigned long a, unsigned long b);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long i);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) void CNS_AddTxt(char *s);
__declspec(dllimport) void COM_CreateDirForFile(char *s);

#define NOID ((int)0xabcdef00)
struct s_GAM_idPair { int m_a; int m_b; };
struct s_GAM_mapInfo {
    s_GAM_idPair m_first[20];
    s_GAM_idPair m_second[20];
    int _140[0x4a1];
};
extern s_GAM_mapInfo g_10826e14[];
extern int g_10779274;
extern float g_10777644;
void GAM_PreReset();                                // 0x101b8b90
void GAM_PreSet(int slot, int id);                  // 0x101b8bc0

class c_GAM_loader {
public:
    void Start(int a, int b, int c, int d, int e);  // 0x10135e30
    int m_0;
    int m_4;
    int m_8;
    int _0c[2];
    int m_14;
    int m_18;
    int _1c[0xd1];
    int m_360;
    int m_364;
    int m_368;
    int m_36c;
};

// FUNCTION: GAME 0x10135e30
void c_GAM_loader::Start(int a, int b, int c, int d, int e)
{
    g_10779274 = 1;
    g_10777644 = -0.3f;
    COM_LDR_Start(0, 0);
    GAM_PreReset();
    m_18 = a;
    m_0 = 0;
    m_14 = 0;
    m_8 = 0;
    m_4 = 2;
    m_360 = b;
    m_364 = c;
    m_368 = d;
    m_36c = e;
    if (c != NOID)
        GAM_PreSet(0x66, g_10826e14[b].m_first[c].m_a);
    if (e != NOID)
        GAM_PreSet(0x67, g_10826e14[d].m_second[e].m_a);
}

struct s_TEFF_item {
    char m_name[0x78];
};
struct s_TEFF {
    int _00[3];
    unsigned int m_num;
    s_TEFF_item *m_items;
    int _14[7];
};
__declspec(dllimport) extern s_TEFF teff[];
extern int g_10778320;
extern unsigned int g_10778324;

// FUNCTION: GAME 0x10138af0
void GAM_FillEffList(HWND dlg)
{
    char buf[200];
    HWND lb = GetDlgItem(dlg, 0x3f7);
    while (SendMessageA(lb, LB_DELETESTRING, 0, 0) > 0)
        ;
    int k = g_10778320;
    for (unsigned int i = 0; i < teff[k].m_num; i++) {
        sprintf(buf, "%d) %s", i, teff[k].m_items[i].m_name);
        SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)buf);
    }
    if (g_10778324 >= teff[k].m_num)
        g_10778324 = teff[k].m_num - 1;
    SendMessageA(lb, LB_SETCURSEL, g_10778324, 0);
}

class c_GAM_drv9 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual unsigned int GetH();    // +0x40
    virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28();
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32();
    virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36();
    virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48();
    virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52();
    virtual void V53(); virtual void V54(); virtual void V55(); virtual void V56();
    virtual void V57(); virtual void V58(); virtual void V59(); virtual void V60();
    virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65();
    virtual void PrintW(float x, float y, int font, float sx, float sy, int col, unsigned short *s); // +0x108
};
extern c_GAM_drv9 *g_1077748c;

class c_GAM_chatIn {
public:
    void Draw();                                    // 0x1013e650
    int m_0;
    int m_4;
    int _08;
    char m_c[0x80];
    float m_8c;
};

// FUNCTION: GAME 0x1013e650
void c_GAM_chatIn::Draw()
{
    unsigned short buf[192];
    if (m_0) {
        swprintf(buf, UNI_AnsiToUniBuf("%s %S", 0), WTXT_Get(m_4 + 0x43e), m_c);
        if (fmod(m_8c, 0.5) < 0.3f)
            wcscat(buf, UNI_AnsiToUniBuf("_", 0));
        g_1077748c->PrintW(10.0f, g_1077748c->GetH() * 0.5f - 30.0f, 0, 1.0f, 1.0f, -1, buf);
    }
}

struct s_GAM_wpnDef {
    int _00[0x25];
    char m_slots[20];               // +0x94
};
class c_GAM_plr9 {
public:
    void SetSlot(int slot, int id, int c);          // 0x1018d360
    void SelSlot(int slot);                         // 0x1018e4d0
    void Refresh(int a, int b);                     // 0x10187fe0
};
extern int g_10225410;
extern int g_1020bda0[2][32];
extern s_GAM_wpnDef *g_10830024[];
extern c_GAM_plr9 *g_1080d458;

// FUNCTION: GAME 0x10145750
void GAM_GiveWeapon(int id)
{
    char buf[256];
    int set = g_10225410 == 1;
    int i = 0;
    while (g_1020bda0[set][i] && g_1020bda0[set][i] != id)
        i++;
    int w = g_1020bda0[set][i];
    if (!w) {
        sprintf(buf, "Undefined %sap%s", "we", "on");
        CNS_AddTxt(buf);
        return;
    }
    unsigned int s;
    for (s = 0; s < 20; s++)
        if (g_10830024[w]->m_slots[s])
            break;
    if (s != 20) {
        g_1080d458->SetSlot(s, w, 0);
        g_1080d458->SelSlot(s);
        g_1080d458->Refresh(1, 1);
    }
}

// FUNCTION: GAME 0x1014b160
unsigned int GAM_PackBits(unsigned char *dst, unsigned int *pos, unsigned char *src, unsigned int num)
{
    unsigned char *p = dst + (*pos >> 3);
    unsigned int space = 8 - (*pos & 7);
    unsigned int left = num;
    while (left) {
        unsigned char b = *src;
        unsigned int k = left > 8 ? 8 : left;
        left -= k;
        while (k) {
            unsigned int m = k > space ? space : k;
            unsigned char mask = 0xff >> (8 - m);
            mask = mask << (8 - space);
            unsigned char v = b;
            v <<= 8 - space;
            *p = (v & mask) | (*p & ~mask);
            k -= m;
            space -= m;
            if (!space) {
                space = 8;
                p++;
            }
            b >>= m;
        }
        src++;
    }
    *pos += num;
    return (*pos & 7) ? (*pos >> 3) + 1 : *pos >> 3;
}

class c_GAM_client9 {
public:
    void Free();                                    // 0x101519d0
    int m_id;
    int _04[3];
    int m_state;
    int _14[13];
    unsigned short m_name[32];      // +0x48
};
extern c_GAM_client9 *g_107ae9c8[64];
extern int g_10777d28;
void GAM_AddMsgW(unsigned short *s, int a, int col, int b, int c, int d, float t, int e, int f); // 0x10118ee0

// FUNCTION: GAME 0x10151870
void GAM_RemoveClient(int id)
{
    unsigned short buf[256];
    for (unsigned int i = 0; i < 64; i++) {
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id) {
            if (g_10777d28 == 1 && g_107ae9c8[i]->m_state != 2) {
                swprintf(buf, UNI_AnsiToUniBuf("%s %s", 0), g_107ae9c8[i]->m_name, WTXT_Get(0x441));
                GAM_AddMsgW(buf, 0, -1, 0, 0, 0, 5.0f, 0, 0);
            }
            if (g_107ae9c8[i]) {
                g_107ae9c8[i]->Free();
                g_107ae9c8[i] = 0;
            }
            return;
        }
    }
}

int GAM_OpenResult(char *file);                     // 0x10169370

// FUNCTION: GAME 0x10169ca0
int GAM_NewResultFile(char *name, char *out)
{
    SYSTEMTIME t;
    char buf[256];
    GetLocalTime(&t);
    sprintf(buf, "mpresults\\%s-%d-%02d-%02d_%02d-%02d-%02d.txt", name, t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond);
    COM_CreateDirForFile(buf);
    int r = GAM_OpenResult(buf);
    if (out)
        strcpy(out, buf);
    return r;
}

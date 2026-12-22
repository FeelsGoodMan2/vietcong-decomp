// Rank news text, replay loader, network rate statistics.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

__declspec(dllimport) char *LOG_GetRegistryRoot();
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) unsigned short *UNI_AnsiToUniBuf(char *s, unsigned long *n);
__declspec(dllimport) int BF_FileExist(char *n);
HKEY GAM_RegCreate(const char *key);                // 0x100238e0
int GAM_RegSetDword(HKEY k, const char *name, DWORD v); // 0x10023820
LONG GAM_RegClose(HKEY h);                          // 0x10023940
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
void GAM_WcsCat(unsigned short *d, const unsigned short *s); // 0x101d75ae
unsigned int GAM_WcsLen(const unsigned short *s);   // 0x101d7632
extern HANDLE g_1077774c;

struct s_GAM_wpnTxt { int _00; int m_txt; };
extern s_GAM_wpnTxt *g_10830024[];
extern unsigned short g_1082baa8[];

struct s_GAM_pgsA { unsigned int m_exp; int m_txt; int _08[67]; };
struct s_GAM_pgsW { int m_id; unsigned int m_exp; };
struct s_GAM_pgsC { int m_txt; unsigned int m_exp; int _08[119]; };
struct s_GAM_pgsTeam {
    int _00[34];
    unsigned int m_nw[2];
    s_GAM_pgsW m_w[2][20];
    int _1d0[180];
    unsigned int m_nc;
    s_GAM_pgsC m_c[8];
};
class c_GAM_progress {
public:
    void GetNews(unsigned short **title, unsigned short **txt); // 0x101d3930
    int _0000;
    s_GAM_pgsTeam m_team[2];
    int _278c;
    unsigned int m_num;
    s_GAM_pgsA m_a[34];
    char _4c3c[0x4d1c - 0x4c3c];
    unsigned int m_exp;
    unsigned int m_expOld;
};

// FUNCTION: GAME 0x101d3930
void c_GAM_progress::GetNews(unsigned short **title, unsigned short **txt)
{
    unsigned int i, k;
    int any;
    char key[260];
    HKEY h;
    if (m_exp <= m_expOld)
        return;
    any = 0;
    g_1082baa8[0] = 0;
    for (i = 0; i < m_num; i++) {
        if (m_a[i].m_exp > m_expOld && m_a[i].m_exp <= m_exp) {
            if (any)
                GAM_WcsCat(g_1082baa8, UNI_AnsiToUniBuf("\n", 0));
            GAM_WcsCat(g_1082baa8, WTXT_Get(0x86));
            GAM_WcsCat(g_1082baa8, UNI_AnsiToUniBuf(" ", 0));
            GAM_WcsCat(g_1082baa8, WTXT_Get(m_a[i].m_txt));
            any = 1;
            if (GAM_WcsLen(g_1082baa8) > 1600)
                goto done;
        }
    }
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 2; k++) {
            for (unsigned int j = 0; j < m_team[i].m_nw[k]; j++) {
                if (m_team[i].m_w[k][j].m_exp > m_expOld && m_team[i].m_w[k][j].m_exp <= m_exp) {
                    if (any)
                        GAM_WcsCat(g_1082baa8, UNI_AnsiToUniBuf("\n", 0));
                    GAM_WcsCat(g_1082baa8, WTXT_Get(0x87));
                    GAM_WcsCat(g_1082baa8, UNI_AnsiToUniBuf(" ", 0));
                    GAM_WcsCat(g_1082baa8, WTXT_Get(g_10830024[m_team[i].m_w[k][j].m_id]->m_txt));
                    any = 1;
                    if (GAM_WcsLen(g_1082baa8) > 1600)
                        goto done;
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (unsigned int n = 0; n < m_team[i].m_nc; n++) {
            if (m_team[i].m_c[n].m_exp > m_expOld && m_team[i].m_c[n].m_exp <= m_exp) {
                if (any)
                    GAM_WcsCat(g_1082baa8, UNI_AnsiToUniBuf("\n", 0));
                GAM_WcsCat(g_1082baa8, WTXT_Get(0x88));
                GAM_WcsCat(g_1082baa8, UNI_AnsiToUniBuf(" ", 0));
                GAM_WcsCat(g_1082baa8, WTXT_Get(m_team[i].m_c[n].m_txt));
                any = 1;
                if (GAM_WcsLen(g_1082baa8) > 1600)
                    goto done;
            }
        }
    }
    if (any) {
    done:
        *txt = g_1082baa8;
        *title = WTXT_Get(0x89);
    }
    m_expOld = m_exp;
    sprintf(key, "%s", LOG_GetRegistryRoot());
    h = GAM_RegCreate(key);
    if (h) {
        GAM_RegSetDword(h, "Pgst", m_exp);
        GAM_RegSetDword(h, "Pgsti", m_expOld);
        GAM_RegClose(h);
    }
}

class c_GAM_repBuf {
public:
    char *m_data;
    unsigned int m_size;
    unsigned int m_cap;
    unsigned int m_grow;
    void Load(FILE *f)
    {
        fread(&m_size, 1, 4, f);
        m_cap = m_size;
        m_grow = 500000;
        m_data = (char *)HeapAlloc(g_1077774c, 0, m_size);
        fread(m_data, 1, m_size, f);
    }
};
struct s_GAM_repPl { int _00[84]; };
struct s_GAM_repB { int _00[18]; };
struct s_GAM_repC { int _00[5]; };
struct s_GAM_repHdr { int _00[12]; };
class c_GAM_loaderR {
public:
    void Reset();                                   // 0x10136120
};
extern c_GAM_loaderR g_10777d28;

class c_GAM_replay {
public:
    int Load(char *name);                           // 0x1016aad0
    void Clear();                                   // 0x1016a2c0
    int m_state;
    int _04;
    int m_time;
    int _0c[3];
    unsigned int m_pos;
    c_GAM_repBuf *m_1c;
    c_GAM_repBuf *m_20;
    unsigned int m_24;
    s_GAM_repPl *m_28;
    unsigned int m_2c;
    s_GAM_repB *m_30;
    s_GAM_repHdr m_34;
    int _64;
    unsigned int m_68;
    unsigned int m_6c;
    s_GAM_repC *m_70;
};

// FUNCTION: GAME 0x1016aad0
int c_GAM_replay::Load(char *name)
{
    char path[256];
    int ver;
    unsigned int pos;
    FILE *f;
    sprintf(path, "replay\\%s.rep", name);
    if (!BF_FileExist(path))
        return 0;
    f = fopen(path, "rb");
    if (!f)
        return 0;
    fread(&ver, 1, 4, f);
    if (ver != 3) {
        fclose(f);
        return 0;
    }
    Clear();
    m_1c = (c_GAM_repBuf *)HeapAlloc(g_1077774c, 0, sizeof(c_GAM_repBuf));
    memset(m_1c, 0, sizeof(c_GAM_repBuf));
    m_1c->Load(f);
    if (m_28) {
        HeapFree(g_1077774c, 0, m_28);
        m_28 = 0;
    }
    fread(&m_24, 1, 4, f);
    m_28 = (s_GAM_repPl *)HeapAlloc(g_1077774c, 0, m_24 * sizeof(s_GAM_repPl));
    fread(m_28, 1, m_24 * sizeof(s_GAM_repPl), f);
    if (m_30) {
        HeapFree(g_1077774c, 0, m_30);
        m_30 = 0;
    }
    fread(&m_2c, 1, 4, f);
    m_30 = (s_GAM_repB *)HeapAlloc(g_1077774c, 0, m_2c * sizeof(s_GAM_repB));
    fread(m_30, 1, m_2c * sizeof(s_GAM_repB), f);
    fread(&m_34, 1, sizeof(m_34), f);
    if (m_70) {
        HeapFree(g_1077774c, 0, m_70);
        m_70 = 0;
    }
    fread(&m_68, 1, 4, f);
    if (m_68) {
        unsigned int size = m_68 * sizeof(s_GAM_repC);
        m_70 = (s_GAM_repC *)HeapAlloc(g_1077774c, 0, size);
        fread(m_70, 1, size, f);
    }
    m_6c = m_68;
    m_68 = 0;
    m_20 = (c_GAM_repBuf *)HeapAlloc(g_1077774c, 0, sizeof(c_GAM_repBuf));
    memset(m_20, 0, sizeof(c_GAM_repBuf));
    m_20->Load(f);
    m_time = 0;
    pos = 0;
    while (pos != m_20->m_size) {
        m_time = *(int *)(m_20->m_data + pos);
        pos += 12;
        pos += *(int *)(m_20->m_data + pos) + 4;
    }
    m_pos = 0;
    m_state = 2;
    g_10777d28.Reset();
    return 1;
}

struct s_GAM_nsRec { unsigned int m_0, m_4, m_8; };
class c_GAM_netStat {
public:
    void AddSample(unsigned int now, unsigned int a, unsigned int b); // 0x1016e520
    int Estimate(unsigned int now, int down);       // 0x1016e430
    s_GAM_nsRec *PushA()
    {
        if (m_num == m_cap) {
            GAM_CopyMem(m_recs, m_recs + 1, (m_cap - 1) * sizeof(s_GAM_nsRec));
            return &m_recs[m_cap - 1];
        }
        return &m_recs[m_num++];
    }
    s_GAM_nsRec *PushB()
    {
        if (m_num2 >= m_cap) {
            GAM_CopyMem(m_recs2, m_recs2 + 1, m_cap);
            return &m_recs2[m_cap - 1];
        }
        return &m_recs2[m_num2++];
    }
    int _000[267];
    s_GAM_nsRec *m_recs;
    unsigned int m_cap;
    unsigned int m_num;
    int _438;
    unsigned int m_43c;
    int _440;
    unsigned int m_444;
    unsigned int m_448;
    s_GAM_nsRec *m_recs2;
    unsigned int m_num2;
    int _454[2];
    unsigned int m_45c;
    unsigned int m_460;
    int _464[6];
    int m_47c;
};

// FUNCTION: GAME 0x1016e520
void c_GAM_netStat::AddSample(unsigned int now, unsigned int a, unsigned int b)
{
    unsigned int i, n, k, cnt, lo, hi, sum;
    s_GAM_nsRec *r = PushA();
    r->m_8 = b;
    r->m_4 = a;
    r->m_0 = now;
    sum = 0;
    hi = 0xffffffff;
    m_45c = lo = 0;
    n = m_num;
    for (i = 0; i < n; i++) {
        if (hi < m_recs[i].m_4)
            hi = m_recs[i].m_4;
        if (lo > m_recs[i].m_4)
            lo = m_recs[i].m_4;
        m_45c += m_recs[i].m_4;
        sum += m_recs[i].m_8;
    }
    if (n > 4)
        m_45c = (m_45c - hi - lo) / (n - 2);
    else
        m_45c = m_45c / n;
    r = PushB();
    r->m_4 = m_45c;
    m_460 = 0;
    for (i = 0; i < m_num2; i++)
        m_460 += m_recs2[i].m_4;
    m_460 /= m_num2;
    if (m_num2 == m_cap) {
        if (!m_47c) {
            if (m_45c > m_460 * 115 / 100) {
                k = 1200 / m_444;
                if (k > m_cap - 1)
                    k = m_cap - 1;
                cnt = 0;
                for (i = m_cap - k; i < m_cap; i++)
                    if (m_recs[i].m_4 > m_recs[i - 1].m_4)
                        cnt++;
                if (cnt >= k - 1 && m_recs[k - 1].m_4 * 130 / 100 > m_recs[k - 1].m_4)
                    m_47c = 1;
            }
            if (a > m_448 / 2 && m_43c > m_448 / 2)
                m_47c = 1;
        }
        if (a > m_448 && m_43c > m_448)
            m_47c = 2;
        if (m_47c == 2 && a < m_448 && m_43c < m_448)
            m_47c = 1;
        if (m_47c == 1 && m_45c > m_460 * 115 / 100 && a < m_448 / 2 && m_43c < m_448 / 2) {
            k = 1200 / m_444;
            if (k > m_cap - 1)
                k = m_cap - 1;
            cnt = 0;
            for (i = m_cap - k; i < m_cap; i++)
                if (m_recs[i].m_4 <= m_recs[i - 1].m_4)
                    cnt++;
            if (cnt >= k - 1)
                m_47c = 0;
        }
    }
    m_43c = a;
    if (m_47c == 1)
        Estimate(now, 1);
    if (m_47c == 0)
        Estimate(now, 0);
}

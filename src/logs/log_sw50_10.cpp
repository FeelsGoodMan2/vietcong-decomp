// logs.dll: version test, lightmap page placement and script debug variable lookup.
#include <windows.h>

class c_LogHashFinder {
public:
    int _00[0x348 / 4];
    c_LogHashFinder(); // 0x10045a50
    ~c_LogHashFinder(); // 0x10045a80
    void Init(); // 0x10044bf0
    void M_10044cf0(char *dir, int sub, char **skip); // 0x10044cf0
    int Clear(); // 0x10044c10
};

class s_COM_CBFH_DiferencesTable {
public:
    int _00[4];
    s_COM_CBFH_DiferencesTable(); // 0x100466d0
    ~s_COM_CBFH_DiferencesTable(); // 0x100466e0
    int Build(c_LogHashFinder *db); // 0x10045aa0
    int Save(char *name); // 0x100461a0
    int LogToFile(char *name); // 0x10046580
    int Clear(); // 0x10046070
};

void COM_DoVersionsTest();

// FUNCTION: LOGS 0x1013d7b0
void COM_DoVersionsTest()
{
    s_COM_CBFH_DiferencesTable table;
    c_LogHashFinder db;
    char *skip[5] = { "*.scr", "*.fnt", "*.wav", "*.ogg", 0 };
    db.Init();
    db.M_10044cf0("compare", 1, skip);
    table.Build(&db);
    table.Save("compare\\table.dat");
    table.LogToFile("compare\\tablelog.txt");
    table.Clear();
    db.Clear();
}

struct s_LogV3 {
    float x, y, z;
};

class c_LogUvMesh {
public:
    char _00[0x24];
    s_LogV3 m_min;              // +0x24
    s_LogV3 m_max;              // +0x30
    float m_area;               // +0x3c
    int _40[2];
    c_LogUvMesh(c_LogUvMesh &src); // 0x1004a350
    ~c_LogUvMesh() { Release(); }
    void Release(); // 0x1004b390
};

class c_LogUvPage {
public:
    int _00[5];
    float m_14, m_18;           // +0x14
    int _1c;
    float m_20, m_24;           // +0x20
    int _28;
    float m_2c;                 // +0x2c

    void M_1004bf50(c_LogUvMesh *m, int a, int b, float margin, int c); // 0x1004bf50
    int Collides(c_LogUvMesh *m, float eps); // 0x1004cb60
    float M_1004bd70(c_LogUvMesh &src, int a, int b, float margin, int c, float maxW, float maxH, float best);
};

static __inline float LOG_Min(const float &a, const float &b) { return a < b ? a : b; }
static __inline float LOG_Max(const float &a, const float &b) { return a > b ? a : b; }

// STUB: LOGS 0x1004bd70 93.5 %, order of the doubled margin add and of the shared destructor tail
float c_LogUvPage::M_1004bd70(c_LogUvMesh &src, int a, int b, float margin, int c, float maxW, float maxH, float best)
{
    c_LogUvMesh m(src);
    M_1004bf50(&m, a, b, margin, c);
    s_LogV3 lo, hi;
    lo.x = LOG_Min(m_14, m.m_min.x);
    lo.y = LOG_Min(m_18, m.m_min.y);
    hi.x = LOG_Max(m_20, m.m_max.x);
    hi.y = LOG_Max(m_24, m.m_max.y);
    float w = hi.x - lo.x;
    if (w + (margin + margin) <= maxW) {
        float h = hi.y - lo.y;
        if (h + (margin + margin) <= maxH) {
            float r = (m.m_area + m_2c) / (w * h);
            if (r <= best)
                return r;
            if (!Collides(&m, margin))
                return r;
        }
    }
    return 0.0f;
}

struct s_SDBvar {
    char *m_name;               // +0x00
    int _04[11];
    s_SDBvar *m_next;           // +0x30
    s_SDBvar *m_prev;           // +0x34
    s_SDBvar(char *name, int scope, int ofs, long type, int a5, int file1, int file2, int line1, int line2,
             s_SDBvar *child, s_SDBvar *parent); // 0x1012b300
};

struct s_SdbScope {
    int _00[5];
    s_SDBvar *m_first;          // +0x14
    s_SDBvar *m_last;           // +0x18
};

class SDB_LIST {
public:
    int _00;
    s_SdbScope *m_4;            // +0x04
    s_SDBvar *M_1012cf30(char *name); // 0x1012cf30
    int M_1012d250(char *name);
};

// STUB: LOGS 0x1012d250 90.1 %, register allocation in the list insert
int SDB_LIST::M_1012d250(char *name)
{
    s_SDBvar *v = M_1012cf30(name);
    if (!v)
        v = new s_SDBvar(name, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    if (!m_4->m_last)
        m_4->m_first = v;
    else {
        v->m_next = m_4->m_last->m_next;
        v->m_prev = m_4->m_last;
        if (m_4->m_last->m_next)
            m_4->m_last->m_next->m_prev = v;
        m_4->m_last->m_next = v;
    }
    m_4->m_last = v;
    return 0;
}

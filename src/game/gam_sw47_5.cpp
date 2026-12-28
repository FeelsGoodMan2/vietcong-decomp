// Swarm 47: constructors and destructors of the c_GUIB_BasicObject classes (bitmap, sprite, font).
#include <windows.h>

void GAM_Free(void *p);                             // 0x10023140
void GAM_10003180(int a, int b, const char *s);     // 0x10003180
void *GAM_Alloc(unsigned int n, const char *what, int magic); // 0x10023130
int GAM_10023c90(void *a, int b);                   // 0x10023c90
int GAM_10023cb0(int a, int b, int c);              // 0x10023cb0
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
struct s_GAM_holder;
int GAM_ReleaseHolder(int a, s_GAM_holder *h);      // 0x10006a70
void GUI_BlitCopy(unsigned int *dst, int dw, int dh, int dx, int dy, unsigned int *src, int sw, int sh, int sx, int sy, int w, int h); // 0x10004b00

class c_GAM_guib {
public:
    c_GAM_guib()
    {
        m_04 = 0;
        m_0c = 0;
        m_08 = 1;
    }
    virtual ~c_GAM_guib()
    {
        if (m_0c)
            GAM_Free(m_0c);
        if (m_08)
            GAM_10003180(0x12341234, 0, "c_GUIB_BasicObject error: Reference count is not 0!");
    }
    void ReleaseRef()
    {
        if (--m_08 == 0)
            delete this;
    }
    void Release();                                 // 0x100054f0

    void *m_04;                     // +0x04
    int m_08;                       // +0x08
    void *m_0c;                     // +0x0c
};

class c_GAM_bitmap : public c_GAM_guib {
public:
    c_GAM_bitmap(char *name);
    c_GAM_bitmap(int w, int h);
    c_GAM_bitmap(c_GAM_bitmap *src);
    virtual ~c_GAM_bitmap();
    int Load(char *name);                           // 0x10006720
    void Create(int w, int h)
    {
        m_10 = (unsigned int *)GAM_Alloc(w * h * 4, "Bitmap data", 0x12341234);
        m_18 = w;
        m_1c = h;
    }

    unsigned int *m_10;             // +0x10
    unsigned int m_14;              // +0x14
    int m_18, m_1c;                 // +0x18
};

// FUNCTION: GAME 0x100055c0
c_GAM_bitmap::c_GAM_bitmap(char *name)
{
    m_14 = 0xff000000;
    m_10 = 0;
    m_18 = 0;
    m_1c = 0;
    Load(name);
}

// FUNCTION: GAME 0x10005500
c_GAM_bitmap::c_GAM_bitmap(int w, int h)
{
    m_14 = 0xff000000;
    m_10 = 0;
    m_18 = 0;
    m_1c = 0;
    if (w < 0)
        w = 0;
    if (h < 0)
        h = 0;
    Create(w, h);
}

// FUNCTION: GAME 0x10005630
c_GAM_bitmap::c_GAM_bitmap(c_GAM_bitmap *src)
{
    m_18 = 0;
    m_1c = 0;
    m_14 = 0xff000000;
    m_10 = 0;
    m_18 = src->m_18;
    m_1c = src->m_1c;
    int w = m_18, h = m_1c;
    m_10 = (unsigned int *)GAM_Alloc(w * h * 4, "Bitmap data", 0x12341234);
    m_18 = w;
    m_1c = h;
    GUI_BlitCopy(m_10, m_18, m_1c, 0, 0, src->m_10, src->m_18, src->m_1c, 0, 0, m_18, m_1c);
}

// FUNCTION: GAME 0x100056f0
c_GAM_bitmap::~c_GAM_bitmap()
{
    GAM_Free(m_10);
}

class c_GAM_sprite : public c_GAM_guib {
public:
    c_GAM_sprite();
    virtual ~c_GAM_sprite();

    unsigned char m_10;             // +0x10
    unsigned char _11[3];
    unsigned int m_14;              // +0x14
    int m_18, m_1c;                 // +0x18
    int m_20;                       // +0x20
    int m_24;                       // +0x24
    void *m_28;                     // +0x28
    int _2c[3];
    HGDIOBJ m_38;                   // +0x38
    HDC m_3c;                       // +0x3c
    HGDIOBJ m_40;                   // +0x40
};

// FUNCTION: GAME 0x10006aa0
c_GAM_sprite::c_GAM_sprite()
{
    m_14 = 0xff000000;
    *(int *)&m_10 = 0;
    m_18 = 0;
    m_1c = 0;
    m_20 = GAM_10023c90(GAM_ReleaseHolder, 0);
    GAM_ZeroMem(&m_24, 0x14);
}

// FUNCTION: GAME 0x10006c00
c_GAM_sprite::~c_GAM_sprite()
{
    GAM_10023cb0(m_20, 1, 0);
    if (m_10 & 2) {
        DeleteDC(m_3c);
        DeleteObject(m_40);
        DeleteObject(m_38);
    }
    if (m_28)
        GAM_Free(m_28);
}

class c_GAM_font : public c_GAM_guib {
public:
    virtual ~c_GAM_font();

    void *m_10;                     // +0x10
    int m_14, m_18;                 // +0x14
    int m_1c;                       // +0x1c
    int m_20, m_24, m_28;           // +0x20
};

// FUNCTION: GAME 0x10009540
c_GAM_font::~c_GAM_font()
{
    VirtualFree(m_10, m_18, MEM_DECOMMIT);
    VirtualFree(m_10, 0, MEM_RELEASE);
    GAM_10023cb0(m_1c, 1, 0);
}

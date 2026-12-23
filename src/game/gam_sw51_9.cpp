// Swarm 51: help menu entry creation and font loading from a pak file.
#include <windows.h>

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
void *GAM_Alloc(unsigned int n, const char *what, unsigned int tag); // 0x10023130
void GAM_10003180(unsigned int tag, int a, const char *msg); // 0x10003180
int GAM_10023b10(int a, int b, void *c, int d, int e); // 0x10023b10
int GAM_10023b80(int a, int b, void *c, int d);     // 0x10023b80
int GAM_10023bc0(int a, void *b, int c);            // 0x10023bc0
int GAM_10023cd0(int a);                            // 0x10023cd0

class c_GAM_flag01 {
public:
    c_GAM_flag01();                                 // 0x10003cf0
    c_GAM_flag01 &operator=(const unsigned short *s); // 0x10003e70
    ~c_GAM_flag01();                                // 0x10102610

    unsigned short *m_00;
    int m_04;
};

struct s_GAM_rcInit {
    int m_00, m_04, m_08, m_0c, m_10, m_14;
    int m_18, m_1c;
    int m_20, m_24;
};

class c_GAM_wnd {
public:
    virtual void v0();
    virtual void SetState(int a);                   // +0x04
    void SetId(int id);                             // 0x100019c0
    void SetTextW(const unsigned short *s);         // 0x10002c40
    void ClrFlagBits(unsigned int f);               // 0x10001950
    void SetFlagBits(unsigned int f);               // 0x100018f0
    int SetSlot(unsigned int i, int v);             // 0x10002b20
};

class c_GAM_w80e8 : public c_GAM_wnd {
public:
    c_GAM_w80e8(s_GAM_rcInit *p);                   // 0x10009bc0
    void Set144(int v);                             // 0x1000a140

    int _04[81];
};

struct s_GAM_ptrVec {
    s_GAM_ptrVec()
    {
        m_04 = 0;
        m_08 = 0;
        m_00 = 0;
    }
    ~s_GAM_ptrVec() { delete m_00; }

    void **m_00;
    unsigned int m_04;
    unsigned int m_08;

    int Resize(unsigned int n, int keep)
    {
        if (n == m_04) {
            if (!keep)
                m_08 = 0;
            return 1;
        }
        void **p;
        if (n) {
            p = (void **)operator new(n * 4 + 4);
            if (!p)
                return 0;
            if (keep) {
                int c = n < m_04 ? n : m_04;
                for (int i = 0; i < c; i++)
                    p[i] = m_00[i];
                if (m_08 > n)
                    m_08 = n;
            } else {
                m_08 = 0;
            }
        } else {
            p = 0;
        }
        operator delete(m_00);
        m_04 = n;
        m_00 = p;
        return 1;
    }
    void Add(void *e)
    {
        if (m_08 >= m_04)
            if (!Resize(m_04 + 0x40, 1))
                return;
        m_00[m_08++] = e;
    }
};

struct s_GAM_helpRec {
    int m_00, m_04, m_08, m_0c, m_10;
};

class c_GAM_helpFile {
public:
    void GetOrigin(int *a, int *b)
    {
        if (a)
            *a = m_08;
        if (b)
            *b = m_0c;
    }
    void Find(int key, s_GAM_helpRec *out)
    {
        if (out) {
            for (unsigned int i = 0; i < m_90; i++) {
                if (m_88[i].m_00 == key) {
                    *out = m_88[i];
                    break;
                }
            }
        }
    }

    int _00[2];
    int m_08, m_0c;
    int _10[30];
    s_GAM_helpRec *m_88;            // +0x88
    int _8c;
    unsigned int m_90;              // +0x90
};

struct s_GAM_helpLn {
    unsigned short *m_00;
    int m_04, m_08;
    unsigned short *m_0c;
    int m_10;
    int m_14;
};

class c_GAM_helpVec;

struct s_GAM_helpSub {
    s_GAM_helpSub(c_GAM_helpVec *p, int a);

    c_GAM_helpVec *m_00;
    int m_04;
    s_GAM_ptrVec m_08;
};

struct s_GAM_helpItem {
    int m_00;
    int m_04;
    c_GAM_w80e8 *m_08;
    s_GAM_helpSub *m_0c;
    c_GAM_flag01 m_10;
};

class c_GAM_helpVec {
public:
    void *Add(int id, c_GAM_helpFile *f, s_GAM_helpLn *o, int b);

    int _00[2];
    s_GAM_ptrVec m_08;              // +0x08
};

inline s_GAM_helpSub::s_GAM_helpSub(c_GAM_helpVec *p, int a) : m_00(p), m_04(a)
{
    m_08.Resize(0x40, 0);
}

// STUB: GAME 0x100ea390 help entry; stack slots not matched
void *c_GAM_helpVec::Add(int id, c_GAM_helpFile *f, s_GAM_helpLn *o, int b)
{
    void *r = 0;
    s_GAM_rcInit s;
    GAM_ZeroMem(&s, sizeof s);
    s_GAM_helpItem *e = new s_GAM_helpItem;
    if (!e)
        return 0;
    f->GetOrigin(&s.m_1c, &s.m_18);
    s.m_10 = 0;
    s.m_14 = 0;
    s.m_08 = 1;
    s.m_0c = 1;
    s.m_04 = 0x14;
    s.m_00 = 0x14;
    e->m_00 = o->m_14;
    e->m_04 = o->m_10;
    e->m_10 = o->m_0c;
    e->m_08 = new c_GAM_w80e8(&s);
    e->m_08->SetId(0);
    if (id == 1)
        e->m_0c = new s_GAM_helpSub(this, m_08.m_08);
    else
        e->m_0c = 0;
    e->m_08->SetTextW(o->m_00);
    e->m_08->ClrFlagBits(0x20);
    e->m_08->Set144(0);
    e->m_08->SetState((int)o->m_0c);
    m_08.Add(e);
    s_GAM_helpRec rec;
    f->Find(o->m_10, &rec);
    e->m_08->SetSlot(2, rec.m_10 ? rec.m_10 : 0);
    e->m_08->SetSlot(0, rec.m_08 ? rec.m_08 : 0);
    e->m_08->SetSlot(1, rec.m_0c ? rec.m_0c : 0);
    if (b == 1)
        e->m_08->SetFlagBits(0x40);
    switch (id) {
    case 0:
        r = this;
        break;
    case 1:
        r = e->m_0c;
        break;
    default:
        if (id < 0) {
            r = this;
            while (r) {
                r = *(void **)r;
                if (++id >= 0)
                    break;
            }
        }
        break;
    }
    return r;
}

class c_GAM_guib {
public:
    c_GAM_guib()
    {
        m_04 = 0;
        m_08 = 0;
        m_0c = 0;
        Acquire();
    }
    virtual ~c_GAM_guib();
    int Acquire();                                  // 0x100054e0

    int m_04, m_08, m_0c;
};

class c_GAM_pakFile;

class c_GAM_bitmapR : public c_GAM_guib {
public:
    c_GAM_bitmapR(c_GAM_pakFile *f, int key)
    {
        m_14 = 0xff000000;
        m_10 = 0;
        m_18 = 0;
        m_1c = 0;
        Load(f, key);
    }
    virtual ~c_GAM_bitmapR();
    int Load(c_GAM_pakFile *f, int key);            // 0x10006520

    int m_10, m_14, m_18, m_1c;
};

struct s_GAM_ch {
    int m_00[4];
    c_GAM_bitmapR *m_10;
};

struct s_GAM_pakKey {
    int m_00;
    int m_04;
    int m_08;
};

struct s_GAM_pakNode {
    int _00[3];
    int m_0c;
    int m_10;
};

class c_GAM_pakFile {
public:
    int Seek(s_GAM_pakKey *k);                      // 0x10009760
    int Find(int *type, void **data, int *size);    // 0x10009970
    void Close()
    {
        if (m_28) {
            if (m_20 & 0x10000000)
                m_28->m_10 = m_14 - m_28->m_0c - m_28->m_10;
            if (!GAM_10023b80(m_1c, -2, &m_28, 0)) {
                GAM_10023bc0(m_1c, m_28, 0);
                if (!m_28)
                    m_20 &= ~0x10000000;
            }
        }
    }

    int _00[5];
    int m_14;                       // +0x14
    int _18;
    int m_1c;                       // +0x1c
    int m_20;                       // +0x20
    int _24;
    s_GAM_pakNode *m_28;            // +0x28
};

struct s_GAM_fontHdr {
    unsigned int m_00;
    int m_04, m_08, m_0c, m_10;
};

class c_GAM_sprite {
public:
    int Add(c_GAM_pakFile *f, int key);
    void Recalc();                                  // 0x10007380

    int _00[4];
    int m_10;                       // +0x10
    int _14;
    int m_18, m_1c;                 // +0x18
    int m_20;
};

// STUB: GAME 0x10009030 font loading; register allocation not matched
int c_GAM_sprite::Add(c_GAM_pakFile *f, int key)
{
    s_GAM_pakKey k;
    k.m_00 = 0x1002;
    k.m_04 = key;
    k.m_08 = 0;
    int r = f->Seek(&k);
    if (r)
        return r;
    int type = 1;
    s_GAM_fontHdr *hdr;
    int size;
    int err = f->Find(&type, (void **)&hdr, &size);
    if (err) {
        f->Close();
        return err;
    }
    if (size != 0x14 || hdr->m_00 < 0x50) {
        GAM_10003180(0x12341234, 0, "c_GUIB_Font::LoadFromStore - corrupted file or wrong version");
        f->Close();
        return 0;
    }
    m_10 = hdr->m_08;
    m_1c = hdr->m_10;
    m_18 = hdr->m_0c;
    type = 2;
    int *chars;
    unsigned int num;
    err = f->Find(&type, (void **)&chars, (int *)&num);
    if (err) {
        f->Close();
        return err;
    }
    num >>= 2;
    for (unsigned int i = 0; i < num; i++) {
        k.m_00 = 0x1003;
        k.m_04 = chars[i];
        k.m_08 = 0;
        if (f->Seek(&k))
            continue;
        type = 1;
        void *data;
        if (!f->Find(&type, &data, &size)) {
            s_GAM_ch *ch = (s_GAM_ch *)GAM_Alloc(0x14, "character header", 0x12341234);
            if (ch) {
                GAM_CopyMem(ch, data, size);
                ch->m_10 = new c_GAM_bitmapR(f, 0);
                GAM_10023b10(m_20, chars[i], ch, -1, 0);
            }
        }
        f->Close();
    }
    f->Close();
    GAM_10023cd0(m_20);
    Recalc();
    return 0;
}

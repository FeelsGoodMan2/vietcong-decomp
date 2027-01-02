// UniPage script callbacks registered by GAM_UniPage_Setup (gam_sw114_11.cpp)

class c_GAM_node {
public:
    void SetFlagBits(unsigned int f);   // 0x100018f0
    void ClrFlagBits(unsigned int f);   // 0x10001950
    void Notify27();                    // 0x100026b0
    void MarkDirty();                   // 0x10003170
};

class c_GUI_list2 {
public:
    int Select(unsigned int i, int on); // 0x1000dca0
};

class c_GAM_listInner {
public:
    unsigned int AddW(const unsigned short *a); // 0x1000e610
};

class c_GAM_inner {
public:
    int Func_1000edb0(int i, int v);    // 0x1000edb0
    int SetItem14(unsigned int i, int v); // 0x1000ee10
};

struct s_UPListBox {
    int _00[6];
    void *m_18;
};

struct s_UPButton {
    int _00[8];
    c_GAM_node *m_20;
};

struct s_UPItem {
    int m_0;
    void *m_4;
};

struct s_UPPage {
    int _00[0x12c / 4];
    s_UPItem **m_12c;
    int _130;
    unsigned int m_134;
};

struct c_GUI_UniPage {
    int _00[0xf8 / 4];
    s_UPPage *m_f8;

    s_UPItem *Get(unsigned int i, int type)
    {
        s_UPItem *p = m_f8->m_12c[i];
        if (p && i < m_f8->m_134 && p->m_0 == type)
            return p;
        return 0;
    }
};

static __forceinline s_UPItem *UPFind(s_UPPage *pg, unsigned int i, int type)
{
    s_UPItem *p = pg->m_12c[i];
    if (p && i < pg->m_134 && p->m_0 == type)
        return p;
    return 0;
}

static __forceinline unsigned int UPAddText(s_UPItem *p, const unsigned short *s)
{
    if (p && s) {
        s_UPListBox *lb = (s_UPListBox *)p->m_4;
        return ((c_GAM_listInner *)lb->m_18)->AddW(s);
    }
    return 0;
}

// FUNCTION: GAME 0x1001e640
unsigned int GAM_API_1001e640(c_GUI_UniPage *page, unsigned int id, const unsigned short *s)
{
    return UPAddText(UPFind(page->m_f8, id, 4), s);
}

static __forceinline int ItemSelect(s_UPItem *p, int i, int v)
{
    if (p) {
        s_UPListBox *box = (s_UPListBox *)p->m_4;
        return ((c_GAM_inner *)box->m_18)->Func_1000edb0(i, v) != -1;
    }
    return 0;
}

// FUNCTION: GAME 0x1001e680
int GAM_API_1001e680(c_GUI_UniPage *page, unsigned int id, int i, int v)
{
    return ItemSelect(UPFind(page->m_f8, id, 4), i, v);
}

static __forceinline int ListSelect(s_UPItem *p, unsigned int i)
{
    if (p) {
        s_UPListBox *box = (s_UPListBox *)p->m_4;
        return ((c_GUI_list2 *)box->m_18)->Select(i, 1) != -1;
    }
    return 0;
}

// FUNCTION: GAME 0x1001e710
int GAM_API_1001e710(c_GUI_UniPage *page, unsigned int id, unsigned int i)
{
    return ListSelect(UPFind(page->m_f8, id, 4), i);
}

static __forceinline int UPSetItem14(s_UPItem *p, unsigned int i, int v)
{
    if (p) {
        s_UPListBox *lb = (s_UPListBox *)p->m_4;
        return ((c_GAM_inner *)lb->m_18)->SetItem14(i, v);
    }
    return 0;
}

// FUNCTION: GAME 0x1001e7a0
int GAM_API_1001e7a0(c_GUI_UniPage *page, unsigned int id, unsigned int i, int v)
{
    return UPSetItem14(UPFind(page->m_f8, id, 4), i, v);
}

// FUNCTION: GAME 0x1001eb20
int GAM_API_1001eb20(c_GUI_UniPage *page, unsigned int id, int on)
{
    s_UPItem *p = page->Get(id, 3);
    if (p) {
        s_UPButton *b = (s_UPButton *)p->m_4;
        if (on)
            b->m_20->ClrFlagBits(0x20);
        else
            b->m_20->SetFlagBits(0x20);
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x1001eb80
int GAM_API_1001eb80(c_GUI_UniPage *page, unsigned int id, int on)
{
    s_UPItem *p = page->Get(id, 3);
    if (p) {
        s_UPButton *b = (s_UPButton *)p->m_4;
        if (on)
            b->m_20->ClrFlagBits(0x40);
        else
            b->m_20->SetFlagBits(0x40);
        return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x1001ec00
int GAM_API_1001ec00(c_GUI_UniPage *page, unsigned int id)
{
    int v;
    s_UPItem *p;
    p = page->Get(id, 3);
    if (p) {
        s_UPButton *b = (s_UPButton *)p->m_4;
        b->m_20->MarkDirty();
        b->m_20->Notify27();
        v = 1;
    }
    else
        v = 0;
    return v;
}

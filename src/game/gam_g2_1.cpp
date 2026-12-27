// Part A group 1: small accessors and GUI message trampolines.
#include <windows.h>

class c_GAM_wnd {
public:
    int Id();

    int _00[11];
    int m_2c;
};

class c_GUI_spin {
public:
    int OnNotify(int from, int msg, int val, int unused); // 0x10013580
};

class c_GUI_scrollBar {
public:
    int OnButton(int id, unsigned int msg, int a, int b); // 0x100144d0
};

class c_GAM_sgDlg {
public:
    int Notify(int a, int msg, int c, int d); // 0x100deed0
};

class c_GAM_mapDlg {
public:
    int OnMsg(void *id, unsigned int msg, int p, int q); // 0x100dfca0
};

class c_GAM_skinPage2 {
public:
    int HandleMsg(void *ctl, unsigned int msg, int a, int b); // 0x100e3150
};

class c_GAM_skinPage {
public:
    int HandleMsg(void *ctl, unsigned int msg, int a, int b); // 0x100e3a30
};

class c_GAM_mpWnd {
public:
    int HandleMsg(void *ctl, unsigned int msg, int a, int b); // 0x100f07c0
};

class c_GAM_w88c4 {
public:
    int Msg(void *who, int msg, int a, int b); // 0x100f73d0
};

// FUNCTION: GAME 0x100019e0
int c_GAM_wnd::Id()
{
    return m_2c;
}

// FUNCTION: GAME 0x10013210
int GAM_10013210(int id, void *self, int msg, int a, int b)
{
    return ((c_GUI_spin *)self)->OnNotify(id, msg, a, b);
}

// FUNCTION: GAME 0x10013930
int GAM_10013930(int id, void *self, unsigned int msg, int a, int b)
{
    return ((c_GUI_scrollBar *)self)->OnButton(id, msg, a, b);
}

// FUNCTION: GAME 0x10023a30
int GAM_10023a30()
{
    return GetTickCount();
}

// FUNCTION: GAME 0x100df550
int GAM_100df550(int id, void *self, int msg, int a, int b)
{
    return ((c_GAM_sgDlg *)self)->Notify(id, msg, a, b);
}

// FUNCTION: GAME 0x100df570
int GAM_100df570(void *id, void *self, unsigned int msg, int a, int b)
{
    return ((c_GAM_mapDlg *)self)->OnMsg(id, msg, a, b);
}

// FUNCTION: GAME 0x100e3550
int GAM_100e3550(void *ctl, void *self, unsigned int msg, int a, int b)
{
    return ((c_GAM_skinPage2 *)self)->HandleMsg(ctl, msg, a, b);
}

// FUNCTION: GAME 0x100e3c40
int GAM_100e3c40(void *ctl, void *self, unsigned int msg, int a, int b)
{
    return ((c_GAM_skinPage *)self)->HandleMsg(ctl, msg, a, b);
}

// FUNCTION: GAME 0x100eeb30
int GAM_100eeb30(void *ctl, void *self, unsigned int msg, int a, int b)
{
    return ((c_GAM_mpWnd *)self)->HandleMsg(ctl, msg, a, b);
}

// FUNCTION: GAME 0x100f6cb0
int GAM_100f6cb0(void *who, void *self, int msg, int a, int b)
{
    return ((c_GAM_w88c4 *)self)->Msg(who, msg, a, b);
}

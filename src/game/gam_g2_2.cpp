// Part A group 2: GUI message trampolines and enum callback.
class c_GAM_wnd;
class c_GAM_node;

class c_GAM_keyDlg {
public:
    int OnMsg(void *ctl, unsigned int msg, int a, int b); // 0x100fb8b0
};

class c_GAM_cfgDlg {
public:
    int HandleMsg(void *ctl, unsigned int msg, int a, int b); // 0x100fdb20
};

class c_GAM_optDlg {
public:
    int OnMsg(int id, int msg, int val, int d); // 0x10100250
};

class c_GAM_srvPage14 {
public:
    int Notify(c_GAM_wnd *a, unsigned int msg, int c, int d); // 0x10101810
};

class c_GAM_addr {
public:
    int OnMsg(void *ctl, unsigned int msg, int a, int b); // 0x10103490
};

class c_GAM_passDlg {
public:
    int OnMsg(int ctl, int msg, int a, int on); // 0x10104060
};

class c_GAM_hosts {
public:
    int OnHost(int ev, int b, int c, void *h); // 0x10105140
};

class c_GAM_srvDlg {
public:
    int OnKey(int id, int msg, int a, int b); // 0x10106200
};

class c_GAM_w86b {
public:
    int HandleMsg(void *ctl, unsigned int msg, int a, unsigned int b); // 0x10108960
};

class c_GAM_voiceDlg {
public:
    int Notify(c_GAM_node *a, unsigned int msg, int b, int c); // 0x1010ce40
};

// FUNCTION: GAME 0x100f9e80
int GAM_100f9e80(void *ctl, void *self, unsigned int msg, int a, int b)
{
    return ((c_GAM_keyDlg *)self)->OnMsg(ctl, msg, a, b);
}

// FUNCTION: GAME 0x100fd350
int GAM_100fd350(void *ctl, void *self, unsigned int msg, int a, int b)
{
    return ((c_GAM_cfgDlg *)self)->HandleMsg(ctl, msg, a, b);
}

// FUNCTION: GAME 0x100ffc30
int GAM_100ffc30(int id, void *self, int msg, int val, int d)
{
    return ((c_GAM_optDlg *)self)->OnMsg(id, msg, val, d);
}

// FUNCTION: GAME 0x101007e0
int GAM_101007e0(c_GAM_wnd *ctl, void *self, unsigned int msg, int c, int d)
{
    return ((c_GAM_srvPage14 *)self)->Notify(ctl, msg, c, d);
}

// FUNCTION: GAME 0x10102e80
int GAM_10102e80(void *ctl, void *self, unsigned int msg, int a, int b)
{
    return ((c_GAM_addr *)self)->OnMsg(ctl, msg, a, b);
}

// FUNCTION: GAME 0x10103990
int GAM_10103990(int ctl, void *self, int msg, int a, int on)
{
    return ((c_GAM_passDlg *)self)->OnMsg(ctl, msg, a, on);
}

// FUNCTION: GAME 0x10104f30
int GAM_EnumCb(unsigned long a, void *b, void *c, void *d, void *e)
{
    return ((c_GAM_hosts *)e)->OnHost((int)a, (int)b, (int)c, d);
}

// FUNCTION: GAME 0x101061e0
int GAM_101061e0(int id, void *self, int msg, int a, int b)
{
    return ((c_GAM_srvDlg *)self)->OnKey(id, msg, a, b);
}

// FUNCTION: GAME 0x1010b1f0
int GAM_1010b1f0(void *ctl, void *self, unsigned int msg, int a, unsigned int b)
{
    return ((c_GAM_w86b *)self)->HandleMsg(ctl, msg, a, b);
}

// FUNCTION: GAME 0x1010bab0
int GAM_1010bab0(c_GAM_node *ctl, void *self, unsigned int msg, int b, int c)
{
    return ((c_GAM_voiceDlg *)self)->Notify(ctl, msg, b, c);
}

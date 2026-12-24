// Swarm 55: menu fonts, metrics and icons for the current screen height.
#include <windows.h>

class c_GAM_ref8 {
public:
    void Release();                                 // 0x100054f0
};

class c_GAM_sprite : public c_GAM_ref8 {
public:
    c_GAM_sprite(char *name);                       // 0x10006b40

    int _00[17];
};

class c_GAM_bitmap : public c_GAM_ref8 {
public:
    c_GAM_bitmap(char *name);                       // 0x100055c0
    int Load(char *name);                           // 0x10006720

    int _00[8];
};

class c_GAM_styleP {
public:
    void Set(int key, void *obj);                   // 0x10003640
    int SetBmp(int key, c_GAM_bitmap *src);         // 0x10003bc0
};

extern c_GAM_sprite *g_1071bab4;
extern unsigned int g_1071bac0;
extern unsigned int g_1071bafc;
extern int g_1071bb50;
extern c_GAM_sprite *g_1071bac8, *g_1071bb5c;

// FUNCTION: GAME 0x100e43e0
int GAM_100e43e0(c_GAM_styleP *st, int w, unsigned int h, unsigned int flags)
{
    unsigned int v = h;
    int line;
    g_1071bac8 = 0;
    g_1071bb5c = 0;
    if (v < 600) {
        line = 0xe;
        v = 9;
        g_1071bac0 = 0x48;
        g_1071bafc = 0x10;
        g_1071bb50 = 5;
        g_1071bab4 = new c_GAM_sprite("G\\TEXTURES\\gui\\Fnt\\tahoma08.fnt");
        if (flags & 1) {
            g_1071bac8 = new c_GAM_sprite("G\\TEXTURES\\gui\\Fnt\\tahoma14.fnt");
            g_1071bb5c = new c_GAM_sprite("G\\TEXTURES\\gui\\Fnt\\tahoma21.fnt");
        }
    }
    else if (v < 0x300) {
        line = 0x10;
        v = 0xb;
        g_1071bac0 = 0x4c;
        g_1071bafc = 0x12;
        g_1071bb50 = 6;
        g_1071bab4 = new c_GAM_sprite("G\\TEXTURES\\gui\\Fnt\\tahoma09.fnt");
        if (flags & 1) {
            g_1071bac8 = new c_GAM_sprite("G\\TEXTURES\\gui\\Fnt\\tahoma15.fnt");
            g_1071bb5c = new c_GAM_sprite("G\\TEXTURES\\gui\\Fnt\\tahoma23.fnt");
        }
    }
    else {
        line = 0x14;
        v = 0xd;
        g_1071bac0 = 0x74;
        g_1071bafc = 0x16;
        g_1071bb50 = 8;
        g_1071bab4 = new c_GAM_sprite("G\\TEXTURES\\gui\\Fnt\\tahoma11.fnt");
        if (flags & 1) {
            g_1071bac8 = new c_GAM_sprite("G\\TEXTURES\\gui\\Fnt\\tahoma17.fnt");
            g_1071bb5c = new c_GAM_sprite("G\\TEXTURES\\gui\\Fnt\\tahoma27.fnt");
        }
    }
    st->Set(0x15, (void *)v);
    st->Set(0x16, (void *)line);
    st->Set(0x18, (void *)g_1071bac0);
    st->Set(0x19, (void *)g_1071bafc);
    st->Set(0x11, g_1071bab4);
    g_1071bab4->Release();
    if (flags & 4) {
        c_GAM_bitmap *bmp = new c_GAM_bitmap("G\\Textures\\GUI\\Icon_combo.tga");
        st->SetBmp(9, bmp);
        bmp->Load("G\\Textures\\GUI\\Icon_combo_mo.tga");
        st->SetBmp(0xa, bmp);
        bmp->Load("G\\Textures\\GUI\\Icon_scroll_up.tga");
        st->SetBmp(0x1, bmp);
        bmp->Load("G\\Textures\\GUI\\Icon_scroll_up_mo.tga");
        st->SetBmp(0x2, bmp);
        bmp->Load("G\\Textures\\GUI\\Icon_scroll_dn.tga");
        st->SetBmp(0x3, bmp);
        bmp->Load("G\\Textures\\GUI\\Icon_scroll_dn_mo.tga");
        st->SetBmp(0x4, bmp);
        bmp->Load("G\\Textures\\GUI\\Icon_scroll_lf.tga");
        st->SetBmp(0x5, bmp);
        bmp->Load("G\\Textures\\GUI\\Icon_scroll_lf_mo.tga");
        st->SetBmp(0x6, bmp);
        bmp->Load("G\\Textures\\GUI\\Icon_scroll_rg.tga");
        st->SetBmp(0x7, bmp);
        bmp->Load("G\\Textures\\GUI\\Icon_scroll_rg_mo.tga");
        st->SetBmp(0x8, bmp);
        bmp->Load("G\\Textures\\GUI\\Icon_slide.tga");
        st->SetBmp(0xb, bmp);
        bmp->Load("G\\Textures\\GUI\\Icon_slide_mo.tga");
        st->SetBmp(0xc, bmp);
        bmp->Load("G\\Textures\\GUI\\Icon_scrollbutton.tga");
        st->SetBmp(0x14, bmp);
        bmp->Load("G\\Textures\\GUI\\Icon_scrollbutton_down.tga");
        st->SetBmp(0x15, bmp);
        bmp->Load("G\\Textures\\GUI\\Icon_scrollbutton_up.tga");
        st->SetBmp(0x16, bmp);
        bmp->Load("G\\Textures\\GUI\\Icon_scrollbutton_scroll.tga");
        st->SetBmp(0x17, bmp);
        bmp->Release();
    }
    if (flags & 2) {
        st->Set(0x1c, (void *)0x2aef);
        st->Set(0x1e, (void *)0x2af0);
        st->Set(0x1f, (void *)0x2aee);
        st->Set(0x20, (void *)0x2af1);
        st->Set(0x21, (void *)0x2af2);
    }
    return 1;
}

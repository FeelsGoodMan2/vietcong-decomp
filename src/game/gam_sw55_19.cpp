// Swarm 55: style value setter.

class c_GAM_res {
public:
    int Acquire();                                  // 0x100054e0
    void Release();                                 // 0x100054f0
};

class c_GAM_sprite : public c_GAM_res {
public:
    c_GAM_sprite();                                 // 0x10006aa0
    int Load(void *l);                              // 0x10007290

    int _00[17];
};

class c_GUI_styleP {
public:
    int Set(int key, void *obj);

    int _00[3];
    void *m_0c;
    void *m_10;
    void *m_14;
    void *m_18;
    void *m_1c;
    void *m_20;
    void *m_24;
    void *m_28;
    void *m_2c;
    void *m_30;
    void *m_34;
    void *m_38;
    void *m_3c;
    void *m_40;
    void *m_44;
    void *m_48;
    void *m_4c;
    void *m_50;
    void *m_54;
    void *m_58;
    void *m_5c;
    void *m_60;
    void *m_64;
    void *m_68;
    void *m_6c;
    void *m_70;
    void *m_74;
    void *m_78;
    void *m_7c;
    void *m_80;
    void *m_84;
    void *m_88;
    void *m_8c;
    void *m_90;
    c_GAM_res *m_94;
    c_GAM_sprite *m_98;
    c_GAM_sprite *m_9c;
};

// FUNCTION: GAME 0x10003640
int c_GUI_styleP::Set(int key, void *obj)
{
    switch (key) {
    case 8:
        m_2c = obj;
        return 0;
    case 11:
        m_30 = obj;
        return 0;
    case 13:
        m_34 = obj;
        return 0;
    case 9:
        m_38 = obj;
        return 0;
    case 10:
        m_3c = obj;
        return 0;
    case 14:
        m_40 = obj;
        return 0;
    case 12:
        m_44 = obj;
        return 0;
    case 15:
        m_48 = obj;
        return 0;
    case 16:
        m_4c = obj;
        return 0;
    case 0:
        m_50 = obj;
        return 0;
    case 1:
        m_54 = obj;
        return 0;
    case 3:
        m_58 = obj;
        return 0;
    case 5:
        m_60 = obj;
        return 0;
    case 6:
        m_64 = obj;
        return 0;
    case 7:
        m_68 = obj;
        return 0;
    case 4:
        m_5c = obj;
        return 0;
    case 17:
        if (m_94)
            m_94->Release();
        m_94 = (c_GAM_res *)obj;
        m_94->Acquire();
        return 0;
    case 18:
        if (m_98)
            m_98->Release();
        m_98 = new c_GAM_sprite;
        m_98->Load(obj);
        return 0;
    case 19:
        if (m_9c)
            m_9c->Release();
        m_9c = new c_GAM_sprite;
        m_9c->Load(obj);
        return 0;
    case 21:
        m_80 = obj;
        return 0;
    case 22:
        m_84 = obj;
        return 0;
    case 23:
        m_88 = obj;
        return 0;
    case 24:
        m_8c = obj;
        return 0;
    case 25:
        m_90 = obj;
        return 0;
    case 20:
        m_6c = obj;
        return 0;
    case 36:
        m_70 = obj;
        return 0;
    case 37:
        m_74 = obj;
        return 0;
    case 27:
        m_78 = obj;
        return 0;
    case 26:
        m_7c = obj;
        return 0;
    case 28:
        m_0c = obj;
        return 0;
    case 29:
        m_10 = obj;
        return 0;
    case 30:
        m_14 = obj;
        return 0;
    case 31:
        m_18 = obj;
        return 0;
    case 32:
        m_1c = obj;
        return 0;
    case 34:
        m_20 = obj;
        return 0;
    case 35:
        m_24 = obj;
        return 0;
    case 33:
        m_28 = obj;
        return 0;
    }
    return 7;
}

// HUD ammunition counter

extern "C" int sprintf(char *buf, const char *fmt, ...);

struct s_GAM_vtx { float x, y, z, rhw; unsigned long col; float u, v; };
struct s_GAM_quadW {
    float x0, y0, x1, y1, u0, v0, u1, v1;
    unsigned long col;
    s_GAM_vtx *buf;
    unsigned int *num;
};
void GAM_AddQuadW(s_GAM_quadW *q, float s);         // 0x10112e70

struct s_GAM_weapDefH {
    int _00[0x1d];
    int m_type;                     // +0x74
    int _78[0xc];
    short m_a8;                     // +0xa8 magazine size
    unsigned short m_aa;            // +0xaa ammo type
    int _ac[0x23];
    int m_138, m_13c;               // +0x138
};
struct s_GAM_weaponH {
    s_GAM_weapDefH *m_def;
    int _04[0xe];
    short m_3c;                     // +0x3c rounds in the weapon
};
class c_GAM_player {
public:
    short GetAmmo(short type);                      // 0x101883a0
    s_GAM_weaponH *EnsureWeapon();                  // 0x1018d510
};

class c_GAM_drv7 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49();
    virtual void Draw(void *v, unsigned int n, int fvf, int type, int tex, int a, int b, int c); // +0xc8
    virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58();
    virtual void V59();
    virtual float TextW(int font, float k, char *s);    // +0xf0
    virtual void V61();
    virtual void Print(float x, float y, int font, float sx, float sy, int col, char *s); // +0xf8
    virtual void V63(); virtual void V64(); virtual void V65(); virtual void V66();
    virtual void V67(); virtual void V68();
    virtual void SetZ(int a);                       // +0x114
};
extern c_GAM_drv7 *g_1077748c;
extern float g_10723310, g_10762b00, g_107414c0, g_107632d8;
extern int g_10768758, g_1076875c;
extern float g_1071d8c8, g_1071d8cc, g_10209644, g_10209648;
extern int g_1075cd78[9];

// FUNCTION: GAME 0x10113890
void GAM_HudAmmo(c_GAM_player *pl, int big)
{
    s_GAM_weaponH *w = pl->EnsureWeapon();
    if (!w)
        return;
    int cur;
    unsigned int mags;
    int iconCur, iconMags;
    switch (w->m_def->m_type) {
    case 11:
        cur = 0;
        mags = pl->GetAmmo(0x17);
        iconMags = w->m_def->m_138;
        iconCur = 0xff;
        break;
    case 5:
        cur = 0;
        mags = pl->GetAmmo(0x13);
        iconCur = 0xff;
        iconMags = w->m_def->m_138;
        break;
    case 8:
        cur = 0;
        mags = pl->GetAmmo(0x14);
        iconMags = w->m_def->m_138;
        iconCur = 0xff;
        break;
    case 9:
        cur = 0;
        mags = pl->GetAmmo(0x16);
        iconCur = 0xff;
        iconMags = w->m_def->m_138;
        break;
    default:
        if (w->m_def->m_a8 == 0)
            return;
        if (w->m_def->m_a8 == 1) {
            cur = 0;
            mags = pl->GetAmmo(w->m_def->m_aa) + w->m_3c;
            iconCur = 0xff;
            iconMags = w->m_def->m_138;
        } else {
            cur = w->m_3c;
            if (w->m_def->m_138 == w->m_def->m_13c) {
                mags = pl->GetAmmo(w->m_def->m_aa);
                iconCur = w->m_def->m_138;
                iconMags = iconCur;
            } else {
                mags = pl->GetAmmo(w->m_def->m_aa);
                if (mags > 0)
                    mags = (mags - 1) / w->m_def->m_a8 + 1;
                iconCur = w->m_def->m_13c;
                iconMags = w->m_def->m_138;
            }
        }
        break;
    }
    if (cur != g_10768758) {
        g_10768758 = cur;
        g_1071d8c8 = g_10209644;
    }
    if (mags != g_1076875c) {
        g_1076875c = mags;
        g_1071d8cc = g_10209648;
    }
    unsigned int n;
    s_GAM_quadW q;
    s_GAM_vtx v[12];
    char txt[100];
    n = 0;
    q.num = &n;
    q.buf = v;
    float x = g_10762b00 + g_10723310 - 40.0f;
    float y = g_107632d8 + g_107414c0 - 80.0f;
    if (!big && iconCur != 0xff) {
        float a = (g_1071d8c8 + 1.0f) * 0.5f;
        if (a > 1.0f)
            a = 1.0f;
        q.u0 = (float)((unsigned int)iconCur % 7) * 33.0f + 2.0f;
        q.v0 = (float)((unsigned int)iconCur / 7) * 33.0f + 2.0f;
        q.x0 = x;
        q.y0 = y;
        q.u1 = q.u0 + 31.0f;
        q.v1 = q.v0 + 31.0f;
        q.x1 = q.u1 + x - q.u0;
        q.y1 = q.v1 + y - q.v0;
        q.col = 0xffffff - ((int)(a * -255.0f) << 24);
        GAM_AddQuadW(&q, 1.0f / 256.0f);
        sprintf(txt, "%d", cur);
        a = (g_1071d8c8 + 1.0f) * 0.5f;
        if (a > 1.0f)
            a = 1.0f;
        g_1077748c->Print(x - g_1077748c->TextW(3, 1.0f, txt) - 5.0f, y + 6.0f - 10.0f, 3, 1.0f, 1.0f,
                          0xbda86e - ((int)(a * -255.0f) << 24), txt);
    }
    y += 40.0f;
    if (iconMags != 0xff && (!big || g_1071d8cc > 0.0f)) {
        float a;
        if (!big) {
            a = (g_1071d8cc + 1.0f) * 0.5f;
            if (a > 1.0f)
                a = 1.0f;
        } else {
            a = g_1071d8cc * 0.7f;
            if (a > 1.0f)
                a = 1.0f;
        }
        q.u0 = (float)((unsigned int)iconMags % 7) * 33.0f + 2.0f;
        q.v0 = (float)((unsigned int)iconMags / 7) * 33.0f + 2.0f;
        q.x0 = x;
        q.y0 = y;
        q.u1 = q.u0 + 31.0f;
        q.v1 = q.v0 + 31.0f;
        q.x1 = q.u1 + x - q.u0;
        q.y1 = q.v1 + y - q.v0;
        q.col = 0xffffff - ((int)(a * -255.0f) << 24);
        GAM_AddQuadW(&q, 1.0f / 256.0f);
        sprintf(txt, "%d", mags);
        if (!big) {
            a = (g_1071d8cc + 1.0f) * 0.5f;
            if (a > 1.0f)
                a = 1.0f;
        } else {
            a = g_1071d8cc * 0.7f;
            if (a > 1.0f)
                a = 1.0f;
        }
        g_1077748c->Print(x - g_1077748c->TextW(3, 1.0f, txt) - 5.0f, y + 6.0f - 10.0f, 3, 1.0f, 1.0f,
                          0xbda86e - ((int)(a * -255.0f) << 24), txt);
    }
    g_1077748c->SetZ(0);
    g_1077748c->Draw(v, n / 3, 0x144, 4, g_1075cd78[6], 3, 1, 1);
    g_1077748c->SetZ(1);
}

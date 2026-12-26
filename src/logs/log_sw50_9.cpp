// logs.dll: factory functions of exported classes, lightmap texture loading.
#include <windows.h>

struct c_Vector3 {
    float x, y, z;
};

class c_UNET_Connection {
public:
    virtual void V0();
    int _04[0x4c / 4];
    c_UNET_Connection(char *name, unsigned long port); // 0x10126150
};

c_UNET_Connection *UNET_NewConnection(char *name, unsigned long port);

// FUNCTION: LOGS 0x10126d10
c_UNET_Connection *UNET_NewConnection(char *name, unsigned long port)
{
    return new c_UNET_Connection(name, port);
}

HANDLE LOG_10130a80(int a); // 0x10130a80

class c_HTTP_File {
public:
    c_UNET_Connection *m_conn;  // +0x004
    char _08[0x214];
    int m_21c;                  // +0x21c
    HANDLE m_event;             // +0x220

    c_HTTP_File(c_UNET_Connection *conn)
    {
        m_21c = 1;
        m_conn = conn;
        conn->V0();
        m_event = LOG_10130a80(0);
    }
    virtual void V0(); // 0x10056d30
};

// FUNCTION: LOGS 0x10056d80
c_HTTP_File *HTTP_NewFile(c_UNET_Connection *conn)
{
    return new c_HTTP_File(conn);
}

struct s_sphere;
struct s_COL_past_info;

class c_COM_sneak {
public:
    char m_0;                   // +0x00
    char _01[0x97];
    c_COM_sneak(s_sphere *sph, float *a, c_Vector3 *pos, float b, void *owner, float c, s_COL_past_info *past); // 0x1010ad10
    ~c_COM_sneak(); // 0x1010e660
};

extern c_COM_sneak *g_10ff7da0;

// FUNCTION: LOGS 0x1010efc0
void *COM_SNEAK_Create(s_sphere *sph, float *a, c_Vector3 *pos, float b, void *owner, float c, s_COL_past_info *past)
{
    c_COM_sneak *s = new c_COM_sneak(sph, a, pos, b, owner, c, past);
    if (!s->m_0 && s) {
        delete s;
        s = 0;
    }
    g_10ff7da0 = s;
    return s;
}

struct s_PHS_face;
class c_PHS_do;
class c_COM_ColMat;

int LOG_100a33c0(c_Vector3 *pos, float r, unsigned int max, s_PHS_face **out); // 0x100a33c0

class c_PHS_obj {
public:
    char _00[0x438];
    c_PHS_obj(c_PHS_do *d, int nExt, s_PHS_face **ext, int, int, int, float mass, float, c_Vector3 *center, int flags, c_COM_ColMat *mat,
              int nFace, c_Vector3 *corners, c_COM_ColMat **faceMat, int nTri3, c_Vector3 *tri3, c_COM_ColMat **tri3Mat, int nSph, s_sphere *sph,
              int *ref, s_sphere *own, float dens, int, float, float, c_Vector3 *, bool); // 0x100a73a0
};

// FUNCTION: LOGS 0x100b3070
c_PHS_obj *__stdcall LOG_100b3070(c_Vector3 *pos, float r)
{
    s_PHS_face **faces = new s_PHS_face *[10000];
    int n = LOG_100a33c0(pos, r, 10000, faces);
    c_PHS_obj *o = new c_PHS_obj(0, n, faces, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
    delete faces;
    return o;
}

struct s_D3DTex {
    int _00[0x40 / 4];
    int m_id;                   // +0x40
    int _44[6];
    int m_5c;                   // +0x5c
};

struct s_LM_tex {
    s_LM_tex *m_prev;           // +0x00
    s_LM_tex *m_next;           // +0x04
    float m_w;                  // +0x08
    float m_h;                  // +0x0c
    int m_10;                   // +0x10
    int m_id;                   // +0x14
    void *m_data;               // +0x18
    s_LM_tex(); // 0x10084860
    void Delete(); // 0x10084910
};

struct s_LMG_app {
    s_LM_tex *FindTex(int id); // 0x10071d60
};

class c_RenDev {
public:
#define V10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
    virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
    V10(a) V10(b) V10(c) V10(d) V10(e) V10(f) V10(g) V10(h) V10(i) V10(j)
    virtual void k0(); virtual void k1(); virtual void k2(); virtual void k3(); virtual void k4();
    virtual int TexSize(int id, unsigned int *w, unsigned int *h); // +0x1a4
    virtual int TexData(s_D3DTex *t, void *buf);                   // +0x1a8
};

extern c_RenDev *g_1036f8a0;
extern s_LMG_app *g_10372924;
extern HANDLE g_110cb9f0;

// FUNCTION: LOGS 0x10086f30
s_LM_tex *LOG_10086f30(s_D3DTex *t)
{
    if (!t)
        return 0;
    if (!t->m_id)
        return 0;
    if (!g_1036f8a0->TexData(t, 0))
        return 0;
    s_LM_tex *s = g_10372924->FindTex(t->m_id);
    if (s)
        return s;
    unsigned int w, h;
    if (!g_1036f8a0->TexSize(t->m_id, &w, &h))
        return 0;
    s = new s_LM_tex;
    s->m_w = (float)w;
    s->m_h = (float)h;
    void *data = HeapAlloc(g_110cb9f0, 0, w * h);
    s->m_data = data;
    s->m_10 = t->m_5c;
    s->m_id = t->m_id;
    if (!g_1036f8a0->TexData(t, data)) {
        s->Delete();
        return 0;
    }
    return s;
}

// logs.dll: loading screen with its progress bar.
#include <math.h>

class c_RenDev {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void EndScene(); // +0x14
    virtual void v6();
    virtual void BeginScene(); // +0x1c
    virtual void Present(); // +0x20
    virtual void v9();
    virtual void Clear(int a, int b, int w, int h, int e, int f, int g); // +0x28
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual unsigned long GetWidth(); // +0x3c
    virtual unsigned long GetHeight(); // +0x40
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void Draw(void *verts, int n, int fvf, int prim, void *tex, int a, int b, int c); // +0xc8
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68();
    virtual void SetZ(int on); // +0x114
    virtual void v70();
    virtual void SetBlend(int mode); // +0x11c
};

extern c_RenDev *g_1036f8a0;
extern float g_1036f898;
extern float g_1036f89c;
extern void *g_10fa6934;
extern void *g_10fa6938;
extern float g_10fa6958;

struct s_Vtx {
    float x, y, z, rhw;
    unsigned int color;
    float u, v;
};

static __forceinline void SetCommon(s_Vtx *v, unsigned int color)
{
    for (int i = 0; i < 6; i++) {
        v[i].z = 0.0f;
        v[i].rhw = 1.0f;
        v[i].color = color;
    }
}

// STUB: LOGS 0x100ea280 complete logic, frame 8 bytes smaller and FPU order; emutest OK
void LOG_100ea280(int txt, float perc, unsigned int alpha, int a, int b)
{
    s_Vtx v[6];
    if (!g_1036f8a0 || !alpha)
        return;
    unsigned int m;
    if (b)
        m = 255;
    else if (g_10fa6958 > 0.0f)
        m = (unsigned int)(g_10fa6958 * 127.5f);
    else
        m = 0;
    if (m < alpha)
        alpha = m;
    if (!alpha)
        return;
    g_1036f89c = (float)g_1036f8a0->GetWidth();
    g_1036f898 = (float)g_1036f8a0->GetHeight();
    if (a) {
        g_1036f8a0->Clear(0, 0, (int)g_1036f89c, (int)g_1036f898, 1, 0, 0);
        g_1036f8a0->BeginScene();
    }
    g_1036f8a0->SetBlend(3);
    if (g_10fa6938) {
        v[0].x = 0.0f;
        v[0].y = 0.0f;
        v[0].u = 0.0f;
        v[0].v = 0.0f;
        v[2].x = 0.0f;
        v[2].y = g_1036f898;
        v[2].u = 0.0f;
        v[2].v = 0.75f;
        v[1].x = g_1036f89c;
        v[1].y = 0.0f;
        v[1].u = 1.0f;
        v[1].v = 0.0f;
        v[5].x = g_1036f89c;
        v[5].y = g_1036f898;
        v[5].u = 1.0f;
        v[5].v = 0.75f;
        v[3] = v[2];
        v[4] = v[1];
        unsigned int c = (unsigned int)(pow((float)alpha * (1.0f / 255.0f), 2.0) * 255.0f);
        if (c > 255)
            c = 255;
        SetCommon(v, (c << 24) + 0xffffff);
        g_1036f8a0->Draw(v, 2, 0x144, 4, g_10fa6938, 1, 1, 1);
    }
    float cx = g_1036f89c * 0.5f;
    float left0 = cx - 256.0f;
    float left = left0 + 1.0f;
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[2].u = 0.0f;
    v[2].v = 96.0f / 127.0f;
    v[1].u = 1.0f;
    v[1].v = 0.0f;
    v[5].u = 1.0f;
    v[5].v = 96.0f / 127.0f;
    v[0].x = left;
    v[2].x = left;
    v[0].y = g_1036f898 - 125.0f;
    v[2].y = v[0].y + 96.0f;
    v[1].x = cx + 256.0f;
    v[5].x = v[1].x;
    v[5].y = v[2].y;
    v[1].y = v[0].y;
    v[3] = v[2];
    v[4] = v[1];
    unsigned int color = (alpha << 24) + 0xffffff;
    SetCommon(v, color);
    g_1036f8a0->SetZ(0);
    g_1036f8a0->Draw(v, 2, 0x144, 4, g_10fa6934, 1, 1, 1);
    if (!(perc < 0.0f)) {
        float t = perc * 5.0f + 7.0f;
        v[0].x = left;
        v[2].x = left;
        v[0].u = 0.0f;
        v[0].v = 96.0f / 127.0f;
        v[2].u = 0.0f;
        v[2].v = 1.0f;
        v[1].v = 96.0f / 127.0f;
        v[5].v = 1.0f;
        float y = g_1036f898 - 125.0f + 96.0f - 27.0f;
        v[0].y = y;
        v[2].y = y + 32.0f;
        v[1].x = left0 + t + 1.0f;
        v[5].x = v[1].x;
        v[5].y = v[2].y;
        v[1].y = y;
        v[1].u = t * (1.0f / 511.0f);
        v[5].u = v[1].u;
        v[3] = v[2];
        v[4] = v[1];
        SetCommon(v, color);
        g_1036f8a0->Draw(v, 2, 0x144, 4, g_10fa6934, 1, 1, 1);
    }
    g_1036f8a0->SetZ(1);
    if (a) {
        g_1036f8a0->Present();
        g_1036f8a0->EndScene();
    }
}

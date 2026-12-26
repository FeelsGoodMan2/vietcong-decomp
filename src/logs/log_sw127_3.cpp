// logs.dll: lightmapper, computing the voxel shadow map of one light.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

extern HANDLE g_110cb9f0;
extern char g_102411a0[];

struct s_int3 {
    int x, y, z;
};

class c_Vector3 {
public:
    float x, y, z;
};

struct s_LM_vox {               // 0xb0 bytes
    c_Vector3 m_min;            // +0x00
    c_Vector3 m_max;            // +0x0c
    s_int3 m_org;               // +0x18
    c_Vector3 m_cell;           // +0x24
    c_Vector3 m_inv;            // +0x30
    int m_3c;
    int m_40;
    int m_nx;                   // +0x44
    int m_ny;                   // +0x48
    int m_nz;                   // +0x4c
    int m_pitch;                // +0x50
    int m_slice;                // +0x54
    int m_total;                // +0x58
    unsigned char *m_5c;        // +0x5c
    int _60[20];
};

struct s_LM_lamp {
    int _00[8];
    unsigned char m_20;         // +0x20
};

struct s_LM_obj {               // 0x74 bytes
    s_LM_lamp *m_0;             // +0x00
    int _04[4];
    float m_14;                 // +0x14
    int _18[3];
    float m_24;                 // +0x24
    int _28[10];
    c_Vector3 m_pos;            // +0x50
    int _5c[6];
};

struct s_LMG_app {
    HWND m_0;                   // +0x00
    int _04[18];
    unsigned long m_flags;      // +0x4c
    int _50[5];
    unsigned int m_nObj;        // +0x64
    s_LM_obj *m_obj;            // +0x68
    int _6c[4];
    float m_prog1;              // +0x7c
    float m_prog2;              // +0x80
    int m_pos1;                 // +0x84
    int _88[30];
    HWND m_dlg;                 // +0x100
    int _104[11];
    char m_text[0x1018];        // +0x130
    int m_1148;                 // +0x1148
};
extern s_LMG_app *g_10372924;

struct s_LM_job {
    unsigned int m_obj;         // +0x00
    c_Vector3 m_cell;           // +0x04
    int m_nx;                   // +0x10
    int m_ny;                   // +0x14
    int m_nz;                   // +0x18
    c_Vector3 m_min;            // +0x1c
    c_Vector3 m_max;            // +0x28
    HANDLE m_file;              // +0x34
};

void LOG_1006f590(); // 0x1006f590
void LMG_GetLightingInSpace(c_Vector3 *pos, float *out, unsigned long index); // 0x10077210
BOOL CALLBACK LOG_1007ebd0(HWND h, UINT msg, WPARAM w, LPARAM l); // 0x1007ebd0

static __forceinline void LMG_Status(const char *s)
{
    if (g_10372924->m_dlg)
        SetDlgItemTextA(g_10372924->m_dlg, 0x479, s ? s : g_102411a0);
}

static __forceinline void LMG_Log(const char *s)
{
    SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_ADDSTRING, 0, (LPARAM)s);
    int n = SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_GETCOUNT, 0, (LPARAM)s);
    if (n != -1 && n > 0)
        SendDlgItemMessageA(g_10372924->m_dlg, 0x456, LB_SETCURSEL, n - 1, 0);
}

static __forceinline void Preview_Open(HWND *wnd, HDC *dc, HPEN pen)
{
    if ((g_10372924->m_flags & 0x800000) && wnd && dc) {
        if (!*wnd)
            *wnd = CreateDialogParamA(GetModuleHandleA(0), MAKEINTRESOURCEA(0x9f), g_10372924->m_0,
                                      (DLGPROC)LOG_1007ebd0, 0);
        ShowWindow(*wnd, 5);
        *dc = GetDC(*wnd);
        SelectObject(*dc, pen);
    }
}

static __forceinline void Preview_Hide(HWND *wnd, HDC *dc)
{
    if ((g_10372924->m_flags & 0x800000) && wnd && dc && *wnd && *dc) {
        ReleaseDC(*wnd, *dc);
        *dc = 0;
        ShowWindow(*wnd, 0);
    }
}

static __forceinline void Preview_Close(HWND *wnd, HDC *dc)
{
    if (wnd && dc && *wnd && *dc) {
        ReleaseDC(*wnd, *dc);
        DestroyWindow(*wnd);
    }
}

static inline float Abs(float x)
{
    return x < 0.0f ? -x : x;
}

// STUB: LOGS 0x1007ebf0 register allocation and stack slots
s_LM_vox *LOG_1007ebf0(s_LM_job *j)
{
    s_LM_vox *v = (s_LM_vox *)operator new(sizeof(s_LM_vox));
    memset(v, 0, sizeof(*v));
    if (!j->m_obj) {
        v->m_min = j->m_min;
        v->m_max = j->m_max;
        v->m_nx = j->m_nx;
        v->m_ny = j->m_ny;
        v->m_nz = j->m_nz;
    } else {
        s_LM_obj *o = &g_10372924->m_obj[j->m_obj - 1];
        float r = Abs((o->m_0->m_20 & 1) ? o->m_14 / (float)cos(o->m_24) : o->m_14);
        v->m_min.x = o->m_pos.x - r;
        v->m_min.y = o->m_pos.y - r;
        v->m_min.z = o->m_pos.z - r;
        v->m_max.x = r + o->m_pos.x;
        v->m_max.y = r + o->m_pos.y;
        v->m_max.z = r + o->m_pos.z;
    }
    v->m_cell = j->m_cell;
    v->m_inv.x = 1.0f / j->m_cell.x;
    v->m_inv.y = 1.0f / j->m_cell.y;
    v->m_inv.z = 1.0f / j->m_cell.z;
    int ix0 = (int)((v->m_min.x - j->m_min.x) * v->m_inv.x);
    int iy0 = (int)((v->m_min.y - j->m_min.y) * v->m_inv.y);
    int iz0 = (int)((v->m_min.z - j->m_min.z) * v->m_inv.z);
    int ix1 = (int)((v->m_max.x - j->m_min.x) * v->m_inv.x) + 1;
    int iy1 = (int)((v->m_max.y - j->m_min.y) * v->m_inv.y) + 1;
    int iz1 = (int)((v->m_max.z - j->m_min.z) * v->m_inv.z) + 1;
    v->m_org.x = ix0;
    v->m_org.y = iy0;
    v->m_org.z = iz0;
    v->m_min.x = ix0 * v->m_cell.x + j->m_min.x;
    v->m_min.y = iy0 * v->m_cell.y + j->m_min.y;
    v->m_min.z = iz0 * v->m_cell.z + j->m_min.z;
    v->m_max.x = ix1 * v->m_cell.x + j->m_min.x;
    v->m_max.y = iy1 * v->m_cell.y + j->m_min.y;
    v->m_max.z = iz1 * v->m_cell.z + j->m_min.z;
    int nx = ix1 - ix0 + 1;
    int ny = iy1 - iy0 + 1;
    int nz = iz1 - iz0 + 1;
    v->m_nx = nx;
    v->m_ny = ny;
    v->m_nz = nz;
    v->m_pitch = nx;
    v->m_slice = ny * nx;
    v->m_total = nz * ny * nx;
    v->m_3c = 0;
    v->m_40 = 1;

    LMG_Log("Allocating memory:");
    LOG_1006f590();
    sprintf(g_10372924->m_text, "%dx%dx%d : %d Bytes", v->m_nx, v->m_ny, v->m_nz, v->m_total);
    LMG_Log(g_10372924->m_text);
    LOG_1006f590();

    unsigned char *out = (unsigned char *)HeapAlloc(g_110cb9f0, 0, v->m_total);
    v->m_5c = out;
    memset(out, 0, v->m_total);
    HPEN pen = CreatePen(1, 0, 0xffff00);
    int count = 1;
    for (unsigned int i = 0; i < g_10372924->m_nObj; i++)
        if (g_10372924->m_obj[i].m_0->m_20 & 0x40)
            count++;
    if (g_10372924->m_dlg) {
        unsigned int total = nz * ny ? nz * ny : 1;
        g_10372924->m_prog1 = 32000.0f / (float)total;
        SendMessageA(GetDlgItem(g_10372924->m_dlg, 0x477), 0x401, 0, MAKELPARAM(0, 32000));
    }
    if (g_10372924->m_dlg) {
        g_10372924->m_pos1 = 0;
        SendMessageA(GetDlgItem(g_10372924->m_dlg, 0x477), 0x402, 0, 0);
    }
    LOG_1006f590();
    HWND wnd = 0;
    HDC dc = 0;
    g_10372924->m_1148 = 0;
    g_10372924->m_flags |= 0x800000;
    unsigned int rows = 0;
    c_Vector3 pos;
    float z = v->m_cell.z * 0.5f + v->m_min.z;
    for (int iz = 0; iz < nz; iz++) {
        sprintf(g_10372924->m_text, "Computing light nr: %d/%d   (%d/%d)", j->m_obj + 1, count, iz + 1, nz);
        LMG_Status(g_10372924->m_text);
        pos.z = z;
        float y = v->m_cell.y * 0.5f + v->m_min.y;
        for (int iy = 0; iy < ny; iy++) {
            pos.y = y;
            if (g_10372924->m_flags & 0x1000000) {
                POINT pt;
                Preview_Open(&wnd, &dc, pen);
                MoveToEx(dc, 0, iy, &pt);
                LineTo(dc, 0x280, iy);
            } else {
                Preview_Hide(&wnd, &dc);
            }
            float x = v->m_cell.x * 0.5f + v->m_min.x;
            for (int ix = 0; ix < nx; ix++) {
                float light;
                pos.x = x;
                LMG_GetLightingInSpace(&pos, &light, j->m_obj);
                *out = (unsigned char)((int)(light * 15.0f) & 0xf);
                out++;
                int color = (int)(light * 16711680.0f) | (int)(light * 65280.0f) | (int)(light * 255.0f);
                if (g_10372924->m_flags & 0x1000000) {
                    Preview_Open(&wnd, &dc, pen);
                    SetPixel(dc, ix, iy, color);
                } else {
                    Preview_Hide(&wnd, &dc);
                }
                x += v->m_cell.x;
            }
            rows++;
            if (g_10372924->m_dlg) {
                g_10372924->m_pos1 = rows;
                int p = (int)((float)rows * g_10372924->m_prog1);
                SendMessageA(GetDlgItem(g_10372924->m_dlg, 0x477), 0x402, p, 0);
            }
            LOG_1006f590();
            if (g_10372924->m_flags & 2)
                goto done;
            y += v->m_cell.y;
        }
        z += v->m_cell.z;
    }
done:
    Preview_Close(&wnd, &dc);
    DeleteObject(pen);
    return v;
}

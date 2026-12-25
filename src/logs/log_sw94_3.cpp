// logs.dll: lightmapper, writing the shadow map file (shadows.shm).
#include <windows.h>
#include <string.h>

struct s_int3 {
    int x, y, z;
};

class c_Vector3 {
public:
    float x, y, z;
};

struct s_LM_lamp {
    int _00[8];
    unsigned char m_20;         // +0x20
};

struct s_LM_obj {               // 0x74 bytes
    s_LM_lamp *m_0;             // +0x00
    int _04[28];
};

struct s_LMG_app {
    HWND m_main;                // +0x00
    int _04[18];
    unsigned long m_flags;      // +0x4c
    int _50[5];
    unsigned int m_nObj;        // +0x64
    s_LM_obj *m_obj;            // +0x68
    int _6c[4];
    float m_prog1;              // +0x7c
    float m_prog2;              // +0x80
    float m_pos1;               // +0x84
    float m_pos2;               // +0x88
    int _8c[23];
    c_Vector3 m_min;            // +0xe8
    c_Vector3 m_max;            // +0xf4
    HWND m_dlg;                 // +0x100
    int _104[10];
    char *m_dir;                // +0x12c
};
extern s_LMG_app *g_10372924;

struct s_LM_job {
    unsigned int m_obj;         // +0x00
    float m_cellX;              // +0x04
    float m_cellY;              // +0x08
    float m_cellZ;              // +0x0c
    int m_nx, m_ny, m_nz;       // +0x10
    c_Vector3 m_min;            // +0x1c
    c_Vector3 m_max;            // +0x28
    HANDLE m_file;              // +0x34
};

int LOG_1007c780(float a, float b); // 0x1007c780
void LOG_1007f410(s_LM_job *j); // 0x1007f410

static __forceinline int Cells94(float a, float b)
{
    float q = a / b;
    int n = (int)q;
    if (q - n < 0.0001f)
        return n;
    return n + 1;
}

static __forceinline void Put94(HANDLE h, const void *p, DWORD len)
{
    DWORD w = 0;
    WriteFile(h, p, len, &w, 0);
}

static __forceinline void Range1_94(unsigned int n)
{
    if (g_10372924->m_dlg) {
        if (!n)
            n = 1;
        g_10372924->m_prog1 = 32000.0f / (float)n;
        SendMessageA(GetDlgItem(g_10372924->m_dlg, 0x477), WM_USER + 1, 0, MAKELPARAM(0, 32000));
    }
}

static __forceinline void Range2_94(float step)
{
    if (g_10372924->m_dlg) {
        g_10372924->m_prog2 = step;
        SendMessageA(GetDlgItem(g_10372924->m_dlg, 0x478), WM_USER + 1, 0, MAKELPARAM(0, 32000));
    }
}

static __forceinline void Pos1_94(int pos)
{
    if (g_10372924->m_dlg) {
        g_10372924->m_pos1 = (float)pos;
        SendMessageA(GetDlgItem(g_10372924->m_dlg, 0x477), WM_USER + 2, pos, 0);
    }
}

static __forceinline void Pos2_94(int pos)
{
    if (g_10372924->m_dlg) {
        g_10372924->m_pos2 = (float)pos;
        SendMessageA(GetDlgItem(g_10372924->m_dlg, 0x478), WM_USER + 2, pos, 0);
    }
}

// Writes shadows.shm: header, then one shadow map tree for all lights and one for every light with flag 0x40.
// cx, cy, cz: size of a cell.
// STUB: LOGS 0x1007f900 one extra stack slot; emutest OK
void LOG_1007f900(float cx, float cy, float cz)
{
    g_10372924->m_flags |= 0x10;
    if (g_10372924->m_flags & 2)
        return;

    char path[256];
    const char *dir = g_10372924->m_dir;
    int len = strlen(dir);
    memcpy(path, dir, len + 1);
    if (path[len - 1] != '\\') {
        path[len] = '\\';
        len++;
    }
    memcpy(path + len, "shadows.shm", 12);

    HANDLE h = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (h == INVALID_HANDLE_VALUE) {
        HANDLE r = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, 0, 0);
        if (r != INVALID_HANDLE_VALUE) {
            CloseHandle(r);
            MessageBoxA(g_10372924->m_main, "Read Only file. Nic z toho nebude...", "Error", MB_OK);
            g_10372924->m_flags |= 2;
            return;
        }
        MessageBoxA(g_10372924->m_main, "Can't create file", "Error", MB_OK);
        return;
    }

    s_LM_job j;
    j.m_cellX = cx;
    j.m_cellY = cy;
    j.m_cellZ = cz;
    if (cx <= 0.0f)
        j.m_nx = 0;
    else
        j.m_nx = Cells94(g_10372924->m_max.x - g_10372924->m_min.x, cx);
    if (cy <= 0.0f)
        j.m_ny = 0;
    else
        j.m_ny = LOG_1007c780(g_10372924->m_max.y - g_10372924->m_min.y, cy);
    // the original tests cx here, not cz
    if (cx <= 0.0f)
        j.m_nz = 0;
    else
        j.m_nz = LOG_1007c780(g_10372924->m_max.z - g_10372924->m_min.z, cz);
    j.m_min = g_10372924->m_min;
    j.m_max = g_10372924->m_max;
    j.m_file = h;

    int tmp = 0x534d4853;       // "SHMS"
    Put94(h, &tmp, 4);
    tmp = 2;
    Put94(h, &tmp, 4);
    Put94(h, &j.m_cellX, 4);
    Put94(h, &j.m_cellY, 4);
    Put94(h, &j.m_cellZ, 4);
    Put94(h, &j.m_min.x, 4);
    Put94(h, &j.m_min.y, 4);
    Put94(h, &j.m_min.z, 4);
    Put94(h, &j.m_max.x, 4);
    Put94(h, &j.m_max.y, 4);
    Put94(h, &j.m_max.z, 4);
    Put94(h, &j.m_nx, 4);
    Put94(h, &j.m_ny, 4);
    Put94(h, &j.m_nz, 4);

    int num = 0;
    LONG hi = 0;
    LONG pos = SetFilePointer(h, 0, &hi, FILE_END);
    Put94(h, &num, 4);

    Range1_94(g_10372924->m_nObj);
    Range2_94(32000.0f);
    Pos1_94(0);
    Pos2_94(0);

    j.m_obj = 0;
    LOG_1007f410(&j);
    num++;
    for (unsigned int i = 0; i < g_10372924->m_nObj; i++) {
        if (g_10372924->m_obj[i].m_0->m_20 & 0x40) {
            j.m_obj = i + 1;
            LOG_1007f410(&j);
            num++;
        }
    }

    hi = pos >= 0 ? 0 : -1;
    SetFilePointer(h, pos, &hi, FILE_BEGIN);
    Put94(h, &num, 4);
    CloseHandle(h);
}

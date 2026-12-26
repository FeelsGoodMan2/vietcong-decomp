// logs.dll: shadow map (SHM) loading and lookup.
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_ShmLayer {             // 0x2c bytes
    int m_min[3];               // +0x00
    int m_max[3];               // +0x0c
    unsigned char m_id;         // +0x18
    int m_nx, m_ny, m_nz;       // +0x1c
    unsigned char *m_28;        // +0x28
};

class c_SHM {
public:
    c_Vector3 m_org;            // +0x00
    c_Vector3 m_0c;             // +0x0c
    int m_ip[3];                // +0x18
    c_Vector3 m_pos;            // +0x24
    float m_w[8];               // +0x30
    c_Vector3 m_cell;           // +0x50
    c_Vector3 m_scale;          // +0x5c
    int m_68, m_6c, m_70;
    unsigned int m_nLayer;      // +0x74
    s_ShmLayer *m_layer;        // +0x78
};

class c_RenDev {
public:
#define V8(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7();
    V8(0) V8(1) V8(2)
    virtual HWND GetWindow();   // +0x60
};

extern HANDLE g_110cb9f0;
extern c_SHM *g_10372928;
extern int *g_10372900;
extern c_RenDev *g_1036f8a0;

void COM_SHM_Release(); // 0x10085af0
void *BF_FileOpen(char *name, ulong mode, int flag); // 0x1001a120
ulong BF_FileRead(void *f, void *buf, ulong n); // 0x1001a7a0
void BF_FileClose(void *f); // 0x1001a2c0
float LOG_10084a90(unsigned char *node, int *min, int *max); // 0x10084a90

static __forceinline float ShmSample(int *p, s_ShmLayer *l)
{
    if (p[0] < l->m_min[0])
        return 0.0f;
    if (p[1] < l->m_min[1])
        return 0.0f;
    if (p[2] < l->m_min[2])
        return 0.0f;
    if (p[0] > l->m_max[0])
        return 0.0f;
    if (p[1] > l->m_max[1])
        return 0.0f;
    if (p[2] > l->m_max[2])
        return 0.0f;
    g_10372900 = p;
    return LOG_10084a90(l->m_28, l->m_min, l->m_max);
}

// FUNCTION: LOGS 0x100856e0
float LOG_100856e0(int *p, s_ShmLayer *l)
{
    return ShmSample(p, l);
}

static __forceinline s_ShmLayer *ShmFind(c_SHM *s, unsigned char id)
{
    for (unsigned int i = 0; i < s->m_nLayer; i++)
        if (s->m_layer[i].m_id == id)
            return &s->m_layer[i];
    return 0;
}

// STUB: LOGS 0x10085770 register allocation
float COM_SHM_IsLightActive(unsigned char id)
{
    c_SHM *s = g_10372928;
    if (!s)
        return 1.0f;
    s_ShmLayer *l = ShmFind(s, id);
    if (!l)
        return 1.0f;
    int p[3];
    float r;
    p[0] = s->m_ip[0];
    p[1] = s->m_ip[1];
    p[2] = s->m_ip[2];
    r = ShmSample(p, l) * s->m_w[0];
    p[0]++;
    r += ShmSample(p, l) * s->m_w[1];
    p[1]++;
    r += ShmSample(p, l) * s->m_w[2];
    p[2]++;
    r += ShmSample(p, l) * s->m_w[3];
    p[0] = s->m_ip[0];
    p[1] = s->m_ip[1];
    p[2] = s->m_ip[2];
    p[1]++;
    r += ShmSample(p, l) * s->m_w[4];
    p[2]++;
    r += LOG_100856e0(p, l) * s->m_w[5];
    p[0] = s->m_ip[0];
    p[1] = s->m_ip[1];
    p[2] = s->m_ip[2];
    p[2]++;
    r += LOG_100856e0(p, l) * s->m_w[6];
    p[0]++;
    r += LOG_100856e0(p, l) * s->m_w[7];
    return r;
}

// STUB: LOGS 0x10085b80 block layout of the error messages
void *COM_SHM_Load(char *path)
{
    char name[260];
    char msg[128];
    ulong magic, ver, size;
    COM_SHM_Release();
    int len = strlen(path);
    memcpy(name, path, len + 1);
    if (name[len - 1] != '\\') {
        name[len] = '\\';
        len++;
    }
    memcpy(name + len, "shadows.shm", 12);
    void *f = BF_FileOpen(name, 0x80000000, 0);
    if (!f)
        return 0;
    c_SHM *s = 0;
    BF_FileRead(f, &magic, 4);
    if (magic != 0x534d4853) {
        sprintf(msg, "Bad SHM file id: %s", name);
        MessageBoxA(g_1036f8a0->GetWindow(), msg, "Error", 0);
    } else {
        BF_FileRead(f, &ver, 4);
        if (ver != 2) {
            sprintf(msg, "Bad SHM file version: %s", name);
            MessageBoxA(g_1036f8a0->GetWindow(), msg, "Error", 0);
        } else {
            s = new c_SHM;
            BF_FileRead(f, &s->m_cell.x, 4);
            BF_FileRead(f, &s->m_cell.y, 4);
            BF_FileRead(f, &s->m_cell.z, 4);
            BF_FileRead(f, &s->m_org.x, 4);
            BF_FileRead(f, &s->m_org.y, 4);
            BF_FileRead(f, &s->m_org.z, 4);
            BF_FileRead(f, &s->m_0c.x, 4);
            BF_FileRead(f, &s->m_0c.y, 4);
            BF_FileRead(f, &s->m_0c.z, 4);
            BF_FileRead(f, &s->m_68, 4);
            BF_FileRead(f, &s->m_6c, 4);
            BF_FileRead(f, &s->m_70, 4);
            BF_FileRead(f, &s->m_nLayer, 4);
            s->m_layer = (s_ShmLayer *)HeapAlloc(g_110cb9f0, 0, s->m_nLayer * sizeof(s_ShmLayer));
            for (unsigned int i = 0; i < s->m_nLayer; i++) {
                BF_FileRead(f, &s->m_layer[i].m_id, 1);
                BF_FileRead(f, &s->m_layer[i].m_min[0], 4);
                BF_FileRead(f, &s->m_layer[i].m_min[1], 4);
                BF_FileRead(f, &s->m_layer[i].m_min[2], 4);
                BF_FileRead(f, &s->m_layer[i].m_max[0], 4);
                BF_FileRead(f, &s->m_layer[i].m_max[1], 4);
                BF_FileRead(f, &s->m_layer[i].m_max[2], 4);
                BF_FileRead(f, &size, 4);
                s->m_layer[i].m_nx = s->m_layer[i].m_max[0] - s->m_layer[i].m_min[0] + 1;
                s->m_layer[i].m_ny = s->m_layer[i].m_max[1] - s->m_layer[i].m_min[1] + 1;
                s->m_layer[i].m_nz = s->m_layer[i].m_max[2] - s->m_layer[i].m_min[2] + 1;
                s->m_layer[i].m_28 = (unsigned char *)HeapAlloc(g_110cb9f0, 0, size);
                BF_FileRead(f, s->m_layer[i].m_28, size);
            }
            s->m_scale.x = 1.0f / s->m_cell.x;
            s->m_scale.y = 1.0f / s->m_cell.y;
            s->m_scale.z = 1.0f / s->m_cell.z;
        }
    }
    BF_FileClose(f);
    g_10372928 = s;
    return s;
}

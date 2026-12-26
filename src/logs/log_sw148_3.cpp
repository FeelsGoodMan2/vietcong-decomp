// logs.dll: SKE_* animation stream files: loading and converting the old format.
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long ulong;

class c_Vector3 {
public:
    float x, y, z;
};

struct s_quat {
    float w, x, y, z;
};

struct s_ske_adata {
    ulong m_refs;               // +0x00
    ulong m_stride;             // +0x04
    float m_fps;                // +0x08
    ulong m_nFrames;            // +0x0c
    ulong m_nChan;              // +0x10
    ulong m_nBones;             // +0x14
    unsigned char *m_types;     // +0x18
    unsigned char *m_bones;     // +0x1c
    unsigned char *m_data;      // +0x20
};

class c_ske_stream {
public:
    s_ske_adata *m_a;           // +0x00
    int m_4;                    // +0x04

    int LoadEx(char *name, void *f); // 0x101078d0
    int Load(char *name); // 0x10107ae0
};

extern HANDLE g_110cb9f0;

__declspec(dllexport) void *BF_FileOpen(char *name, ulong mode);
__declspec(dllexport) ulong BF_FileRead(void *f, void *buf, ulong n);
__declspec(dllexport) void BF_FileClose(void *f);
__declspec(dllexport) unsigned __int64 BF_FileSeek(void *f, unsigned __int64 pos);
void LG(ulong lvl, char *fmt, ...); // 0x10138220
int LOG_1007c690(HANDLE h, void *p, ulong n); // 0x1007c690
void LOG_1008d2a0(c_Vector3 *v, s_quat *q); // 0x1008d2a0
int LOG_101074d0(char *name); // 0x101074d0

// the original has an ebp frame here
#pragma optimize("y", off)
// STUB: LOGS 0x101074d0 written from the disassembly
int LOG_101074d0(char *name)
{
    void *f = BF_FileOpen(name, 0x80000000);
    ulong size;
    BF_FileRead(f, &size, 4);
    BF_FileSeek(f, 0);
    char *buf = (char *)HeapAlloc(g_110cb9f0, 0, size);
    BF_FileRead(f, buf, size);
    BF_FileClose(f);
    SetFileAttributesA(name, 0x80);
    char bak[260];
    sprintf(bak, name);
    bak[strlen(name) - 1] = '!';
    MoveFileA(name, bak);
    if (*(int *)(buf + 4) == 0) {
        LG(1, "No complete skleleton stream, can't convert: %s", name);
        if (buf)
            HeapFree(g_110cb9f0, 0, buf);
        return 0;
    }
    *(int *)(buf + 0x12) = 0;
    *(int *)(buf + 0x16) = 0;
    *(int *)(buf + 0x1b) = 0;
    *(char **)(buf + 0x1f) = buf + *(int *)(buf + 0x1f);
    int n = (*(unsigned short *)(buf + 0x10) - 3) / 3;
    if (n != 20) {
        LG(1, "Bad channels nr can't convrt stream: %s", name);
        if (buf)
            HeapFree(g_110cb9f0, 0, buf);
        return 0;
    }
    HANDLE h = CreateFileA(name, 0x40000000, 3, 0, 2, 0x80, 0);
    if (h == INVALID_HANDLE_VALUE) {
        LG(1, "Can't create file: %s", name);
        if (buf)
            HeapFree(g_110cb9f0, 0, buf);
        return 0;
    }
    ulong v = 0xff475453;
    LOG_1007c690(h, &v, 4);
    v = 1;
    LOG_1007c690(h, &v, 4);
    LOG_1007c690(h, buf + 8, 4);
    LOG_1007c690(h, buf + 0xc, 4);
    LOG_1007c690(h, buf + 0x10, 4);
    LOG_1007c690(h, &n, 4);
    ulong ids[20] = { 0, 1, 2, 3, 4, 6, 7, 8, 9, 11, 12, 13, 14, 15, 17, 18, 19, 20, 22, 23 };
    ulong i;
    for (i = 0; i < (ulong)n; i++)
        LOG_1007c690(h, &ids[i], 1);
    v = 0;
    LOG_1007c690(h, &v, 1);
    v = 1;
    LOG_1007c690(h, &v, 1);
    v = 2;
    LOG_1007c690(h, &v, 1);
    for (i = 0; i < (ulong)n; i++) {
        v = 3;
        LOG_1007c690(h, &v, 1);
        v = 4;
        LOG_1007c690(h, &v, 1);
        v = 5;
        LOG_1007c690(h, &v, 1);
    }
    char *p = *(char **)(buf + 0x1f);
    for (ulong k = 0; k < *(ulong *)(buf + 0xc); k++) {
        for (ulong j = 0; j < (ulong)n; j++) {
            int step = j ? 0xc : 0x18;
            LOG_1007c690(h, p, step);
            p += step;
        }
    }
    CloseHandle(h);
    if (buf)
        HeapFree(g_110cb9f0, 0, buf);
    return 1;
}

#pragma optimize("", on)

// STUB: LOGS 0x10107ae0 written from the disassembly
int c_ske_stream::Load(char *name)
{
    void *f = BF_FileOpen(name, 0x80000000);
    ulong id;
    while (f) {
        BF_FileRead(f, &id, 4);
        if (id == 0x49475453)
            return LoadEx(name, f);
        if (id == 0xff475453)
            break;
        BF_FileClose(f);
        LG(1, "Converting stream file: %s", name);
        if (!LOG_101074d0(name))
            return 0;
        f = BF_FileOpen(name, 0x80000000);
    }
    if (!f)
        return 0;
    ulong ver;
    BF_FileRead(f, &ver, 4);
    if (ver > 1) {
        LG(1, "Bad file version: %s", name);
        return 0;
    }
    ulong fps, nFrames, nChan, nBones;
    BF_FileRead(f, &fps, 4);
    BF_FileRead(f, &nFrames, 4);
    BF_FileRead(f, &nChan, 4);
    BF_FileRead(f, &nBones, 4);
    ulong size = (nFrames * 4 + 1) * nChan + nBones;
    unsigned char *buf = (unsigned char *)HeapAlloc(g_110cb9f0, 0, size);
    BF_FileRead(f, buf, size);
    BF_FileClose(f);
    unsigned char *types = buf + nBones;
    float *src = (float *)(types + nChan);
    ulong frameSize = 0, nTypes = 0, nQuat = 0;
    ulong i;
    for (i = 0; i < nChan; i += 3) {
        switch (types[i]) {
        case 0:
        case 1:
        case 2:
            frameSize += 12;
            nTypes += 3;
            break;
        case 3:
        case 4:
        case 5:
            nTypes++;
            frameSize += 16;
            nQuat++;
            break;
        }
    }
    m_a = (s_ske_adata *)HeapAlloc(g_110cb9f0, 0, frameSize * nFrames + nTypes + nBones + sizeof(s_ske_adata));
    m_a->m_fps = *(float *)&fps;
    m_a->m_nFrames = nFrames;
    m_a->m_stride = (nQuat * 3 + nTypes) * 4;
    m_a->m_nChan = nTypes;
    m_a->m_refs = 0;
    m_a->m_types = (unsigned char *)(m_a + 1);
    m_a->m_bones = m_a->m_types + nTypes;
    m_a->m_data = m_a->m_bones + nBones;
    float *d = (float *)m_a->m_data;
    m_a->m_nBones = nBones;
    memcpy(m_a->m_bones, buf, nTypes);       // the original copies the type count here
    for (ulong k = 0; k < nFrames; k++) {
        ulong t = 0;
        for (i = 0; i < nChan; i += 3) {
            switch (types[i]) {
            case 0:
            case 1:
            case 2:
                if (k == 0) {
                    m_a->m_types[t++] = 0;
                    m_a->m_types[t++] = 1;
                    m_a->m_types[t++] = 2;
                }
                *(c_Vector3 *)d = *(c_Vector3 *)src;
                d += 3;
                break;
            case 3:
            case 4:
            case 5:
                if (k == 0)
                    m_a->m_types[t++] = 6;
                LOG_1008d2a0((c_Vector3 *)src, (s_quat *)d);
                d += 4;
                break;
            }
            src += 3;
        }
    }
    if (buf)
        HeapFree(g_110cb9f0, 0, buf);
    m_4++;
    return 1;
}

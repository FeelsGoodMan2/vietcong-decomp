// logs.dll: SNDS environment file loading and EAX detection.
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include <string.h>

typedef unsigned long ulong;

struct s_WTab;
struct s_SNDbuf;

struct s_SNDS_BufferFormat {
    ulong m_chans;              // +0x00
    ulong m_rate;               // +0x04
    ulong m_bits;               // +0x08
};

struct s_SNDenvHead {
    ulong m_magic;              // +0x00  '(O) '
    ulong m_pos;                // +0x04
    ulong m_count;              // +0x08
};

struct s_SNDenv {               // 0x48 bytes
    int m_00;
    ulong m_id;                 // +0x04
    int _08[15];
    void *m_data;               // +0x44  size in the file
};

extern HANDLE g_110cb9f0;
extern s_WTab *g_10ff876c;
extern struct s_SNDS_InitData g_10ff8180;
#define g_10ff818c (*(int *)((char *)&g_10ff8180 + 0xc))
extern s_SNDbuf g_10ff89d0;
extern struct s_SNDbuf g_10ff89d0;
#define g_10ff89e4 (*(IKsPropertySet **)((char *)&g_10ff89d0 + 0x14))
extern const GUID g_10160fd0;

void *BF_FileOpen(char *name, ulong mode); // 0x1001a0f0
void BF_FileClose(void *f); // 0x1001a2c0
unsigned __int64 BF_FileSeek(void *f, unsigned __int64 pos); // 0x1001a480
ulong BF_FileRead(void *f, void *buf, ulong n); // 0x1001a7a0
int LOG_101138c0(ulong id); // 0x101138c0
int LOG_10114500(s_SNDbuf *b, int *fmt, ulong size, int a, ulong fl, int c, ulong snd); // 0x10114500
int LOG_10130570(HANDLE f); // 0x10130570
void LOG_10130630(void *p); // 0x10130630
void LOG_10130670(void *p, ulong n); // 0x10130670
int LOG_10130d50(s_WTab *t, ulong id, void *obj, ulong timeout); // 0x10130d50
int LOG_10130dd0(s_WTab *t, int id, int obj); // 0x10130dd0
#define LOG_10130dd0(t, id, obj) LOG_10130dd0(t, (int)(id), (int)(obj))
ulong LOG_10130e30(s_WTab *t, ulong id); // 0x10130e30
ulong LOG_10130ed0(s_WTab *t, ulong **ids, ulong *n); // 0x10130ed0

static __forceinline void ENV_Free(s_SNDenv *e)
{
    if (e)
        HeapFree(g_110cb9f0, 0, e);
}

static __forceinline void ENV_FreeData(s_SNDenv *e)
{
    if (e->m_data) {
        HeapFree(g_110cb9f0, 0, e->m_data);
        e->m_data = 0;
    }
}

// FUNCTION: LOGS 0x10111490
int LOG_10111490(char *name)
{
    void *f = BF_FileOpen(name, 0x80000000);
    if (!f)
        return 0;
    s_SNDenvHead head;
    if (BF_FileRead(f, &head, sizeof(head)) != sizeof(head) || head.m_magic != 0x20294f28) {
        LOG_10130570(f);
        return 0;
    }
    BF_FileSeek(f, head.m_pos);
    ulong i;
    ulong size;
    for (i = 0; i < head.m_count; i++) {
        s_SNDenv *e = (s_SNDenv *)HeapAlloc(g_110cb9f0, 0, sizeof(s_SNDenv));
        size = BF_FileRead(f, e, sizeof(s_SNDenv));
        if (size < sizeof(s_SNDenv))
            goto fail;
        size = (ulong)e->m_data;
        e->m_data = HeapAlloc(g_110cb9f0, 0, size);
        if (BF_FileRead(f, e->m_data, size) != size) {
            if (e->m_data) {
                HeapFree(g_110cb9f0, 0, e->m_data);
                e->m_data = 0;
            }
            goto fail;
        }
        s_SNDenv *old;
        if (!LOG_10130dd0(g_10ff876c, e->m_id, &old)) {
            if (old->m_data) {
                HeapFree(g_110cb9f0, 0, old->m_data);
                old->m_data = 0;
            }
            *old = *e;
            ENV_Free(e);
            LOG_10130e30(g_10ff876c, old->m_id);
        } else if (LOG_10130d50(g_10ff876c, e->m_id, e, 0xffffffff)) {
            if (e->m_data) {
                HeapFree(g_110cb9f0, 0, e->m_data);
                e->m_data = 0;
            }
            goto fail;
        }
        continue;
    fail:
        ENV_Free(e);
        ulong *ids;
        if (!LOG_10130ed0(g_10ff876c, &ids, &size) && size) {
            for (ulong k = 0; k < size; k++)
                LOG_10130e30(g_10ff876c, ids[k]);
            LOG_10130630(ids);
        }
        BF_FileClose(f);
        return 0;
    }
    BF_FileClose(f);
    return 1;
}

static __forceinline int EAX_Query(ulong id)
{
    ulong v = 0;
    if (g_10ff89e4->QuerySupport(g_10160fd0, id, &v) < 0)
        return 0;
    if ((v | 1) && (v | 2))
        return 1;
    return 0;
}

// FUNCTION: LOGS 0x10115240
int LOG_10115240(s_SNDS_BufferFormat *fmt, int env)
{
    if (g_10ff818c || !env)
        return 0;
    WAVEFORMATEX wf;
    LOG_10130670(&wf, 0x14);
    wf.wFormatTag = 1;
    wf.wBitsPerSample = (WORD)fmt->m_bits;
    wf.nSamplesPerSec = fmt->m_rate;
    wf.nChannels = 1;
    wf.nBlockAlign = wf.wBitsPerSample >> 3;
    wf.nAvgBytesPerSec = wf.nBlockAlign * wf.nSamplesPerSec;
    if (LOG_10114500(&g_10ff89d0, (int *)&wf, 0x100, 1, 1, 0, 0) && env != 1 && EAX_Query(0) && EAX_Query(1) && EAX_Query(2) && EAX_Query(3) && EAX_Query(4) && EAX_Query(5) && EAX_Query(6) && EAX_Query(7) && EAX_Query(8) && EAX_Query(9) && EAX_Query(10) && EAX_Query(11) && EAX_Query(12) && LOG_101138c0(13) && LOG_101138c0(14) && LOG_101138c0(15))
        return 2;
    return 0;
}

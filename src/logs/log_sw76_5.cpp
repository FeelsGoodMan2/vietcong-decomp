// logs.dll: UTXT_* text file reader.
#include <windows.h>
#include <string.h>
#include <stdlib.h>

typedef unsigned long ulong;

extern HANDLE g_110cb9f0;
extern ulong g_10ff9800[60000];
extern unsigned short *g_11034180;
extern unsigned short *g_11034184[60000];
extern int g_1106eb08;

unsigned long UNI_AnsiToUniSize(char *a, unsigned short *u); // 0x1013cc10
unsigned short *UNI_AnsiToUniBuf(char *a, unsigned long i); // 0x1013cc50
void LG(unsigned long level, char *fmt, ...); // 0x10138220
void *BF_FileOpen(char *name, unsigned long mode); // 0x1001a0f0
void BF_FileClose(void *f); // 0x1001a2c0
unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0
ulong LOG_10126ed0(unsigned short *buf, ulong pos, ulong len, unsigned short *tok); // 0x10126ed0

static __forceinline void StoreText(int id, unsigned short *text)
{
    int len = wcslen(text) + 1;
    text[len - 1] = 0;
    g_11034184[id] = g_11034180 + g_1106eb08;
    g_1106eb08 += len;
    memcpy(g_11034184[id], text, len * 2);
}

// STUB: LOGS 0x101273f0 register and slot choice (pos/len kept in other places); logic emutest OK with CRT wrappers
void LOG_101273f0(char *name, char *lang, unsigned char *load, unsigned char *mark)
{
    unsigned short tag[32];
    unsigned short sep[2];
    UNI_AnsiToUniSize(lang, tag);
    sep[0] = 0x20;
    sep[1] = 0;
    LG(3, "UTXT_Init_ReadFile: %s", name);
    void *f = BF_FileOpen(name, 0);
    ulong size = (ulong)BF_FileSize(f);
    if (!size) {
        BF_FileClose(f);
        return;
    }
    unsigned short *buf = (unsigned short *)HeapAlloc(g_110cb9f0, 0, size + 0x14);
    unsigned short *tok = (unsigned short *)HeapAlloc(g_110cb9f0, 0, size + 2);
    unsigned short *text = (unsigned short *)HeapAlloc(g_110cb9f0, 0, size + 2);
    BF_FileRead(f, buf, size);
    BF_FileClose(f);
    ulong n = size >> 1;
    buf[n] = 0xd;
    wcscpy(buf + n + 1, UNI_AnsiToUniBuf("#xxx\n", 0));
    n += 5;
    buf[n] = 0xd;
    int id = 0;
    int have = 0;
    text[0] = 0;
    for (ulong pos = 1; pos < n;) {
        pos = LOG_10126ed0(buf, pos, n, tok);
        if (tok[0] == 0x23) {
            if (tok[1] >= 0x30 && tok[1] <= 0x39) {
                if (have) {
                    if (mark)
                        mark[id] = 1;
                    else if (!load || load[id])
                        StoreText(id, text);
                    text[0] = 0;
                }
                for (unsigned short *p = tok; *p; p++)
                    p[0] = p[1];
                id = wcstoul(tok, 0, 10);
                if ((unsigned int)id >= 60000) {
                    if (!mark)
                        LG(1, "text nr out of range: %d (0..%d)", id, 60000);
                    id = 59999;
                }
                if (!mark && g_11034184[id])
                    LG(2, "Text item #%d redefined (%s)", id, tok);
                have = 0;
            } else if (!wcscmp(tok, UNI_AnsiToUniBuf("#sayto", 0))) {
                if (!mark)
                    g_10ff9800[id] = 0xff000000;
                pos = LOG_10126ed0(buf, pos, n, tok);
                if (!mark)
                    g_10ff9800[id] += wcstoul(tok, 0, 10) << 16;
                pos = LOG_10126ed0(buf, pos, n, tok);
                if (!mark)
                    g_10ff9800[id] += wcstoul(tok, 0, 10) << 8;
                pos = LOG_10126ed0(buf, pos, n, tok);
                if (!mark)
                    g_10ff9800[id] += wcstoul(tok, 0, 10);
            } else if (!wcscmp(tok, tag)) {
                have = 1;
            } else if (have) {
                if (mark)
                    mark[id] = 1;
                else if (!load || load[id])
                    StoreText(id, text);
                text[0] = 0;
                have = 0;
            }
        } else if (have) {
            if (text[0])
                wcscat(text, sep);
            wcscat(text, tok);
        }
    }
    if (text)
        HeapFree(g_110cb9f0, 0, text);
    if (buf)
        HeapFree(g_110cb9f0, 0, buf);
    if (tok)
        HeapFree(g_110cb9f0, 0, tok);
}

// logs.dll: UTXT_* text file reader, ANSI files.
#include <windows.h>
#include <string.h>
#include <stdlib.h>

typedef unsigned long ulong;

extern HANDLE g_110cb9f0;
extern ulong g_10ff9800[60000];
extern unsigned short *g_11034180;
extern unsigned short *g_11034184[60000];
extern int g_1106eb08;

unsigned short *UNI_AnsiToUni(char *a, unsigned short *u); // 0x1013cb50
void LG(unsigned long level, char *fmt, ...); // 0x10138220
void *BF_FileOpen(char *name, unsigned long mode); // 0x1001a0f0
void BF_FileClose(void *f); // 0x1001a2c0
unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0
ulong LOG_10126e60(char *buf, ulong pos, ulong len, char *tok); // 0x10126e60

static __forceinline void StoreText(ulong id, char *text)
{
    int len = strlen(text) + 1;
    text[len - 1] = 0;
    unsigned short *d = g_11034180 + g_1106eb08;
    g_11034184[id] = d;
    g_1106eb08 += len;
    UNI_AnsiToUni(text, d);
}

// STUB: LOGS 0x10126f60 register choice for pos/have/id and loop entry test; emutest weak, reread
void LOG_10126f60(char *name, char *lang, unsigned char *load, unsigned char *mark)
{
    LG(3, "UTXT_Init_ReadFile: %s", name);
    void *f = BF_FileOpen(name, 0);
    ulong size = (ulong)BF_FileSize(f);
    if (!size) {
        BF_FileClose(f);
        return;
    }
    char *buf = (char *)HeapAlloc(g_110cb9f0, 0, size + 0xa);
    char *tok = (char *)HeapAlloc(g_110cb9f0, 0, size + 1);
    char *text = (char *)HeapAlloc(g_110cb9f0, 0, size + 1);
    BF_FileRead(f, buf, size);
    BF_FileClose(f);
    buf[size] = 0xd;
    strcpy(buf + size + 1, "#xxx\n");
    ulong n = size + 5;
    buf[n] = 0xd;
    int have = 0;
    ulong id = 0;
    text[0] = 0;
    for (ulong pos = 0; pos < n;) {
        pos = LOG_10126e60(buf, pos, n, tok);
        if (tok[0] == '#') {
            if (tok[1] >= '0' && tok[1] <= '9') {
                if (have) {
                    if (mark)
                        mark[id] = 1;
                    else if (!load || load[id])
                        StoreText(id, text);
                    text[0] = 0;
                }
                for (char *p = tok; *p; p++)
                    p[0] = p[1];
                id = atoi(tok);
                if (id >= 60000 || (id >= 10000 && id < 50000)) {
                    if (!mark)
                        LG(1, "text nr out of range: %d (0..9999,50000..%d)", id, 59999);
                    id = 59999;
                }
                if (!mark && g_11034184[id])
                    LG(2, "Text item #%d redefined (%s)", id, tok);
                have = 0;
            } else if (!strcmp(tok, "#sayto")) {
                if (!mark)
                    g_10ff9800[id] = 0xff000000;
                pos = LOG_10126e60(buf, pos, n, tok);
                if (!mark)
                    g_10ff9800[id] += atoi(tok) << 16;
                pos = LOG_10126e60(buf, pos, n, tok);
                if (!mark)
                    g_10ff9800[id] += atoi(tok) << 8;
                pos = LOG_10126e60(buf, pos, n, tok);
                if (!mark)
                    g_10ff9800[id] += atoi(tok);
            } else if (!strcmp(tok, lang)) {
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
                strcat(text, " ");
            strcat(text, tok);
        }
    }
    if (text)
        HeapFree(g_110cb9f0, 0, text);
    if (buf)
        HeapFree(g_110cb9f0, 0, buf);
    if (tok)
        HeapFree(g_110cb9f0, 0, tok);
}

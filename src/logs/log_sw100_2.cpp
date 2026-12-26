// logs.dll: unhandled exception filter: appends a crash report (variables, checksums, stack) to pt_excp.txt.
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long ulong;

class c_RenDev {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual int V58();          // +0x58
};

extern c_RenDev *g_1036f8a0;
extern HANDLE g_110cb9f0;
extern HANDLE g_110cbaf4;
extern unsigned long g_110cbb6c[10];
extern int g_110ce80c;
extern char g_110ce810[6][1024];

void COM_message(char *fmt, ...); // 0x101383a0
void LOG_10139e30(void *f, char *fmt, ...); // 0x10139e30
void LOG_1013b3a0(struct _EXCEPTION_POINTERS *ep, char *name); // 0x1013b3a0

static inline int LOG_NoFile()
{
    return g_110cbaf4 == INVALID_HANDLE_VALUE;
}

static inline void LOG_NewLine(HANDLE h)
{
    char crlf[2];
    crlf[0] = '\r';
    crlf[1] = '\n';
    DWORD n = 0;
    WriteFile(h, crlf, 2, &n, 0);
}

static inline void LOG_WriteLine(char *s)
{
    if (!LOG_NoFile()) {
        DWORD n = 0;
        WriteFile(g_110cbaf4, s, strlen(s), &n, 0);
        LOG_NewLine(g_110cbaf4);
    }
}

// STUB: LOGS 0x1013b990 frame slot order of the locals
long __stdcall LOG_1013b990(struct _EXCEPTION_POINTERS *p)
{
    char *name;
    DWORD size;
    char comp[256];
    char user[256];
    SYSTEMTIME st;
    char text[1024];
    char path[260];
    FILE *f;
    unsigned int i;
    unsigned int sum[6];
    unsigned int sum4[6];

    SetUnhandledExceptionFilter(0);
    size = 0xff;
    GetComputerNameA(comp, &size);
    size = 0xff;
    GetUserNameA(user, &size);
    GetLocalTime(&st);

    switch (p->ExceptionRecord->ExceptionCode) {
    case EXCEPTION_BREAKPOINT: name = "EXCEPTION_BREAKPOINT"; break;
    case EXCEPTION_DATATYPE_MISALIGNMENT: name = "EXCEPTION_DATATYPE_MISALIGNMENT"; break;
    case EXCEPTION_SINGLE_STEP: name = "EXCEPTION_SINGLE_STEP"; break;
    case EXCEPTION_IN_PAGE_ERROR: name = "EXCEPTION_IN_PAGE_ERROR"; break;
    case EXCEPTION_ACCESS_VIOLATION: name = "EXCEPTION_ACCESS_VIOLATION"; break;
    case EXCEPTION_ILLEGAL_INSTRUCTION: name = "EXCEPTION_ILLEGAL_INSTRUCTION"; break;
    case EXCEPTION_ARRAY_BOUNDS_EXCEEDED: name = "EXCEPTION_ARRAY_BOUNDS_EXCEEDED"; break;
    case EXCEPTION_FLT_DENORMAL_OPERAND: name = "EXCEPTION_FLT_DENORMAL_OPERAND"; break;
    case EXCEPTION_INVALID_DISPOSITION: name = "EXCEPTION_INVALID_DISPOSITION"; break;
    case EXCEPTION_NONCONTINUABLE_EXCEPTION: name = "EXCEPTION_NONCONTINUABLE_EXCEPTION"; break;
    case EXCEPTION_FLT_DIVIDE_BY_ZERO: name = "EXCEPTION_FLT_DIVIDE_BY_ZERO"; break;
    case EXCEPTION_FLT_INEXACT_RESULT: name = "EXCEPTION_FLT_INEXACT_RESULT"; break;
    case EXCEPTION_FLT_INVALID_OPERATION: name = "EXCEPTION_FLT_INVALID_OPERATION"; break;
    case EXCEPTION_FLT_OVERFLOW: name = "EXCEPTION_FLT_OVERFLOW"; break;
    case EXCEPTION_FLT_STACK_CHECK: name = "EXCEPTION_FLT_STACK_CHECK"; break;
    case EXCEPTION_FLT_UNDERFLOW: name = "EXCEPTION_FLT_UNDERFLOW"; break;
    case EXCEPTION_INT_DIVIDE_BY_ZERO: name = "EXCEPTION_INT_DIVIDE_BY_ZERO"; break;
    case EXCEPTION_INT_OVERFLOW: name = "EXCEPTION_INT_OVERFLOW"; break;
    case EXCEPTION_PRIV_INSTRUCTION: name = "EXCEPTION_PRIV_INSTRUCTION"; break;
    case EXCEPTION_STACK_OVERFLOW: name = "EXCEPTION_STACK_OVERFLOW"; break;
    default: name = "Unrecognized exception code"; break;
    }

    sprintf(text,
            "Ptero-Engine-II Exception\nCode: %s\nDate: %02d-%02d-%d\nTime: %02d:%02d:%02d\n"
            "Computer/User: %s / %s\nMP version: %d\nTicks: %d\nexcp_vars:\n",
            name, st.wMonth, st.wDay, st.wYear, st.wHour, st.wMinute, st.wSecond, comp, user, g_110ce80c,
            timeGetTime());

    for (i = 0; i < 10; i++) {
        sprintf(path, "%d [%8.8f]\n", g_110cbb6c[i], *(float *)&g_110cbb6c[i]);
        strcat(text, path);
    }

    strcpy(path, "pt_excp.txt");
    SetFileAttributesA(path, FILE_ATTRIBUTE_NORMAL);
    f = fopen(path, "a+t");
    fseek(f, 0, SEEK_END);
    if (f) {
        fprintf(f, "\n\n\n==========================================================\n");
        fprintf(f, text);
        fprintf(f, "\nCOM_EXCP_txt:\n");
        for (i = 0; i < 6; i++)
            fprintf(f, "%d) %s\n", i, g_110ce810[i]);
        fprintf(f, "\n\n");
        fclose(f);
    }
    LOG_1013b3a0(p, path);

    unsigned char *buf = (unsigned char *)HeapAlloc(g_110cb9f0, 0, 5000000);
    for (i = 0; i < 6; i++) {
        memset(buf, 0, 5000000);
        switch (i) {
        case 0: f = fopen("vietcong.exe", "rb"); break;
        case 1: f = fopen("vcded.exe", "rb"); break;
        case 2: f = fopen("game.dll", "rb"); break;
        case 3: f = fopen("logs.dll", "rb"); break;
        case 4: f = fopen("pd3d8.dll", "rb"); break;
        case 5: f = fopen("pdcs.dll", "rb"); break;
        }
        sum[i] = 0;
        sum4[i] = 0;
        if (f) {
            size = fread(buf, 1, 5000000, f);
            unsigned int k;
            for (k = 0; k < size; k++)
                sum[i] += buf[k];
            size >>= 2;
            for (k = 0; k < size; k++)
                sum4[i] += ((unsigned int *)buf)[k];
            fclose(f);
        }
    }

    f = fopen(path, "a+t");
    fseek(f, 0, SEEK_END);
    for (i = 0; i < 6; i++)
        fprintf(f, "c%d : %08x - %08x\n", i, sum[i], sum4[i]);
    fprintf(f, "\n\n\n\n");
    if (buf)
        HeapFree(g_110cb9f0, 0, buf);

    if (!g_1036f8a0 || g_1036f8a0->V58())
        COM_message(text);

    if (p && p->ContextRecord) {
        HANDLE h = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING,
                               FILE_ATTRIBUTE_NORMAL, 0);
        if (h == INVALID_HANDLE_VALUE) {
            h = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, CREATE_ALWAYS,
                            FILE_ATTRIBUTE_NORMAL, 0);
        } else {
            LONG high = 0;
            SetFilePointer(h, 0, &high, FILE_END);
            LOG_NewLine(h);
            LOG_NewLine(h);
        }
        g_110cbaf4 = h;
        if (!LOG_NoFile()) {
            LOG_WriteLine("\n************************************ Stack ************************************");

            float *esp = (float *)p->ContextRecord->Esp;
            for (i = 0; i < 0x20; i++) {
                float v;
                int ok;
                __try {
                    v = *esp;
                    ok = 1;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    ok = 0;
                }
                if (ok)
                    LOG_10139e30(0, "ESP+%02d  %08X  %4.4f", i, *(int *)&v, v);
                else
                    LOG_10139e30(0, "ESP+%02d  ........  ?.?", i);
                esp++;
            }

            LOG_WriteLine("********************************** End Stack **********************************");
            CloseHandle(g_110cbaf4);
        }
    }
    return 1;
}

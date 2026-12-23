// logs.dll: map file search, network error names, script editor title and viewer centering.
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long ulong;
typedef unsigned int uint;

extern char g_110ce6ec[260];

int LOG_1013a1a0(char *path, int a, int b, int c); // 0x1013a1a0

// STUB: LOGS 0x1013a630 stack order of the three buffers
int LOG_1013a630(char *name, int a2, int a3, int a4, int a5)
{
    WIN32_FIND_DATAA data;
    char path[0x104];
    char mask[0x104];
    HANDLE h;
    int r;
    strcpy(mask, g_110ce6ec);
    strcat(mask, "\\*.map");
    if (!name) {
        h = FindFirstFileA(mask, &data);
        r = 0;
        if (h == INVALID_HANDLE_VALUE)
            return r;
        sprintf(path, "%s\\%s", g_110ce6ec, data.cFileName);
    } else {
        strcpy(path, name);
    }
    for (;;) {
        if (LOG_1013a1a0(path, a3, a4, a5)) {
            r = 1;
            break;
        }
        if (name)
            return 0;
        if (!FindNextFileA(h, &data))
            break;
        sprintf(path, "%s\\%s", g_110ce6ec, data.cFileName);
    }
    FindClose(h);
    return r;
}

// FUNCTION: LOGS 0x10098f70
char *NET_ErrorName(uint r)
{
    switch (r) {
    case 0: return "operation successfully completed";
    case 6: return "low memory";
    case 8: return "low resources";
    case 9: return "mot initialized";
    case 3: return "invalid handle";
    case 4: return "initialization failed";
    case 5: return "wrong parameter on input";
    case 10: return "buffer too small to fit the data";
    case 2: return "operatrion timeouted";
    case 1: return "item/object already exists";
    case 7: return "this operation is not supported on current configuration";
    case 0x101: return "unknown network provider";
    case 0x102: return "initialization of network provider failed";
    case 0x105: return "not found";
    case 0x109: return "already released";
    case 0x10a: return "the connection is in closing mode";
    case 0x10b: return "no more data";
    case 0x110: return "access denied";
    case 0x113: return "create client ??";
    case 0x114: return "game with this handle doesn't exists";
    case 0x115: return "client with this handle doesn't exists";
    case 0x117: return "invalid data";
    case 0x118: return "game/group is full";
    case 0x119: return "unexpected error returned by third-party hardware layer";
    case 0x11a: return "connection lost";
    }
    return "can't specify reason of this error";
}

struct SDB_LIST {
    int M_1012b980(char *out); // 0x1012b980
    int M_1012bd50(); // 0x1012bd50
    int M_1012bd90(); // 0x1012bd90
    int M_1012c720(); // 0x1012c720
};

extern SDB_LIST g_1106f940;
extern char g_1024139c[];

void COM_TXT_ReleativeToDir(char *s, char *dir);

// FUNCTION: LOGS 0x1001e760
void LOG_1001e760(HWND wnd)
{
    char buf[500];
    char dir[0x108];
    if (!g_1106f940.M_1012bd50()) {
        sprintf(buf, "Editor-[%d]-{edit}-{", SendDlgItemMessageA(wnd, 0x3e9, 0x19f, 0, 0) + 1);
    } else if (g_1106f940.M_1012bd90() == 1) {
        int line = g_1106f940.M_1012c720();
        sprintf(buf, "Editor-[%d]-{break[%d]}-{", SendDlgItemMessageA(wnd, 0x3e9, 0x19f, 0, 0) + 1, line);
    } else {
        sprintf(buf, "Editor-[%d]-{break[-]}-{", SendDlgItemMessageA(wnd, 0x3e9, 0x19f, 0, 0) + 1);
    }
    GetCurrentDirectoryA(0x104, dir);
    _strlwr(dir);
    g_1106f940.M_1012b980(g_1024139c);
    COM_TXT_ReleativeToDir(g_1024139c, dir);
    strcat(buf, g_1024139c);
    strcat(buf, "}");
    SetWindowTextA(wnd, buf);
}

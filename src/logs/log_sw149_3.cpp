// logs.dll: SCR_CompileScript runs the external script compiler scmp.exe. See log_sw31_3.cpp.
#include <windows.h>
#include <stdio.h>
#include <string.h>

extern char g_1106ec80[260];    // quoted path
extern char g_1106ed84[3001];   // text of the last error

void COM_message(char *fmt, ...); // 0x101383a0
int BF_FileExist(char *name); // 0x1001c750
FILE *LOG_101298f0(char *path, char *mode); // 0x101298f0

// inline copy of LOG_101298f0
static __forceinline FILE *SCR_Open(char *path, char *mode)
{
    char cwd[260];
    char full[260];
    char name[100];
    char *part;
    GetCurrentDirectory(260, cwd);
    GetFullPathName(path, 260, full, &part);
    strcpy(name, part);
    if (part > full)
        part[-1] = 0;
    SetCurrentDirectory(full);
    FILE *f = fopen(name, mode);
    SetCurrentDirectory(cwd);
    return f;
}

// The text of an error file, or the argument itself when there is no such file. The original opens the file
// inline in the first half of the function and by a call later on.
static __forceinline char *SCR_ErrorI(char *name)
{
    if (!name)
        return 0;
    FILE *f = SCR_Open(name, "r");
    if (!f) {
        strcpy(g_1106ed84, name);
        return g_1106ed84;
    }
    g_1106ed84[fread(g_1106ed84, 1, 3000, f)] = 0;
    fclose(f);
    return g_1106ed84;
}

static __forceinline char *SCR_Error(char *name)
{
    if (!name)
        return 0;
    FILE *f = LOG_101298f0(name, "r");
    if (!f)
        strcpy(g_1106ed84, name);
    else {
        g_1106ed84[fread(g_1106ed84, 1, 3000, f)] = 0;
        fclose(f);
    }
    return g_1106ed84;
}

static __forceinline char *SCR_ErrorR(char *name)
{
    if (!name)
        return 0;
    FILE *f = LOG_101298f0(name, "r");
    if (!f)
        return strcpy(g_1106ed84, name);
    int n = fread(g_1106ed84, 1, 3000, f);
    g_1106ed84[n] = 0;
    fclose(f);
    return g_1106ed84;
}

static __forceinline void SCR_Quote(char *s)
{
    sprintf(g_1106ec80, "\"%s\"", s);
    strcpy(s, g_1106ec80);
}

// STUB: LOGS 0x10129d20 logic complete; tail merging of the last three error returns
char *SCR_CompileScript(const char *dir, const char *src, const char *out, const char *opt, const char *hdr)
{
    char exe[260];
    char sSrc[260];
    char sOut[260];
    char sHdr[260];
    char syn[260];
    char *part;
    FILE *f;

    if (!dir) {
        GetWindowsDirectory(exe, 260);
        strcat(exe, "\\scmp.ini");
        f = SCR_Open(exe, "r");
        if (!f)
            return SCR_ErrorI("SCR_CompileScript(): error: script compiler not installed.");
        if (!fgets(exe, 260, f)) {
            fclose(f);
            return SCR_ErrorI("SCR_CompileScript(): error: script compiler .INI file is not correct. Please install compiler again.");
        }
        fclose(f);
        f = SCR_Open(exe, "r");
        if (!f)
            return SCR_ErrorI("SCR_CompileScript(): error: script compiler .INI file is not correct. Please install compiler again.");
        fclose(f);
    } else {
        char *p = (char *)dir;
        while (*p && (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r'))
            p++;
        if (!*p)
            return SCR_ErrorI("compiler file 'scmp.exe' not found.");
        GetFullPathName(dir, 260, exe, &p);
        if (!p)
            strcat(exe, "scmp.exe");
        else if (strcmp(p, "scmp.exe"))
            strcat(exe, "\\scmp.exe");
    }
    SCR_Quote(exe);
    GetFullPathName(src, 260, sSrc, &part);
    SCR_Quote(sSrc);
    GetFullPathName(out, 260, sOut, &part);
    SCR_Quote(sOut);
    part++;
    if (!hdr) {
        // header next to the compiler: its directory and the output name with .h
        GetFullPathName(exe + 1, 260, g_1106ec80, &part);
        int i;
        for (i = 0; &g_1106ec80[i] != part; i++)
            sHdr[i] = g_1106ec80[i];
        GetFullPathName(sOut + 1, 260, g_1106ec80, &part);
        i++;
        while (*part && *part != '.') {
            sHdr[i - 1] = *part++;
            i++;
        }
        sHdr[i - 1] = 0;
        strcat(sHdr, ".h");
    } else {
        GetFullPathName(hdr, 260, sHdr, &part);
    }
    SCR_Quote(sHdr);

    char *cmd = new char[1300];
    if (!cmd)
        return SCR_ErrorI("SCR_CompileScript(): error: out of memory.");
    cmd[0] = 0;
    strcat(cmd, exe);
    strcat(cmd, " ");
    strcat(cmd, sSrc);
    strcat(cmd, " ");
    strcat(cmd, sOut);
    strcat(cmd, " ");
    strcat(cmd, sHdr);
    opt = "dbg";
    if (opt) {
        strcat(cmd, " \"");
        strcat(cmd, opt);
        strcat(cmd, "\"");
    }

    GetFullPathName(exe + 1, 260, syn, &part);
    *part = 0;
    strcat(syn, "vm.syn");
    while (BF_FileExist(syn))
        DeleteFile(syn);
    if (WinExec(cmd, SW_SHOW) <= 31) {
        COM_message("my_exec() failed");
        return SCR_Error("script compiler file 'scmp.exe' not found.");
    }
    while (!BF_FileExist("dev\\compiler\\vm.syn"))
        Sleep(1);
    while (!DeleteFile(syn))
        Sleep(1);

    GetFullPathName(exe + 1, 260, cmd, &part);
    part[-1] = 0;
    strcpy(exe, cmd);
    strcat(exe, "\\spp.err");
    f = SCR_Open(exe, "r");
    if (f) {
        fclose(f);
        return SCR_ErrorR(exe);
    }
    strcpy(exe, cmd);
    strcat(exe, "\\scc.err");
    f = SCR_Open(exe, "r");
    if (f) {
        fclose(f);
        return SCR_ErrorR(exe);
    }
    strcpy(exe, cmd);
    strcat(exe, "\\sasm.err");
    f = SCR_Open(exe, "r");
    if (f) {
        fclose(f);
        return SCR_Error(exe);
    }
    delete cmd;
    return 0;
}

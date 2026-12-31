// Swarm worker 81: texture optimization tool.
#include <windows.h>
#include <io.h>
#include <stdio.h>
#include <string.h>

struct s_BF_FindFile { int _00[4]; };
__declspec(dllimport) char *BF_FindFirstFile(char *name, int a, s_BF_FindFile *f);
__declspec(dllimport) char *BF_FindNextFile(s_BF_FindFile *f);
__declspec(dllimport) void COM_TXT_leave_filename(char *s);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *s);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) int COM_TXT_strings_same_len(char *a, char *b, unsigned long n);
__declspec(dllimport) void COM_INFW_Create();
__declspec(dllimport) void COM_INFW_SetText(char *fmt, ...);
__declspec(dllimport) void COM_INFW_Release();

class c_GAM_drv7 {
public:
#define V8(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); \
    virtual void a##4(); virtual void a##5(); virtual void a##6(); virtual void a##7();
#define V32(a) V8(a##a) V8(a##b) V8(a##c) V8(a##d)
    V32(p) V32(q) V32(r)
    virtual void s0(); virtual void s1(); virtual void s2();
    virtual int FindTex(char *name, char *out);     // +0x18c
    V8(t)
    virtual void u0(); virtual void u1(); virtual void u2(); virtual void u3(); virtual void u4();
    virtual void u5();
    virtual void SetPath(char *path);               // +0x1c8
};
extern c_GAM_drv7 *g_1077748c;
extern char g_1020a368[3][5];

// FUNCTION: GAME 0x1013a340
void GAM_1013a340(UINT delDup, UINT delWrong)
{
    FILE *info;
    FILE *errs;
    SetFileAttributesA("TexOptim_info.txt", FILE_ATTRIBUTE_NORMAL);
    info = fopen("TexOptim_info.txt", "wb");
    fprintf(info, "Texture optimalization : Info\n\n");
    SetFileAttributesA("TexOptim_errors.txt", FILE_ATTRIBUTE_NORMAL);
    errs = fopen("TexOptim_errors.txt", "wb");
    fprintf(errs, "Texture optimalization : Errors\n\n");

    s_BF_FindFile ff;
    char path[256];
    char file[512];
    struct _finddata_t fd;
    char dds[512];
    char base[512];
    char lvlDir[256];
    char texDir[256];
    char objDir[256];
    char tmp[512];
    char levels[100][64];
    char data[100][64];
    long h = _findfirst("levels\\*.*", &fd);
    unsigned int num = 0;
    if (h != -1) {
        do {
            if ((fd.attrib & 0x10) && fd.name[0] != '.') {
                strcpy(levels[num], fd.name);
                COM_TXT_ConvertToSmallCaseString(levels[num]);
                num++;
            }
        } while (_findnext(h, &fd) != -1);
    }
    COM_INFW_Create();
    for (unsigned int k = 0; k < num; k++) {
        char *level = levels[k];
        sprintf(path, "levels\\%s", level);
        g_1077748c->SetPath(path);
        COM_INFW_SetText("Checking level: %s", path);
        sprintf(lvlDir, "levels\\%s\\", level);
        unsigned int lvlLen = strlen(lvlDir);
        sprintf(objDir, "levels\\%s\\objects\\", level);
        unsigned int objLen = strlen(objDir);
        sprintf(texDir, "levels\\%s\\tex\\", level);
        unsigned int texLen = strlen(texDir);
        sprintf(path, "levels\\%s\\data\\*.*", level);
        long h2 = _findfirst(path, &fd);
        unsigned int numData = 0;
        if (h2 != -1) {
            do {
                if ((fd.attrib & 0x10) && fd.name[0] != '.') {
                    strcpy(data[numData], fd.name);
                    COM_TXT_ConvertToSmallCaseString(data[numData]);
                    numData++;
                }
            } while (_findnext(h2, &fd) != -1);
        }
        for (char *ext = g_1020a368[0]; ext < g_1020a368[3]; ext += 5) {
            sprintf(path, "levels\\%s\\*.%s", level, ext);
            for (char *name = BF_FindFirstFile(path, 1, &ff); name; name = BF_FindNextFile(&ff)) {
                strcpy(file, name);
                COM_TXT_ConvertToSmallCaseString(file);
                if (!COM_TXT_strings_same_len(file, objDir, objLen) &&
                    !COM_TXT_strings_same_len(file, texDir, texLen)) {
                    unsigned int i;
                    for (i = 0; i < numData; i++) {
                        sprintf(path, "levels\\%s\\data\\%s\\tex\\", level, data[i]);
                        if (COM_TXT_strings_same_len(file, path, strlen(path)))
                            goto checkDds;
                    }
                    {
                        strcpy(tmp, file);
                        COM_TXT_leave_filename(tmp);
                        if (!COM_TXT_strings_same(tmp, "level.tga")) {
                            if (delWrong) {
                                SetFileAttributesA(file, FILE_ATTRIBUTE_NORMAL);
                                DeleteFileA(file);
                                fprintf(errs, "DELETED: texture in wrong directory: %s\n", file);
                            } else
                                fprintf(errs, "texture in wrong directory: %s\n", file);
                        }
                        continue;
                    }
                }
            checkDds:
                strcpy(base, name);
                COM_TXT_leave_filename(base);
                COM_TXT_CutFilenameExtension(base);
                if (g_1077748c->FindTex(base, dds)) {
                    COM_TXT_ConvertToSmallCaseString(dds);
                    unsigned int len = strlen(dds);
                    if (COM_TXT_strings_same(&dds[len - 3], "dds") &&
                        COM_TXT_strings_same_len(dds, lvlDir, lvlLen)) {
                        if (delDup) {
                            SetFileAttributesA(file, FILE_ATTRIBUTE_NORMAL);
                            DeleteFileA(file);
                            fprintf(info, "DELETED: %s  (%s found)\n", file, dds);
                        } else
                            fprintf(info, "%s  (%s found)\n", file, dds);
                        continue;
                    }
                }
                fprintf(errs, "dds not found: %s\n", file);
            }
        }
    }
    for (char *ext = g_1020a368[0]; ext < g_1020a368[3]; ext += 5) {
        sprintf(path, "g\\*.%s", ext);
        for (char *name = BF_FindFirstFile(path, 1, &ff); name; name = BF_FindNextFile(&ff)) {
            strcpy(file, name);
            COM_TXT_ConvertToSmallCaseString(file);
            COM_INFW_SetText("Checking %s", file);
            strcpy(base, name);
            COM_TXT_leave_filename(base);
            COM_TXT_CutFilenameExtension(base);
            if (g_1077748c->FindTex(base, dds)) {
                COM_TXT_ConvertToSmallCaseString(dds);
                unsigned int len = strlen(dds);
                if (COM_TXT_strings_same(&dds[len - 3], "dds") &&
                    COM_TXT_strings_same_len(dds, "g\\", 2)) {
                    if (delDup) {
                        SetFileAttributesA(file, FILE_ATTRIBUTE_NORMAL);
                        DeleteFileA(file);
                        fprintf(info, "DELETED: %s  (%s found)\n", file, dds);
                    } else
                        fprintf(info, "%s  (%s found)\n", file, dds);
                    continue;
                }
            }
            fprintf(errs, "dds not found: %s\n", file);
        }
    }
    fprintf(info, "Texture optimalization end\n");
    fclose(info);
    fprintf(errs, "Texture optimalization end\n");
    fclose(errs);
    COM_INFW_Release();
}

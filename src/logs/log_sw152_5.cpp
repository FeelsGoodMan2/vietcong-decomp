// logs.dll: system info, folder copy, beta tester cards.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct c_COM_MainSystemInfo {
    unsigned long m_mem;        // +0x00
    unsigned long m_mhz;        // +0x04
    int _08[11];
};

struct s_BF_FindFile {
    int _00[4];
};

extern c_COM_MainSystemInfo g_110ce5b0;

char *BF_FindFirstFile(char *path, int sub, s_BF_FindFile *ff); // 0x1001cb70
char *BF_FindNextFile(s_BF_FindFile *ff); // 0x1001d4b0
int COM_CopyFile(char *src, char *dst, unsigned long bufsize); // 0x1013d0a0
void *INI_read_file(const char *file, char *sect, char *fmt, unsigned long *n, int a); // 0x10068880
void INI_release(void *p); // 0x10068950
int CRPT_EnCryptData(unsigned char *in, unsigned long n, unsigned char *out, unsigned long *outLen, char *keyName); // 0x100432f0

// FUNCTION: LOGS 0x1013ce60
c_COM_MainSystemInfo *COM_GetMainSystemInfo()
{
    return &g_110ce5b0;
}

// FUNCTION: LOGS 0x1013d250
void COM_CopyFolder(char *src, char *dst, int sub, char **masks, char **excl)
{
    s_BF_FindFile ff;
    char path[0x200];
    char rel[0x200];
    char out[0x200];
    char *f;
    if (masks) {
        for (int i = 0; *masks[i]; i++) {
            sprintf(path, "%s\\*.%s", src, masks[i]);
            f = BF_FindFirstFile(path, sub, &ff);
            while (f) {
                strcpy(rel, f + strlen(src) + 1);
                sprintf(out, "%s\\%s", dst, rel);
                COM_CopyFile(f, out, 0);
                f = BF_FindNextFile(&ff);
            }
        }
    } else {
        sprintf(path, "%s\\*.*", src);
        f = BF_FindFirstFile(path, sub, &ff);
        while (f) {
            if (excl) {
                strcpy(rel, f);
                for (int n = strlen(rel); n; n--) {
                    if (rel[n] == '.') {
                        rel[n] = 0;
                        break;
                    }
                }
                strcpy(out, rel + strlen(rel) + 1);
                int i;
                for (i = 0; *excl[i]; i++)
                    if (!_stricmp(excl[i], out))
                        break;
                if (*excl[i]) {
                    f = BF_FindNextFile(&ff);
                    continue;
                }
            }
            strcpy(rel, f + strlen(src) + 1);
            sprintf(out, "%s\\%s", dst, rel);
            COM_CopyFile(f, out, 0);
            f = BF_FindNextFile(&ff);
        }
    }
}

static inline void CreateDirs(char *dir)
{
    char part[0x100];
    int i = 0;
    for (;;) {
        while (dir[i] && dir[i] != '\\') {
            part[i] = dir[i];
            i++;
        }
        part[i] = 0;
        CreateDirectoryA(part, 0);
        if (dir[i] != '\\')
            break;
        part[i] = '\\';
        i++;
    }
}

// STUB: LOGS 0x1013dce0 register allocation and block layout
void COM_DoBetasCRD()
{
    unsigned long n;
    void *list = INI_read_file("erik\\betalist.txt", "beta", "ss", &n, 0);
    char *rec = (char *)list;
    for (unsigned long i = 0; i < n; i++) {
        unsigned char data[100];
        char dir[0x100];
        char path[0x100];
        char name[0x100];
        unsigned char out[0x100];
        char key[0x100];

        char len = (char)strlen(rec);
        data[0] = len;
        memcpy(data + 1, rec, len + 1);
        int k = len + 2;
        strcpy(name, rec);
        rec += 64;
        char len2 = (char)strlen(rec);
        data[k] = len2;
        k++;
        memcpy(data + k, rec, len2 + 1);
        k += len2 + 1;
        strcpy(key, rec);
        rec += 64;
        for (; (unsigned int)k < 100; k++)
            data[k] = (unsigned char)k;
        unsigned long outLen = 0x100;
        if (CRPT_EnCryptData(data, 100, out, &outLen, "ini\\crpt\\beta_private.key")) {
            sprintf(path, "erik\\crd\\%s.crd", name);
            if (path[0]) {
                char *c = path;
                do {
                    if (*c < '!' || *c == '=' || *c == '*' || *c == '/')
                        *c = '_';
                } while (*++c);
            }
            strcpy(dir, path);
            int j;
            for (j = strlen(dir); j; j--)
                if (dir[j] == '\\')
                    break;
            if (j)
                dir[j] = 0;
            else
                dir[0] = 0;
            CreateDirs(dir);
            SetFileAttributesA(path, FILE_ATTRIBUTE_NORMAL);
            FILE *fp = fopen(path, "wb");
            if (fp) {
                fwrite(out, 1, outLen, fp);
                fclose(fp);
            }
        }
    }
    INI_release(list);
}

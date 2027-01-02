// vietcong_old.exe: import address table of a loaded image, the same function as in pd3d8.dll, logs.dll and game.dll.
#include <windows.h>
#include <stdlib.h>
#include <string.h>

extern char g_iatError[];       // last error text

// FUNCTION: LAUNCHER 0x00401000
int get_image_import_address_table(void *image, const char *name, DWORD **out, int *outn)
{
    char *base = (char *)image;
    if (((IMAGE_DOS_HEADER *)base)->e_magic != IMAGE_DOS_SIGNATURE) {
        strcpy(g_iatError, "get_image_import_address_table(): Incorrect MS-DOS signature.");
        return -2;
    }
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) {
        strcpy(g_iatError, "get_image_import_address_table(): Not Win32 application.");
        return -3;
    }
    short ch = nt->FileHeader.Characteristics & (IMAGE_FILE_DLL | IMAGE_FILE_EXECUTABLE_IMAGE);
    if (!ch) {
        strcpy(g_iatError, "get_image_import_address_table(): Not EXE nor DLL.");
        return -4;
    }
    if (nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC) {
        strcpy(g_iatError, "get_image_import_address_table(): Incorrect 'magic'.");
        return -5;
    }
    DWORD *res = 0;
    int total = 0;
    IMAGE_IMPORT_DESCRIPTOR *imp = (IMAGE_IMPORT_DESCRIPTOR *)(base + nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress);
    while (imp->FirstThunk) {
        if (name) {
            if (!_stricmp(name, (char *)(base + imp->Name))) {
                DWORD *t = (DWORD *)(base + imp->FirstThunk);
                int n = 0;
                while (t[n])
                    n++;
                res = (DWORD *)malloc((n + 2) * sizeof(DWORD));
                if (!res) {
                    strcpy(g_iatError, "get_image_import_address_table(): Out of memory.");
                    return -1;
                }
                memcpy(res, t, n * sizeof(DWORD));
                res[n] = -1;
                res[n + 1] = -1;
                break;
            }
        } else {
            DWORD *t = (DWORD *)(base + imp->FirstThunk);
            int n = 0;
            while (t[n])
                n++;
            if (!total) {
                res = (DWORD *)malloc((n + 2) * sizeof(DWORD));
                if (!res) {
                    strcpy(g_iatError, "get_image_import_address_table(): Out of memory.");
                    return -1;
                }
                memcpy(res, t, n * sizeof(DWORD));
                res[n] = -1;
                res[n + 1] = -1;
                total = n + 2;
            } else {
                DWORD *p = (DWORD *)malloc((total + n + 1) * sizeof(DWORD));
                if (!p) {
                    if (res)
                        free(res);
                    strcpy(g_iatError, "get_image_import_address_table(): Out of memory.");
                    return -1;
                }
                memcpy(p, res, (total - 1) * sizeof(DWORD));
                memcpy(&p[total - 1], t, n * sizeof(DWORD));
                free(res);
                res = p;
                total += n + 1;
                res[total - 2] = -1;
                res[total - 1] = -1;
            }
        }
        imp++;
    }
    if (!res) {
        strcpy(g_iatError, "get_image_import_address_table(): Symbol not found.");
        return -11;
    }
    if (out)
        *out = res;
    else
        free(res);
    if (outn)
        *outn = total;
    return 0;
}

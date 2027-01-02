// logs.dll: parser library, PE image helpers (code section and import address table).
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern char g_10efcf64[];       // last error text

// FUNCTION: LOGS 0x100a1dd0
int LOG_100a1dd0(const char *name, char **p, int *len)
{
    IMAGE_NT_HEADERS32 nt;
    IMAGE_DOS_HEADER dos;
    FILE *f = fopen(name, "rb");
    if (!f) {
        strcpy(g_10efcf64, "get_code_section_of_unloaded_image(): Cannot open image file.");
        return -6;
    }
    if (fread(&dos, 1, sizeof(dos), f) < sizeof(dos)) {
        fclose(f);
        strcpy(g_10efcf64, "get_code_section_of_unloaded_image(): Cannot read MS-DOS header.");
        return -7;
    }
    if (dos.e_magic != IMAGE_DOS_SIGNATURE) {
        fclose(f);
        strcpy(g_10efcf64, "get_code_section_of_unloaded_image(): Invalid MS-DOS signature ");
        return -2;
    }
    fseek(f, dos.e_lfanew, 0);
    if (fread(&nt, 1, sizeof(nt), f) < sizeof(nt)) {
        fclose(f);
        strcpy(g_10efcf64, "get_code_section_of_unloaded_image(): Cannot read image headers.");
        return -7;
    }
    if (nt.Signature != IMAGE_NT_SIGNATURE) {
        fclose(f);
        strcpy(g_10efcf64, "get_code_section_of_unloaded_image(): Not Win32 application.");
        return -3;
    }
    if (0 == (nt.FileHeader.Characteristics & (IMAGE_FILE_EXECUTABLE_IMAGE | IMAGE_FILE_DLL))) {
        fclose(f);
        strcpy(g_10efcf64, "get_code_section_of_unloaded_image(): Not EXE nor DLL.");
        return -4;
    }
    if (nt.OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC) {
        fclose(f);
        strcpy(g_10efcf64, "get_code_section_of_unloaded_image(): Incorrect 'magic'.");
        return -5;
    }
    char *code = (char *)malloc(nt.OptionalHeader.SizeOfCode);
    if (!code) {
        fclose(f);
        strcpy(g_10efcf64, "get_code_section_of_unloaded_image(): Out of memory.");
        return -1;
    }
    fseek(f, nt.OptionalHeader.BaseOfCode, 0);
    unsigned int n = fread(code, 1, nt.OptionalHeader.SizeOfCode, f);
    if (nt.OptionalHeader.SizeOfCode > n) {
        fclose(f);
        free(code);
        strcpy(g_10efcf64, "get_code_section_of_unloaded_image(): Cannot read code section.");
        return -7;
    }
    if (p)
        *p = code;
    else
        free(code);
    if (len)
        *len = nt.OptionalHeader.SizeOfCode;
    fclose(f);
    return 0;
}

// FUNCTION: LOGS 0x100a20f0
int LOG_100a20f0(HINSTANCE h, int a, void **data, int *outn)
{
    char *base = (char *)h;
    char *name = (char *)a;
    if (((IMAGE_DOS_HEADER *)base)->e_magic != IMAGE_DOS_SIGNATURE) {
        strcpy(g_10efcf64, "get_image_import_address_table(): Incorrect MS-DOS signature.");
        return -2;
    }
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) {
        strcpy(g_10efcf64, "get_image_import_address_table(): Not Win32 application.");
        return -3;
    }
    short ch = nt->FileHeader.Characteristics & (IMAGE_FILE_DLL | IMAGE_FILE_EXECUTABLE_IMAGE);
    if (!ch) {
        strcpy(g_10efcf64, "get_image_import_address_table(): Not EXE nor DLL.");
        return -4;
    }
    if (nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC) {
        strcpy(g_10efcf64, "get_image_import_address_table(): Incorrect 'magic'.");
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
                    strcpy(g_10efcf64, "get_image_import_address_table(): Out of memory.");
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
                    strcpy(g_10efcf64, "get_image_import_address_table(): Out of memory.");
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
                    strcpy(g_10efcf64, "get_image_import_address_table(): Out of memory.");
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
        strcpy(g_10efcf64, "get_image_import_address_table(): Symbol not found.");
        return -11;
    }
    if (data)
        *data = res;
    else
        free(res);
    if (outn)
        *outn = total;
    return 0;
}

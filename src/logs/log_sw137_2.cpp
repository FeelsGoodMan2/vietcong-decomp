// logs.dll: parser library, PE image helpers (code section and import address table).
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern char g_10efcf64[];       // last error text

extern "C" int __cdecl _stricmp(const char *a, const char *b); // 0x10151360

static inline WORD PeKind(WORD c) { return (WORD)(c & (IMAGE_FILE_EXECUTABLE_IMAGE | IMAGE_FILE_DLL)); }

// STUB: LOGS 0x100a1dd0 characteristics test is and/test ax in the original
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
    if (!PeKind(nt.FileHeader.Characteristics)) {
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

// STUB: LOGS 0x100a20f0 characteristics test is and/test ax, registers in the merge branch
int LOG_100a20f0(HINSTANCE h, int a, void **data, int *n)
{
    const char *dll = (const char *)a;
    char *base = (char *)h;
    IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)h;
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) {
        strcpy(g_10efcf64, "get_image_import_address_table(): Incorrect MS-DOS signature.");
        return -2;
    }
    IMAGE_NT_HEADERS32 *nt = (IMAGE_NT_HEADERS32 *)(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) {
        strcpy(g_10efcf64, "get_image_import_address_table(): Not Win32 application.");
        return -3;
    }
    if (!PeKind(nt->FileHeader.Characteristics)) {
        strcpy(g_10efcf64, "get_image_import_address_table(): Not EXE nor DLL.");
        return -4;
    }
    if (nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC) {
        strcpy(g_10efcf64, "get_image_import_address_table(): Incorrect 'magic'.");
        return -5;
    }
    IMAGE_IMPORT_DESCRIPTOR *imp = (IMAGE_IMPORT_DESCRIPTOR *)(base + nt->OptionalHeader.DataDirectory[1].VirtualAddress);
    int total = 0;
    DWORD *buf = 0;
    while (imp->FirstThunk) {
        if (dll) {
            if (!_stricmp(dll, base + imp->Name)) {
                DWORD *thunk = (DWORD *)(base + imp->FirstThunk);
                int k = 0;
                while (thunk[k])
                    k++;
                buf = (DWORD *)malloc(k * 4 + 8);
                if (!buf) {
                    strcpy(g_10efcf64, "get_image_import_address_table(): Out of memory.");
                    return -1;
                }
                memcpy(buf, thunk, k * 4);
                buf[k] = 0xffffffff;
                buf[k + 1] = 0xffffffff;
                break;
            }
        } else {
            DWORD *thunk = (DWORD *)(base + imp->FirstThunk);
            int k = 0;
            while (thunk[k])
                k++;
            if (!total) {
                int m = k + 2;
                buf = (DWORD *)malloc(m * 4);
                if (!buf) {
                    strcpy(g_10efcf64, "get_image_import_address_table(): Out of memory.");
                    return -1;
                }
                memcpy(buf, thunk, k * 4);
                buf[k] = 0xffffffff;
                buf[k + 1] = 0xffffffff;
                total = m;
            } else {
                int m = k + total + 1;
                DWORD *nb = (DWORD *)malloc(m * 4);
                if (!nb) {
                    if (buf)
                        free(buf);
                    strcpy(g_10efcf64, "get_image_import_address_table(): Out of memory.");
                    return -1;
                }
                memcpy(nb, buf, total * 4 - 4);
                memcpy(nb + total - 1, thunk, k * 4);
                free(buf);
                nb[m - 2] = 0xffffffff;
                nb[m - 1] = 0xffffffff;
                buf = nb;
                total = m;
            }
        }
        imp++;
    }
    if (!buf) {
        strcpy(g_10efcf64, "get_image_import_address_table(): Symbol not found.");
        return -0xb;
    }
    if (data)
        *data = buf;
    else
        free(buf);
    if (n)
        *n = total;
    return 0;
}

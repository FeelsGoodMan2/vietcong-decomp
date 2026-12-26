// Swarm 126: code section loader and time string parser.
#include <windows.h>
#include <string.h>
#include <stdlib.h>

extern char g_102217f8[];

void *GAM_101d5acf(unsigned int size);              // 0x101d5acf
void GAM_101d59e6(void *p);                         // 0x101d59e6
int GUI_ParseInt(int *out, char *s);                // 0x10022010

// STUB: GAME 0x1001f040 register use; full logic
int GAM_FileLoad(unsigned char *name, unsigned char **data, int *size)
{
    IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)name;
    if (dos->e_magic != 0x5a4d) {
        strcpy(g_102217f8, "get_original_code_section_of_loaded_image(): Invalid MS-DOS signature.");
        return -2;
    }
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(name + dos->e_lfanew);
    if (nt->Signature != 0x4550) {
        strcpy(g_102217f8, "get_original_code_section_of_loaded_image(): Not Win32 application.");
        return -3;
    }
    if (!(unsigned short)(nt->FileHeader.Characteristics & 0x2002)) {
        strcpy(g_102217f8, "get_original_code_section_of_loaded_image(): Not EXE nor DLL.");
        return -4;
    }
    if (nt->OptionalHeader.Magic != 0x10b) {
        strcpy(g_102217f8, "get_original_code_section_of_loaded_image(): Incorrect 'magic'.");
        return -5;
    }
    unsigned char *code = (unsigned char *)GAM_101d5acf(nt->OptionalHeader.SizeOfCode);
    if (!code) {
        strcpy(g_102217f8, "get_original_code_section_of_loaded_image(): Out of memory.");
        return -1;
    }
    memcpy(code, name + nt->OptionalHeader.BaseOfCode, nt->OptionalHeader.SizeOfCode);
    unsigned int base = nt->OptionalHeader.ImageBase;
    if ((unsigned int)name != base && nt->OptionalHeader.DataDirectory[5].VirtualAddress) {
        unsigned char *rel = name + nt->OptionalHeader.DataDirectory[5].VirtualAddress;
        unsigned char *end = rel + nt->OptionalHeader.DataDirectory[5].Size;
        unsigned int delta = base - (unsigned int)name;
        while (rel < end) {
            unsigned int va = *(unsigned int *)rel;
            if (va >= nt->OptionalHeader.BaseOfCode) {
                unsigned int page = va - nt->OptionalHeader.BaseOfCode;
                if (page < nt->OptionalHeader.SizeOfCode) {
                    unsigned short *e = (unsigned short *)(rel + 8);
                    while ((unsigned char *)e < rel + *(unsigned int *)(rel + 4)) {
                        unsigned int off = (*e & 0xfff) + page;
                        if (off < nt->OptionalHeader.SizeOfCode && (*e & 0xfffff000) == 0x3000)
                            *(unsigned int *)(code + off) += delta;
                        e++;
                    }
                }
            }
            rel += *(unsigned int *)(rel + 4);
        }
    }
    if (data)
        *data = code;
    else
        GAM_101d59e6(code);
    if (size)
        *size = nt->OptionalHeader.SizeOfCode;
    return 0;
}

// STUB: GAME 0x10021d10 inline asm strlen in the original
int GAM_10021d10(int *out, char *s)
{
    int count = 0;
    int res = 5;
    int total = 0;
    unsigned int len = s ? strlen(s) : 0;
    unsigned int pos[3];
    if (len > 0) {
        for (unsigned int i = 0; i < len; i++) {
            if (s[i] == ':') {
                if (count == 2)
                    goto done;
                pos[count++] = i;
                s[i] = 0;
            }
        }
        if (count) {
            int v;
            if (count == 1) {
                if ((res = GUI_ParseInt(&v, s)) != 0 || v < 0)
                    goto done;
                total = v * 60;
                if ((res = GUI_ParseInt(&v, s + pos[0] + 1)) != 0 || v < 0)
                    goto done;
                total += v;
            } else if (count == 2) {
                if ((res = GUI_ParseInt(&v, s)) != 0 || v < 0)
                    goto done;
                int h = v * 3600;
                if ((res = GUI_ParseInt(&v, s + pos[0] + 1)) != 0 || v < 0)
                    goto done;
                total = h + v * 60;
                if ((res = GUI_ParseInt(&v, s + pos[0] + 2)) != 0 || v < 0)
                    goto done;
                total += v;
            }
            *out = total;
done:
            for (int k = 0; k < count; k++)
                s[pos[k]] = ':';
            return res;
        }
    }
    return 5;
}

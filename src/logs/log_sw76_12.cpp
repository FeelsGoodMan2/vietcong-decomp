// logs.dll: name of the function at an address, looked up in a linker map file.
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef unsigned int uint;

char LOG_10139f90(HANDLE h, char *buf, unsigned long *pos, unsigned long *total, unsigned long max); // 0x10139f90
int LOG_10139ff0(HANDLE f, char *buf, unsigned long *pos, unsigned long *total, unsigned long max); // 0x10139ff0
int LOG_1013a080(HANDLE h, char *buf, unsigned long *pos, unsigned long *fpos, unsigned long size, char *out, unsigned long max); // 0x1013a080
int LOG_1013a190m(HANDLE h, char *buf, unsigned long size, uint seg, uint off); // 0x1013a190

static __forceinline char RdChar(HANDLE f, char *buf, unsigned long *pos, unsigned long *total, unsigned long max)
{
    if (*total >= max)
        return 0;
    if (*pos >= 0x400) {
        *pos = 0;
        DWORD rd = 0;
        ReadFile(f, buf, 0x400, &rd, 0);
    }
    char c = buf[(*pos)++];
    (*total)++;
    return c;
}

static __forceinline int GetWordI(HANDLE h, char *buf, unsigned long *pos, unsigned long *total, unsigned long size, char *out)
{
    if (!LOG_10139ff0(h, buf, pos, total, size))
        return 0;
    char c;
    uint i = 0;
    do {
        c = RdChar(h, buf, pos, total, size);
        if (!c)
            goto done;
        out[i++] = c;
    } while (i < 0x7f && c != ' ' && c != '\t' && c != '\n' && c != '\r');
    if (c && i)
        i--;
done:
    out[i] = 0;
    return 1;
}

static __forceinline int GetWordC(HANDLE h, char *buf, unsigned long *pos, unsigned long *total, unsigned long size, char *out)
{
    if (!LOG_10139ff0(h, buf, pos, total, size))
        return 0;
    char c;
    uint i = 0;
    do {
        c = LOG_10139f90(h, buf, pos, total, size);
        if (!c)
            goto done;
        out[i++] = c;
    } while (i < 0x7f && c != ' ' && c != '\t' && c != '\n' && c != '\r');
    if (c && i)
        i--;
done:
    out[i] = 0;
    return 1;
}

// STUB: LOGS 0x1013a1a0 buffer slot order (frame 0x8a0 vs 0x89c) and register choice
int LOG_1013a1a0(char *path, uint target, char *out, uint maxLen)
{
    *out = 0;
    HANDLE h = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, 0, 0);
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    DWORD hi;
    unsigned long size = GetFileSize(h, &hi);
    unsigned long total = 0;
    unsigned long pos = 0x401;
    char line[0x280];
    char buf[0x400];
    char word[0x80];
    char sect[0x80];
    char name[0x80];
    char addrTxt[0x80];
    if (LOG_1013a080(h, buf, &pos, &total, size, word, 0x80)) {
        while (strcmp(word, "Lib:Object")) {
            if (!LOG_1013a080(h, buf, &pos, &total, size, word, 0x80))
                break;
        }
    }
    uint last = 0xffffffff;
    uint addr, seg, off;
    int bad;
    for (;;) {
        bad = !GetWordI(h, buf, &pos, &total, size, sect);
        bad |= !GetWordC(h, buf, &pos, &total, size, name);
        bad |= !GetWordC(h, buf, &pos, &total, size, addrTxt);
        while (total < size) {
            if (LOG_10139f90(h, buf, &pos, &total, size) == '\r') {
                LOG_10139f90(h, buf, &pos, &total, size);
                break;
            }
        }
        sscanf(addrTxt, "%X", &addr);
        if (bad)
            goto close;
        if (addr > target) {
            if (last == 0xffffffff)
                return 0;
        } else if (last == 0xffffffff)
            goto take;
        if (addr >= target && last < target)
            break;
    take:
        sprintf(line, "%s %s %s", sect, name, addrTxt);
        sscanf(sect, "%04X:%08X", &seg, &off);
        if (addr == target)
            break;
        last = addr;
    }
    {
        DWORD rd = 0;
        SetFilePointer(h, 0, (long *)&rd, FILE_BEGIN);
    }
    if (!LOG_1013a190m(h, buf, size, seg, off)) {
        CloseHandle(h);
        return 0;
    }
close:
    CloseHandle(h);
    if (bad)
        return 0;
    uint len = strlen(line);
    if (len > maxLen)
        len = maxLen - 1;
    memcpy(out, line, len);
    out[len] = 0;
    return 1;
}

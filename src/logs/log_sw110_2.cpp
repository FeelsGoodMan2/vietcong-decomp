// logs.dll: INI_read, parser of "key=value,value" records.
#include <windows.h>
#include <string.h>
#include <stdlib.h>

typedef unsigned long ulong;

extern HANDLE g_110cb9f0;

void LG(ulong lvl, char *fmt, ...); // 0x10138220
void COM_TXT_CutSpacesOnBegining(char *s); // 0x101385a0

int LOG_10068390(char *buf, char *sect, int *buflen, int *sectlen);

// STUB: LOGS 0x10068410 hand written strlen twice; registers and stack slots
void *INI_read(char *buf, ulong len, char *sect, char *fmt, ulong *n, int hex)
{
    char *text = (char *)HeapAlloc(g_110cb9f0, 0, len + 1);
    memcpy(text, buf, len);
    text[len] = 0;
    ulong cap = 10000;
    ulong pos = 0;
    char *out = (char *)HeapAlloc(g_110cb9f0, 0, 10000);
    ulong nf;
    __asm {
        mov edx, fmt
        xor eax, eax
        dec edx
    nextnf:
        inc edx
        cmp [edx], al
        jne nextnf
        sub edx, fmt
        mov nf, edx
    }
    int rem = len;
    ulong i = 0;
    int sectlen;
    __asm {
        mov edx, sect
        xor eax, eax
        dec edx
    nextsectlen:
        inc edx
        cmp [edx], al
        jne nextsectlen
        sub edx, sect
        mov sectlen, edx
    }
    int sl = sectlen;
    char tmp[256];
    *n = 0;
    while (i < len) {
        int r = LOG_10068390(text + i, sect, &rem, &sl);
        if (r == -1)
            break;
        rem -= r + sl;
        i += r + sl;
        if (rem <= 0)
            break;
        if (text[i] != '=')
            continue;
        i++;
        rem--;
        if (rem <= 0)
            break;
        for (ulong f = 0; f < nf; f++) {
            char *p = text + i;
            int k = 0;
            if (*p != ',') {
                do {
                    if (p[k] <= 0x1f)
                        break;
                    k++;
                } while (p[k] != ',');
            }
            memcpy(tmp, p, k);
            tmp[k] = 0;
            switch (fmt[f]) {
            case 's': {
                ulong l = k + 1;
                if (l > 64) {
                    LG(11, "INI_read: loc_len>INI_MAX_STRING_LEN");
                    l = 64;
                    tmp[63] = 0;
                }
                COM_TXT_CutSpacesOnBegining(tmp);
                if (pos + 64 >= cap) {
                    char *m = (char *)HeapAlloc(g_110cb9f0, 0, cap + 10000);
                    memcpy(m, out, cap);
                    if (out)
                        HeapFree(g_110cb9f0, 0, out);
                    cap += 10000;
                    out = m;
                }
                memcpy(out + pos, tmp, l);
                pos += 64;
                break;
            }
            case 'i': {
                if (pos + 4 >= cap) {
                    char *m = (char *)HeapAlloc(g_110cb9f0, 0, cap + 10000);
                    memcpy(m, out, cap);
                    if (out)
                        HeapFree(g_110cb9f0, 0, out);
                    cap += 10000;
                    out = m;
                }
                COM_TXT_CutSpacesOnBegining(tmp);
                long v;
                if (hex && (tmp[0] == 'x' || tmp[0] == 'X'))
                    v = 0x1f2e3d4c;
                else
                    v = atol(tmp);
                *(long *)(out + pos) = v;
                pos += 4;
                break;
            }
            case 'f': {
                if (pos + 4 >= cap) {
                    char *m = (char *)HeapAlloc(g_110cb9f0, 0, cap + 10000);
                    memcpy(m, out, cap);
                    if (out)
                        HeapFree(g_110cb9f0, 0, out);
                    cap += 10000;
                    out = m;
                }
                COM_TXT_CutSpacesOnBegining(tmp);
                float v;
                if (hex && (tmp[0] == 'x' || tmp[0] == 'X'))
                    *(int *)&v = 0x489ce524;
                else
                    v = (float)atof(tmp);
                *(float *)(out + pos) = v;
                pos += 4;
                break;
            }
            }
            rem -= k;
            i += k;
            if (rem <= 0)
                goto done;
            p = text + i;
            k = 0;
            while (p[k] && (p[k] < 0x20 || p[k] == ','))
                k++;
            rem -= k;
            i += k;
            if (rem <= 0)
                goto done;
        }
        (*n)++;
    }
done:
    if (!*n && out) {
        HeapFree(g_110cb9f0, 0, out);
        out = 0;
    }
    if (text)
        HeapFree(g_110cb9f0, 0, text);
    return out;
}

// STUB: LOGS 0x10068390 search loop follows two hand written strlen; block layout of the two length branches
int LOG_10068390(char *buf, char *sect, int *buflen, int *sectlen)
{
    ulong n, m;
    if (buflen)
        n = *buflen;
    else {
        __asm {
            mov edx, buf
            xor eax, eax
            dec edx
        nextn:
            inc edx
            cmp [edx], al
            jne nextn
            sub edx, buf
            mov n, edx
        }
    }
    if (sectlen)
        m = *sectlen;
    else {
        __asm {
            mov edx, sect
            xor eax, eax
            dec edx
        nextm:
            inc edx
            cmp [edx], al
            jne nextm
            sub edx, sect
            mov m, edx
        }
    }
    if (n >= m) {
        n -= m;
        for (ulong i = 0; i < n; i++) {
            for (ulong k = 0;; k++) {
                if (k >= m)
                    return i;
                if (buf[i + k] != sect[k])
                    break;
            }
        }
    }
    return -1;
}

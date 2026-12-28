// logs.dll: LZW packing and unpacking of one block, report of leaked memory of one kind.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma pack(push, 1)
struct s_LZW_node {             // 13 bytes
    s_LZW_node *m_next;         // +0x00  same place in the string, other character
    s_LZW_node *m_child;        // +0x04  next character
    unsigned int m_key;         // +0x08
    unsigned char m_c;          // +0x0c
};
#pragma pack(pop)

struct s_LZW_key {
    unsigned char *m_p;         // +0x00
    unsigned int m_len;         // +0x04
};

struct s_LZW {
    s_LZW_key *m_keys;          // +0x00
    s_LZW_node *m_nodes;        // +0x04
    unsigned int m_8;           // +0x08
    unsigned int m_c;           // +0x0c
    unsigned char *m_code;      // +0x10  packed data
    unsigned int m_codeMax;     // +0x14
    unsigned int m_codePos;     // +0x18
    unsigned char *m_data;      // +0x1c  plain data
    unsigned int m_dataMax;     // +0x20
    unsigned int m_dataPos;     // +0x24
    unsigned int m_bits;        // +0x28  length of a key
    unsigned int m_bitPos;      // +0x2c
    unsigned int m_nKey;        // +0x30
    unsigned int m_dataLen;     // +0x34  done in this block
    unsigned int m_codeLen;     // +0x38
    int m_decode;               // +0x3c
};

unsigned char LOG_1008c5a0(s_LZW *s, unsigned int pos, unsigned int len); // 0x1008c5a0
unsigned char LOG_1008c6d0(s_LZW *s); // 0x1008c6d0

static __forceinline unsigned char LZW_iOutput(s_LZW *s, unsigned int key)
{
    if (s->m_codePos >= s->m_codeMax)
        return 0;
    key <<= s->m_bitPos;
    *(unsigned int *)(s->m_code + s->m_codePos) |= key;
    unsigned int n = s->m_bits + s->m_bitPos;
    s->m_codePos += n >> 3;
    s->m_bitPos = n & 7;
    return 1;
}

static __forceinline unsigned char LZW_iInput(s_LZW *s, unsigned int *key)
{
    unsigned char r;
    __asm {
        mov edi, s
        mov eax, [edi + 0x18]
        cmp eax, [edi + 0x14]
        jbe ok
        mov r, 0
        jmp done
    ok:
        mov esi, [edi + 0x10]
        mov ebx, [esi + eax]
        mov ecx, [edi + 0x2c]
        shr ebx, cl
        mov ecx, [edi + 0x28]
        mov edx, -1
        shl edx, cl
        not edx
        and ebx, edx
        mov esi, key
        mov [esi], ebx
        add ecx, [edi + 0x2c]
        mov eax, ecx
        and eax, 7
        mov [edi + 0x2c], eax
        shr ecx, 3
        add [edi + 0x18], ecx
        mov r, 1
    done:
    }
    return r;
}

// Writes the string of a key to the plain data. The string may overlap the place it is written to, so it has to be
// copied byte by byte.
static __forceinline unsigned char LZW_iComposeKey(s_LZW *s, unsigned int key, unsigned int *len)
{
    unsigned int pos = s->m_dataPos;
    if (key >= s->m_nKey)
        return 0;
    if (key < 0x100) {
        if (pos >= s->m_dataMax)
            return 0;
        s->m_data[pos] = (unsigned char)key;
        *len = 1;
    } else {
        unsigned int n = s->m_keys[key].m_len;
        unsigned char *src = s->m_keys[key].m_p;
        if (n + pos > s->m_dataMax)
            return 0;
        unsigned char *dst = s->m_data + pos;
        __asm {
            mov ecx, n
            mov edi, dst
            mov esi, src
            rep movsb
        }
        *len = n;
    }
    return 1;
}

static __forceinline void LZW_Clear(unsigned int n, void *p)
{
    __asm {
        mov edi, p
        mov ecx, n
        mov ebx, ecx
        xor eax, eax
        shr ecx, 2
        rep stosd
        shr ebx, 1
        jnc nobyte
        stosb
    nobyte:
        shr ebx, 1
        jnc done
        stosw
    done:
    }
}

// Packs until the end of the data or until the ratio gets worse four times; then the best state is taken back.
// STUB: LOGS 0x1008c810 asm buffer clear written; registers differ
unsigned char LOG_1008c810(s_LZW *s)
{
    unsigned int dataStart = s->m_dataPos;
    float last = 0.0f;
    float best = 0.0f;
    int tries = 4;
    unsigned int codeStart = s->m_codePos;
    s->m_decode = 0;
    if (s->m_codePos > s->m_codeMax)
        return 0;
    LZW_Clear(s->m_codeMax - codeStart, &s->m_code[codeStart]);
    unsigned int dataPos = s->m_dataPos;
    unsigned int codePos = s->m_codePos;
    unsigned char ok = LOG_1008c6d0(s);
    s_LZW saved;
    saved.m_nKey = 0;
    if (ok) {
        while (s->m_dataPos < s->m_dataMax) {
            unsigned int left = s->m_dataMax - s->m_dataPos;
            unsigned char *p = s->m_data + s->m_dataPos;
            unsigned int key = 0xffffffff;
            unsigned int n = 0;
            s_LZW_node *node = &s->m_nodes[*p];
            while (n < left) {
                key = node->m_key;
                node = node->m_child;
                n++;
                p++;
                if (!node)
                    break;
                unsigned char c = *p;
                while (node->m_c != c) {
                    node = node->m_next;
                    if (!node)
                        goto out;
                }
            }
out:
            ok &= LZW_iOutput(s, key);
            if (!ok)
                printf("\n Selhala funkce LZW_iOutput\n");
            ok &= LOG_1008c5a0(s, s->m_dataPos, n + 1);
            if (!ok) {
                printf("\n Selhala funkce LZW_AddKey\n");
                return 0;
            }
            s->m_dataPos += n;
            if (s->m_bits > 16)
                break;
            if ((s->m_nKey & 0x1ff) == 0x1ff) {
                float ratio = (float)(s->m_dataPos - dataStart) / (s->m_codePos - codeStart);
                if (ratio < last) {
                    if (--tries == 0) {
                        if (saved.m_nKey)
                            *s = saved;
                        break;
                    }
                } else {
                    tries = 4;
                    if (ratio > best) {
                        best = ratio;
                        saved = *s;
                    }
                }
                last = ratio;
            }
        }
    }
    if (s->m_codePos < s->m_codeMax) {
        unsigned int *w = (unsigned int *)(s->m_code + s->m_codePos);
        *w &= ~(0xffffffff << s->m_bitPos);
    }
    ok &= LZW_iOutput(s, 0x100);
    if (s->m_bitPos)
        s->m_codePos++;
    s->m_dataLen = s->m_dataPos - dataPos;
    s->m_codeLen = s->m_codePos - codePos;
    return ok;
}

// FUNCTION: LOGS 0x1008cab0
unsigned char LOG_1008cab0(s_LZW *s)
{
    unsigned int dataPos = s->m_dataPos;
    unsigned int codePos = s->m_codePos;
    s->m_decode = 1;
    unsigned char ok = LOG_1008c6d0(s);
    unsigned int prevLen = 0;
    unsigned int prevKey = 0;
    unsigned int prevPos = 0;
    unsigned int key;
    unsigned int len;
    while (ok) {
        ok &= LZW_iInput(s, &key);
        if (!ok)
            printf("\n Selhala funkce LZW_iInput\n");
        if (key == 0x100)
            break;
        if (key == s->m_nKey) {
            // the key that is made by this very step: previous string and its first character
            unsigned char r = LZW_iComposeKey(s, prevKey, &len);
            ok &= LOG_1008c5a0(s, prevPos, prevLen + 1) & r;
            ok &= LZW_iComposeKey(s, key, &len);
            if (!ok)
                printf("Selhala funkce LZW_iComposeKey\n");
        } else {
            ok &= LZW_iComposeKey(s, key, &len);
            if (!ok)
                printf("Selhala funkce LZW_iComposeKey ( KeyCount = %d Key = %d )\n", s->m_nKey, key);
            ok &= LOG_1008c5a0(s, prevPos, prevLen + 1);
            if (!ok)
                printf("\n Selhala funkce LZW_AddKey\n");
        }
        prevPos = s->m_dataPos;
        prevLen = len;
        prevKey = key;
        s->m_dataPos += len;
    }
    if (s->m_bitPos)
        s->m_codePos++;
    s->m_dataLen = s->m_dataPos - dataPos;
    s->m_codeLen = s->m_codePos - codePos;
    return ok;
}

struct s_MEM_block {
    void *m_ptr;                // +0x00
    unsigned long m_size;       // +0x04
    unsigned long m_id;         // +0x08
};

struct s_NOD_dbg {
    int _00[2];
    char m_name[0x60];          // +0x08
    int m_n;                    // +0x68
    s_NOD_dbg **m_child;        // +0x6c
    int _70[3];
    int m_type;                 // +0x7c
};

extern s_MEM_block g_10387118[1000000];
extern unsigned int g_10373858;

int BF_FileExist(char *n); // 0x1001c750
void COM_CreateDirForFile(char *path); // 0x10138f40
int LOG_1008dd90(FILE *f, s_NOD_dbg *n, int indent); // 0x1008dd90

// Writes a text file about all blocks that were allocated with the given id. Only type 1 (NOD) is known; for other
// types the original looks at an unset variable.
// FUNCTION: LOGS 0x1008dac0
int MEM_STAT_WriteMemeryFromID(unsigned long id, unsigned long type, char *prefix)
{
    unsigned int ok = 1;
    int max = 500;
    void **list = (void **)malloc(500 * sizeof(void *));
    if (!list)
        return 0;
    int n = 0;
    int i, j;
    void *top;
    for (i = 0; i < (int)g_10373858; i++) {
        if (g_10387118[i].m_id != id)
            continue;
        switch (type) {
        case 1:
            void **p = (void **)g_10387118[i].m_ptr;
            while (*p)
                p = (void **)*p;
            void **v = p;
            top = p;
            break;
        }
        for (j = 0; j < n; j++) {
            if (list[j] == top)
                break;
        }
        if (j != n)
            continue;
        if (n == max) {
            max += 500;
            void **a = (void **)malloc(max * sizeof(void *));
            if (!a) {
                ok = 0;
                continue;
            }
            for (j = 0; j < n; j++)
                a[j] = list[j];
            free(list);
            list = a;
        }
        list[n++] = top;
    }
    char name[260];
    i = 0;
    do {
        i++;
        sprintf(name, "%s%d.txt", prefix, i);
    } while (BF_FileExist(name));
    COM_CreateDirForFile(name);
    SetFileAttributesA(name, FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen(name, "wt");
    if (!f) {
        free(list);
        return 0;
    }
    fprintf(f, "This is leak memory view for datatype %u:\n\n", type);
    for (i = 0; i < n; i++) {
        switch (type) {
        case 1:
            s_NOD_dbg *nod = (s_NOD_dbg *)list[i];
            if (nod) {
                for (j = 0; j < 4; j++)
                    fputc(' ', f);
                fprintf(f, "NOD: '%s', nodtype: %d, adress: %p, children: %d\n", nod->m_name, nod->m_type, nod, nod->m_n);
                for (j = 0; j < nod->m_n; j++)
                    LOG_1008dd90(f, nod->m_child[j], 8);
            }
            break;
        }
        fprintf(f, "\n");
        if (i + 1 < n)
            fprintf(f, "    ------------------------------------------------\n");
    }
    fprintf(f, "\n\nNumber of datatype %u memory leaks: %d\n", type, n);
    fclose(f);
    free(list);
    return ok;
}

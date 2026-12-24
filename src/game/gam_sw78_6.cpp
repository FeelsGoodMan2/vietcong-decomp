// Swarm 78: reading a list with its strings from a save buffer.
#include <windows.h>
#include <string.h>

extern HANDLE g_1077774c;

struct s_GAM_b5Node {
    char *m_0;
    char *m_4;
    char *m_8;
    char *m_c;
    char *m_10;
    int _14[13];
    s_GAM_b5Node *m_next;           // +0x48
    s_GAM_b5Node *m_prev;           // +0x4c
    int _50;
};

struct s_GAM_b5Hdr {
    char *m_0;
    char *m_4;
    char *m_8;
    s_GAM_b5Node *m_head;
};
struct s_GAM_b5List;
void GAM_FreeB5List(s_GAM_b5List *l);               // 0x100988d0

#define GAM_STRFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

// STUB: GAME 0x10098260 return block layout and registers, logic complete
s_GAM_b5Hdr *GAM_LoadB5List(char *buf, int *pos)
{
    unsigned int size;
    if (*(int *)(buf + *pos) != 0xaaee)
        goto fail;
    *pos += 4;
    size = *(int *)(buf + *pos);
    *pos += 4;
    if (!size) {
    fail:
        return 0;
    }
    char *data = buf + *pos;
    *pos += size;
    s_GAM_b5Hdr *h = (s_GAM_b5Hdr *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_b5Hdr));
    if (!h)
        return 0;
    *h = *(s_GAM_b5Hdr *)data;

    unsigned int off = sizeof(s_GAM_b5Hdr);
    if (h->m_0) {
        h->m_0 = (char *)HeapAlloc(g_1077774c, 0, strlen(data + off) + 1);
        if (!h->m_0) {
            HeapFree(g_1077774c, 0, h);
            return 0;
        }
        strcpy(h->m_0, data + off);
        off += strlen(data + off) + 1;
    }
    if (h->m_4) {
        h->m_4 = (char *)HeapAlloc(g_1077774c, 0, strlen(data + off) + 1);
        if (!h->m_4) {
            GAM_STRFREE(h->m_0);
            HeapFree(g_1077774c, 0, h);
            return 0;
        }
        strcpy(h->m_4, data + off);
        off += strlen(data + off) + 1;
    }
    if (h->m_8) {
        h->m_8 = (char *)HeapAlloc(g_1077774c, 0, strlen(data + off) + 1);
        if (!h->m_8) {
            GAM_STRFREE(h->m_4);
            GAM_STRFREE(h->m_0);
            HeapFree(g_1077774c, 0, h);
            return 0;
        }
        strcpy(h->m_8, data + off);
        off += strlen(data + off) + 1;
    }
    h->m_head = 0;

    while (off < size) {
        s_GAM_b5Node *n = (s_GAM_b5Node *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_b5Node));
        if (!n) {
            GAM_FreeB5List((s_GAM_b5List *)h);
            return 0;
        }
        *n = *(s_GAM_b5Node *)(data + off);
        off += sizeof(s_GAM_b5Node);
        if (n->m_0) {
            n->m_0 = (char *)HeapAlloc(g_1077774c, 0, strlen(data + off) + 1);
            if (!n->m_0) {
                if (n)
                    HeapFree(g_1077774c, 0, n);
                GAM_FreeB5List((s_GAM_b5List *)h);
                return 0;
            }
            strcpy(n->m_0, data + off);
            off += strlen(data + off) + 1;
        }
        if (n->m_4) {
            n->m_4 = (char *)HeapAlloc(g_1077774c, 0, strlen(data + off) + 1);
            if (!n->m_4) {
                GAM_STRFREE(n->m_0);
                if (n)
                    HeapFree(g_1077774c, 0, n);
                GAM_FreeB5List((s_GAM_b5List *)h);
                return 0;
            }
            strcpy(n->m_4, data + off);
            off += strlen(data + off) + 1;
        }
        if (n->m_8) {
            n->m_8 = (char *)HeapAlloc(g_1077774c, 0, strlen(data + off) + 1);
            if (!n->m_8) {
                GAM_STRFREE(n->m_4);
                GAM_STRFREE(n->m_0);
                if (n)
                    HeapFree(g_1077774c, 0, n);
                GAM_FreeB5List((s_GAM_b5List *)h);
                return 0;
            }
            strcpy(n->m_8, data + off);
            off += strlen(data + off) + 1;
        }
        if (n->m_c) {
            n->m_c = (char *)HeapAlloc(g_1077774c, 0, strlen(data + off) + 1);
            if (!n->m_c) {
                GAM_STRFREE(n->m_8);
                GAM_STRFREE(n->m_4);
                GAM_STRFREE(n->m_0);
                if (n)
                    HeapFree(g_1077774c, 0, n);
                GAM_FreeB5List((s_GAM_b5List *)h);
                return 0;
            }
            strcpy(n->m_c, data + off);
            off += strlen(data + off) + 1;
        }
        if (n->m_10) {
            n->m_10 = (char *)HeapAlloc(g_1077774c, 0, strlen(data + off) + 1);
            if (!n->m_10) {
                GAM_STRFREE(n->m_c);
                GAM_STRFREE(n->m_8);
                GAM_STRFREE(n->m_4);
                GAM_STRFREE(n->m_0);
                if (n)
                    HeapFree(g_1077774c, 0, n);
                GAM_FreeB5List((s_GAM_b5List *)h);
                return 0;
            }
            strcpy(n->m_10, data + off);
            off += strlen(data + off) + 1;
        }
        s_GAM_b5Node *p = h->m_head;
        if (!p) {
            n->m_next = 0;
            n->m_prev = 0;
            h->m_head = n;
        } else {
            while (p->m_next)
                p = p->m_next;
            n->m_next = 0;
            n->m_prev = p;
            p->m_next = n;
        }
    }
    return h;
}

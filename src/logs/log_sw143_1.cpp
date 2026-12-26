// logs.dll: B-tree of the vertex cache, removing a key.
#include <windows.h>
#include <string.h>
#include <stdlib.h>

struct s_BPage {
    s_BPage *m_next;            // +0x00 parent, or the next free page
    int m_n;                    // +0x04
    char *m_keys;               // +0x08
    s_BPage **m_child;          // +0x0c
    void **m_data;              // +0x10
};

typedef int (*BCMP)(void *a, void *b);
typedef void *(*BADD)(void *list, void *v);
typedef void *(*BFREE)(void *list);

struct s_BTree {
    int m_order;                // +0x00
    int m_max;                  // +0x04
    s_BPage *m_root;            // +0x08
    int m_nFreePage;            // +0x0c
    int m_maxFreePage;          // +0x10
    s_BPage *m_freePage;        // +0x14
    int m_keySize;              // +0x18
    void *m_tmp;                // +0x1c
    BCMP m_cmp;                 // +0x20
    BADD m_add;                 // +0x24
    BADD m_find;                // +0x28
    BADD m_remove;              // +0x2c
    BFREE m_free;               // +0x30
};

#define KEY(p, i) ((p)->m_keys + (i) * t->m_keySize)

static __forceinline void PageFree(s_BTree *t, s_BPage *p)
{
    if (t->m_nFreePage < t->m_maxFreePage) {
        p->m_next = t->m_freePage;
        t->m_freePage = p;
        t->m_nFreePage++;
    } else {
        free(p->m_keys);
        free(p->m_data);
        free(p->m_child);
        free(p);
    }
}

// STUB: LOGS 0x10001aa0 registers
int LOG_10001aa0(s_BTree *t, void *key, void *v)
{
    s_BPage *p = t->m_root;
    s_BPage *q, *up;
    int i, j, k, d;
    while (p) {
        i = 0;
        for (;;) {
            int c = t->m_cmp(key, KEY(p, i));
            if (c == 0)
                goto found;
            if (c > 0) {
                p = p->m_child[i];
                break;
            } else if (++i == p->m_n) {
                p = p->m_child[i];
                break;
            }
        }
    }
    return 0;
found:
    p->m_data[i] = t->m_remove(p->m_data[i], v);
    if (p->m_data[i])
        return 0;
    memcpy(t->m_tmp, key, t->m_keySize);
    q = p->m_child[i + 1];
    key = t->m_tmp;
    if (q) {
        // replace it with the leftmost key of the right subtree
        while (q->m_child[0])
            q = q->m_child[0];
        memcpy(KEY(p, i), q->m_keys, t->m_keySize);
        p->m_data[i] = q->m_data[0];
        q->m_data[0] = 0;
        p = q;
        i = 0;
        memcpy(key, p->m_keys, t->m_keySize);
    }
    for (;;) {
        // take entry i and the page on its right out of p
        q = p->m_child[i + 1];
        if (q)
            PageFree(t, q);
        for (j = i + 1; j < p->m_n; j++) {
            memcpy(KEY(p, j - 1), KEY(p, j), t->m_keySize);
            p->m_data[j - 1] = p->m_data[j];
            p->m_child[j] = p->m_child[j + 1];
        }
        p->m_n--;
        if (p->m_n >= t->m_order)
            return 0;
        if (p == t->m_root) {
            if (p->m_n == 0) {
                t->m_root = p->m_child[0];
                PageFree(t, p);
            }
            return 0;
        }
        up = p->m_next;
        for (k = 0; k < up->m_n; k++)
            if (t->m_cmp(key, KEY(up, k)) > 0)
                break;
        if (k < up->m_n && up->m_child[k + 1] && up->m_child[k + 1]->m_n + p->m_n >= t->m_max) {
            // borrow from the page on the right
            q = up->m_child[k + 1];
            q->m_n += p->m_n - t->m_order;
            memcpy(KEY(p, p->m_n), KEY(up, k), t->m_keySize);
            p->m_data[p->m_n] = up->m_data[k];
            p->m_child[p->m_n + 1] = q->m_child[0];
            if (q->m_child[0])
                q->m_child[0]->m_next = p;
            p->m_n++;
            for (j = 0; p->m_n < t->m_order; j++) {
                memcpy(KEY(p, p->m_n), KEY(q, j), t->m_keySize);
                p->m_data[p->m_n] = q->m_data[j];
                p->m_child[p->m_n + 1] = q->m_child[j + 1];
                if (q->m_child[j + 1])
                    q->m_child[j + 1]->m_next = p;
                p->m_n++;
            }
            memcpy(KEY(up, k), KEY(q, j), t->m_keySize);
            up->m_data[k] = q->m_data[j];
            q->m_child[0] = q->m_child[j + 1];
            for (i = 0; i < q->m_n; i++) {
                memcpy(KEY(q, i), KEY(q, j + i + 1), t->m_keySize);
                q->m_data[i] = q->m_data[j + i + 1];
                q->m_child[i + 1] = q->m_child[j + i + 2];
            }
            return 0;
        }
        if (k > 0 && up->m_child[k - 1] && up->m_child[k - 1]->m_n + p->m_n >= t->m_max) {
            // borrow from the page on the left
            k--;
            d = t->m_order - p->m_n;
            for (j = p->m_n - 1; j >= 0; j--) {
                memcpy(KEY(p, j + d), KEY(p, j), t->m_keySize);
                p->m_data[j + d] = p->m_data[j];
                p->m_child[j + d + 1] = p->m_child[j + 1];
            }
            d--;
            memcpy(KEY(p, d), KEY(up, k), t->m_keySize);
            p->m_data[d] = up->m_data[k];
            p->m_child[d + 1] = p->m_child[0];
            q = up->m_child[k];
            while (d > 0) {
                d--;
                q->m_n--;
                memcpy(KEY(p, d), KEY(q, q->m_n), t->m_keySize);
                p->m_data[d] = q->m_data[q->m_n];
                p->m_child[d + 1] = q->m_child[q->m_n + 1];
                if (p->m_child[d + 1])
                    p->m_child[d + 1]->m_next = p;
            }
            q->m_n--;
            memcpy(KEY(up, k), KEY(q, q->m_n), t->m_keySize);
            up->m_data[k] = q->m_data[q->m_n];
            p->m_child[0] = q->m_child[q->m_n + 1];
            if (p->m_child[0])
                p->m_child[0]->m_next = p;
            p->m_n = t->m_order;
            return 0;
        }
        if (k < up->m_n && up->m_child[k + 1]) {
            // move everything of the right page into p
            q = up->m_child[k + 1];
            memcpy(KEY(p, p->m_n), KEY(up, k), t->m_keySize);
            p->m_data[p->m_n] = up->m_data[k];
            p->m_child[p->m_n + 1] = q->m_child[0];
            if (q->m_child[0])
                q->m_child[0]->m_next = p;
            p->m_n++;
            for (j = 0; j < q->m_n; j++) {
                memcpy(KEY(p, p->m_n), KEY(q, j), t->m_keySize);
                p->m_data[p->m_n] = q->m_data[j];
                p->m_child[p->m_n + 1] = q->m_child[j + 1];
                if (q->m_child[j + 1])
                    q->m_child[j + 1]->m_next = p;
                p->m_n++;
            }
        } else {
            // move everything of p into the left page
            k--;
            q = up->m_child[k];
            memcpy(KEY(q, q->m_n), KEY(up, k), t->m_keySize);
            q->m_data[q->m_n] = up->m_data[k];
            q->m_child[q->m_n + 1] = p->m_child[0];
            if (p->m_child[0])
                p->m_child[0]->m_next = q;
            q->m_n++;
            for (j = 0; j < p->m_n; j++) {
                memcpy(KEY(q, q->m_n), KEY(p, j), t->m_keySize);
                q->m_data[q->m_n] = p->m_data[j];
                q->m_child[q->m_n + 1] = p->m_child[j + 1];
                if (p->m_child[j + 1])
                    p->m_child[j + 1]->m_next = q;
                q->m_n++;
            }
        }
        p = up;
        i = k;
        memcpy(key, KEY(p, i), t->m_keySize);
    }
}

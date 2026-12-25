// logs.dll: B-tree insert.
#include <string.h>

struct s_BPage {
    s_BPage *m_next;            // +0x00  the parent page, 0 for the root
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
    int m_10;                   // +0x10
    s_BPage *m_freePage;        // +0x14
    int m_keySize;              // +0x18
    void *m_tmp;                // +0x1c
    BCMP m_cmp;                 // +0x20
    BADD m_add;                 // +0x24
    BADD m_find;                // +0x28
    BADD m_remove;              // +0x2c
    BFREE m_free;               // +0x30
};

s_BPage *LOG_100018f0(s_BTree *t); // 0x100018f0

#define KEY(page, i) ((page)->m_keys + t->m_keySize * (i))

// Inserts key with the value v; pages are sorted downwards, full pages are split towards the root.
// STUB: LOGS 0x10001370 zero register and search loop layout differ; emutest WEAK, reread
int LOG_10001370(s_BTree *t, void *key, void *v)
{
    s_BPage *p = t->m_root;
    if (!p) {
        t->m_root = LOG_100018f0(t);
        t->m_root->m_next = 0;
        t->m_root->m_n = 1;
        memcpy(t->m_root->m_keys, key, t->m_keySize);
        t->m_root->m_child[0] = 0;
        t->m_root->m_child[1] = 0;
        t->m_root->m_data[0] = t->m_add(0, v);
        return 0;
    }

    int pos = 0;
    int i = 0;
    for (;;) {
        int c = t->m_cmp(key, KEY(p, i));
        if (c == 0) {
            p->m_data[i] = t->m_add(p->m_data[i], v);
            return 0;
        }
        s_BPage *child;
        if (c > 0) {
            child = p->m_child[i];
        } else {
            i++;
            pos = i;
            if (i != p->m_n)
                continue;
            child = p->m_child[i];
        }
        if (!child)
            break;
        p = child;
        pos = 0;
        i = 0;
    }

    memcpy(t->m_tmp, key, t->m_keySize);
    key = t->m_tmp;
    v = t->m_add(0, v);
    s_BPage *right = 0;

    while (p->m_n == t->m_max) {
        s_BPage *q = LOG_100018f0(t);
        int j, k;
        if (pos > t->m_order) {
            for (j = t->m_order + 1, k = 0; j < pos; j++, k++) {
                memcpy(KEY(q, k), KEY(p, j), t->m_keySize);
                q->m_child[k + 1] = p->m_child[j + 1];
                if (q->m_child[k + 1])
                    q->m_child[k + 1]->m_next = q;
                q->m_data[k] = p->m_data[j];
            }
            memcpy(KEY(q, k), key, t->m_keySize);
            q->m_child[k + 1] = right;
            if (right)
                right->m_next = q;
            q->m_data[k] = v;
            for (k++; j < t->m_max; j++, k++) {
                memcpy(KEY(q, k), KEY(p, j), t->m_keySize);
                q->m_child[k + 1] = p->m_child[j + 1];
                if (q->m_child[k + 1])
                    q->m_child[k + 1]->m_next = q;
                q->m_data[k] = p->m_data[j];
            }
        } else {
            for (j = t->m_order, k = 0; j < t->m_max; j++, k++) {
                memcpy(KEY(q, k), KEY(p, j), t->m_keySize);
                q->m_child[k + 1] = p->m_child[j + 1];
                if (q->m_child[k + 1])
                    q->m_child[k + 1]->m_next = q;
                q->m_data[k] = p->m_data[j];
            }
            for (j = t->m_order; j > pos; j--) {
                memcpy(KEY(p, j), KEY(p, j - 1), t->m_keySize);
                p->m_child[j + 1] = p->m_child[j];
                p->m_data[j] = p->m_data[j - 1];
            }
            memcpy(KEY(p, pos), key, t->m_keySize);
            p->m_child[pos + 1] = right;
            p->m_data[pos] = v;
        }
        p->m_n = t->m_order;
        q->m_n = t->m_order;
        q->m_next = p->m_next;
        q->m_child[0] = p->m_child[t->m_order + 1];
        if (q->m_child[0])
            q->m_child[0]->m_next = q;
        memcpy(key, KEY(p, t->m_order), t->m_keySize);
        v = p->m_data[t->m_order];
        right = q;
        if (p == t->m_root) {
            s_BPage *r = LOG_100018f0(t);
            r->m_next = 0;
            memcpy(r->m_keys, key, t->m_keySize);
            r->m_child[0] = t->m_root;
            r->m_child[1] = q;
            r->m_data[0] = v;
            r->m_n = 1;
            t->m_root->m_next = r;
            t->m_root = r;
            q->m_next = r;
            return 0;
        }
        p = p->m_next;
        for (pos = 0; pos < p->m_n; pos++)
            if (t->m_cmp(key, KEY(p, pos)) > 0)
                break;
    }

    for (int j = p->m_n; j > pos; j--) {
        memcpy(KEY(p, j), KEY(p, j - 1), t->m_keySize);
        p->m_child[j + 1] = p->m_child[j];
        p->m_data[j] = p->m_data[j - 1];
    }
    memcpy(KEY(p, pos), key, t->m_keySize);
    p->m_child[pos + 1] = right;
    p->m_data[pos] = v;
    p->m_n++;
    return 0;
}

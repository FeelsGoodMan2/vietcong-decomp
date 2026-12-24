#include <windows.h>
#include <string.h>
#include <stdio.h>

struct s_NOD;
unsigned int ED_fwrite(const void *p, unsigned int size, unsigned int n, FILE *f);  // 0x101d6b24

struct s_GAM_tree58;
int GAM_Tree58Find(s_GAM_tree58 *p);                    // 0x1004a260
struct s_ED_nod;
int GAM_1008f250(FILE *f, s_ED_nod *n);                 // 0x1008f250

struct s_ED_nod {
    s_ED_nod *m_0;              // parent
    int _04[21];
    unsigned char m_58;
    int _5c[8];
    int m_7c;                   // type
    int _80[6];
    int m_98;
};

class s_GAM_hobj {
public:
    void Prop(int a, s_NOD *e, void *data);             // 0x1003ba50
    char *m_0;                  // name
    int m_4;
    s_ED_nod *m_8;
};

struct s_GAM_hent {
    int m_0;
    s_ED_nod *m_4;
};

extern s_GAM_hobj **g_1022fc94;
extern s_GAM_hent *g_1022fc9c;
extern unsigned int g_1022fca0;
extern void *g_1022fc90;
extern HANDLE g_1077774c;

// STUB: GAME 0x1008f6b0 frame and register assignment, logic complete
int GAM_1008f6b0(FILE *f)
{
    int *list = (int *)HeapAlloc(g_1077774c, 0, g_1022fca0 * 4);
    unsigned int count = 0;
    for (unsigned int i = 0; i < g_1022fca0; i++) {
        s_ED_nod *n = g_1022fc9c[i].m_4;
        int idx;
        if (n) {
            if (n->m_58 & 8)
                idx = n->m_98;
            else if (n->m_0)
                idx = GAM_Tree58Find((s_GAM_tree58 *)n->m_0);
            else
                idx = -1;
        } else
            idx = g_1022fc9c[i].m_0;
        s_GAM_hobj *o = g_1022fc94[idx];
        if (o) {
            s_ED_nod *d = o->m_8;
            if (d) {
                if (d->m_7c == 0xd && !d->m_0->m_0)
                    continue;
                if (d->m_7c == 0x11)
                    continue;
                unsigned int k;
                for (k = 0; k < count; k++)
                    if (list[k] == idx)
                        break;
                if (k == count)
                    list[count++] = idx;
            }
        }
    }
    if (!count) {
        if (list)
            HeapFree(g_1077774c, 0, list);
        return 0;
    }

    for (unsigned int a = 0; a < count - 1; a++) {
        unsigned int best = a;
        for (unsigned int j = a + 1; j < count; j++) {
            s_ED_nod *p = g_1022fc94[list[best]]->m_8->m_0;
            if (p) {
                s_ED_nod *t = g_1022fc94[list[j]]->m_8;
                for (; p; p = p->m_0)
                    if (p == t) {
                        best = j;
                        break;
                    }
            }
        }
        int tmp = list[best];
        int cur = list[a];
        list[a] = tmp;
        list[best] = cur;
    }

    if (ED_fwrite(&count, 1, 4, f) < 4)
        goto fail;
    {
        for (unsigned int i = 0; i < count; i++) {
            int idx = list[i];
            char *name = g_1022fc94[idx]->m_0;
            int v;
            if (!name) {
                v = 0;
                if (ED_fwrite(&v, 1, 4, f) < 4)
                    goto fail;
            } else {
                v = strlen(name) + 1;
                if (ED_fwrite(&v, 1, 4, f) < 4)
                    goto fail;
                if ((unsigned int)v > ED_fwrite(g_1022fc94[idx]->m_0, 1, v, f))
                    goto fail;
            }
            switch (g_1022fc94[idx]->m_8->m_7c) {
            case 0:
                v = 0;
                break;
            case 7:
                v = 2;
                break;
            case 8:
                v = 3;
                break;
            case 10:
                v = 6;
                break;
            case 9:
                v = 4;
                break;
            case 16:
                v = 10;
                break;
            case 6:
                v = 1;
                break;
            case 19:
                v = 14;
                break;
            case 0x102:
                v = 8;
                break;
            case 0x101:
                v = 5;
                break;
            case 0x103:
                v = 11;
                break;
            case 0x104:
                v = 12;
                break;
            case 0x105:
                v = 13;
                break;
            case 0x106:
                v = 15;
                break;
            default:
                goto fail;
            }
            if (ED_fwrite(&v, 1, 4, f) < 4)
                goto fail;
            s_ED_nod *parent = g_1022fc94[idx]->m_8->m_0;
            if (parent != g_1022fc90)
                g_1022fc94[idx]->Prop(0x34, 0, g_1022fc90);
            if (!GAM_1008f250(f, g_1022fc94[idx]->m_8))
                goto fail;
            if (parent != g_1022fc90)
                g_1022fc94[idx]->Prop(0x34, 0, parent);
            unsigned int num = count + 1;
            for (unsigned int k = 0; k < i; k++)
                if (g_1022fc94[list[k]]->m_8 == g_1022fc94[idx]->m_8->m_0) {
                    num = k + 1;
                    break;
                }
            if (ED_fwrite(&num, 1, 4, f) < 4)
                goto fail;
        }
    }
    if (list)
        HeapFree(g_1077774c, 0, list);
    return 1;

fail:
    if (list)
        HeapFree(g_1077774c, 0, list);
    return 0;
}

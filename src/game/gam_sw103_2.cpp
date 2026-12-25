// Scene loading: the list of BES files an .sco file uses, and its entity slots.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct s_NOD;
extern HANDLE g_1077774c;
#define GALLOC(n) HeapAlloc(g_1077774c, 0, n)
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }

__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) int COM_TXT_strings_same_len(char *a, char *b, unsigned long n);
__declspec(dllimport) void COM_TXT_leave_filename(char *s);

struct s_ED_slot { char *m_0; void *m_4; s_NOD *m_8; };
class c_ED_ent_list {
public:
    s_NOD *LoadBES(char *name);                     // 0x10049fb0
    unsigned int AddSlot(unsigned int idx);         // 0x1004a860
    int _00[9];
    s_ED_slot **m_24;
};
extern c_ED_ent_list g_1022fc70;
extern unsigned int g_1054eec4;                     // version of the scene file
extern char g_10778474[];                           // directory of the add-on

inline void ED_FreeNames(char **names, unsigned int *lens, unsigned int last)
{
    for (unsigned int i = 0; i <= last; i++)
        GFREE(names[i])
    if (names)
        HeapFree(g_1077774c, 0, names);
    if (lens)
        HeapFree(g_1077774c, 0, lens);
}

// STUB: GAME 0x100819e0 register and scheduling differences around the strcpy, logic complete
int ED_SCN2_LoadEntities(char *data, int flags)
{
    char *start = data;
    unsigned int num = *(unsigned int *)data;
    data += 4;
    char **names = (char **)GALLOC(num * 4);
    unsigned int *lens = (unsigned int *)GALLOC(num * 4);
    unsigned int rootLen = strlen(g_10778474);
    unsigned int i;

    for (i = 0; i < num; i++) {
        unsigned int len = *(unsigned int *)data;
        data += 4;
        lens[i] = len;
        names[i] = (char *)GALLOC(len + 1);
        memcpy(names[i], data, len);
        names[i][len] = 0;
        data += len;
        if (g_1054eec4 >= 0xff000006 && !(unsigned char)(flags & 1) && !((names[i][0] == 'G' || names[i][0] == 'g') && names[i][1] == '\\')
            && !COM_TXT_strings_same_len(g_10778474, names[i], rootLen)) {
            // absolute path of another installation: keep what follows the second backslash
            char *s = names[i];
            int n = 0;
            for (; *s; s++) {
                if (*s == '\\') {
                    n++;
                    if (n == 2) {
                        char path[512];
                        sprintf(path, "%s%s", g_10778474, s);
                        if (BF_FileExist(path)) {
                            GFREE(names[i])
                            lens[i] = strlen(path);
                            names[i] = (char *)GALLOC(lens[i] + 1);
                            strcpy(names[i], path);
                        }
                        goto check;
                    }
                }
            }
            COM_TXT_leave_filename(names[i]);
        }
    check:
        if (!BF_FileExist(names[i])) {
            ED_FreeNames(names, lens, i);
            return 0;
        }
        if (!g_1022fc70.LoadBES(names[i])) {
            ED_FreeNames(names, lens, i);
            return 0;
        }
    }

    unsigned int slots = *(unsigned int *)data;
    data += 4;
    for (i = 0; i < slots; i++) {
        unsigned int id = *(unsigned int *)data;
        data += 4;
        g_1022fc70.AddSlot(id);
        g_1022fc70.m_24[id]->m_8 = 0;
        g_1022fc70.m_24[id]->m_4 = 0;
        unsigned int k = *(unsigned int *)data;
        data += 4;
        if (k < num) {
            g_1022fc70.m_24[id]->m_0 = (char *)GALLOC(lens[k] + 1);
            memcpy(g_1022fc70.m_24[id]->m_0, names[k], lens[k]);
            g_1022fc70.m_24[id]->m_0[lens[k]] = 0;
        } else
            g_1022fc70.m_24[id]->m_0 = 0;
    }
    for (i = 0; i < num; i++)
        GFREE(names[i])
    if (names)
        HeapFree(g_1077774c, 0, names);
    if (lens)
        HeapFree(g_1077774c, 0, lens);
    return data - start;
}

// Worker 71: modules of a process that export a symbol (psapi on NT, toolhelp on Win9x).
#include <windows.h>
#include <tlhelp32.h>
#include <string.h>

int GAM_GetExport(char *base, char *name, void **out, int undec);    // 0x1001f2a0
void *GAM_101d5acf(unsigned int size);              // 0x101d5acf
void GAM_101d59e6(void *p);                         // 0x101d59e6
extern char g_102217f8[];

typedef BOOL (WINAPI *t_EnumModules)(HANDLE, HMODULE *, DWORD, DWORD *);
typedef HANDLE (WINAPI *t_Snapshot)(DWORD, DWORD);
typedef BOOL (WINAPI *t_Module32)(HANDLE, MODULEENTRY32 *);

static __forceinline int ImagesNT(HANDLE process, char *name, void ***images, unsigned int *num)
{
    void **list;
    void *addr;
    int n;
    HMODULE mods[1024];
    DWORD needed;
    HINSTANCE lib = LoadLibraryA("psapi.dll");
    if (!lib) {
        strcpy(g_102217f8, "get_process_export_symbol_images_NT(): Cannot load 'psapi.dll'.");
        return -8;
    }
    t_EnumModules pEnum = (t_EnumModules)GetProcAddress(lib, "EnumProcessModules");
    if (!pEnum) {
        FreeLibrary(lib);
        strcpy(g_102217f8, "get_process_export_symbol_images_NT(): Cannot get address of routine 'EnumPrcessModules()'.");
        return -9;
    }
    if (!pEnum(process, mods, sizeof(mods), &needed)) {
        FreeLibrary(lib);
        strcpy(g_102217f8, "get_process_export_symbol_images_NT(): Cannot enumerate process modules.");
        return -10;
    }
    needed >>= 2;
    n = 0;
    for (unsigned int i = 0; i < needed; i++) {
        if (!GAM_GetExport((char *)mods[i], name, &addr, 1)) {
            if (!n) {
                list = (void **)GAM_101d5acf(sizeof(void *));
                if (!list) {
                    FreeLibrary(lib);
                    strcpy(g_102217f8, "get_process_export_symbol_images_NT(): Out of memory.");
                    return -1;
                }
                list[0] = mods[i];
                n = 1;
            } else {
                void **p = (void **)GAM_101d5acf(n * sizeof(void *) + sizeof(void *));
                if (!p) {
                    FreeLibrary(lib);
                    strcpy(g_102217f8, "get_process_export_symbol_images_NT(): Out of memory.");
                    return -1;
                }
                memcpy(p, list, n * sizeof(void *));
                p[n] = mods[i];
                GAM_101d59e6(list);
                list = p;
                n++;
            }
        }
    }
    if (num)
        *num = n;
    if (n > 0) {
        if (images) {
            *images = list;
            FreeLibrary(lib);
            return 0;
        }
        GAM_101d59e6(list);
    }
    FreeLibrary(lib);
    return 0;
}

static __forceinline int Images98(DWORD pid, char *name, void ***images, unsigned int *num)
{
    void **list;
    void *addr;
    int n;
    MODULEENTRY32 me;
    HINSTANCE lib = LoadLibraryA("kernel32.dll");
    if (!lib) {
        strcpy(g_102217f8, "get_process_export_symbol_images_98(): Cannot load 'kernel32.dll'.");
        return -8;
    }
    t_Snapshot pSnap = (t_Snapshot)GetProcAddress(lib, "CreateToolhelp32Snapshot");
    if (!pSnap) {
        FreeLibrary(lib);
        strcpy(g_102217f8, "get_process_export_symbol_images_98(): Cannot get address of routine 'CreateToolhelp32Snapshot()'.");
        return -9;
    }
    t_Module32 pFirst = (t_Module32)GetProcAddress(lib, "Module32First");
    if (!pFirst) {
        FreeLibrary(lib);
        strcpy(g_102217f8, "get_process_export_symbol_images_98(): Cannot get address of routine 'Module32First()'.");
        return -9;
    }
    t_Module32 pNext = (t_Module32)GetProcAddress(lib, "Module32Next");
    if (!pNext) {
        FreeLibrary(lib);
        strcpy(g_102217f8, "get_process_export_symbol_images_98(): Cannot get address of routine 'Module32Next()'.");
        return -9;
    }
    memset(&me, 0, sizeof(me));
    me.dwSize = sizeof(me);
    HANDLE snap = pSnap(TH32CS_SNAPMODULE, pid);
    n = 0;
    BOOL more = pFirst(snap, &me);
    while (more) {
            if (!GAM_GetExport((char *)me.modBaseAddr, name, &addr, 1)) {
                if (!n) {
                    list = (void **)GAM_101d5acf(sizeof(void *));
                    if (!list) {
                        FreeLibrary(lib);
                        strcpy(g_102217f8, "get_process_export_symbol_images_98(): Out of memory.");
                        return -1;
                    }
                    list[0] = me.modBaseAddr;
                    n = 1;
                } else {
                    void **p = (void **)GAM_101d5acf(n * sizeof(void *) + sizeof(void *));
                    if (!p) {
                        FreeLibrary(lib);
                        strcpy(g_102217f8, "get_process_export_symbol_images_98(): Out of memory.");
                        return -1;
                    }
                    memcpy(p, list, n * sizeof(void *));
                    p[n] = me.modBaseAddr;
                    GAM_101d59e6(list);
                    list = p;
                    n++;
                }
            }
            more = pNext(snap, &me);
    }
    CloseHandle(snap);
    if (num)
        *num = n;
    if (n > 0) {
        if (images) {
            *images = list;
            FreeLibrary(lib);
            return 0;
        }
        GAM_101d59e6(list);
    }
    FreeLibrary(lib);
    return 0;
}

// FUNCTION: GAME 0x1001f930
int GAM_1001f930(HANDLE process, DWORD pid, char *name, void ***images, unsigned int *num)
{
    int res = ImagesNT(process, name, images, num);
    if (res == -8)
        res = Images98(pid, name, images, num);
    return res;
}

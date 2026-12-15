// pdcs.dll - texture database (.tex directory files loaded by the driver).
#ifndef PDCS_TEXDB_H
#define PDCS_TEXDB_H

// logs.dll
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode);
__declspec(dllimport) void BF_FileClose(void *file);
__declspec(dllimport) unsigned long BF_FileRead(void *file, void *buf, unsigned long size);

// SIZE 0x10
struct TEXentry {
    char *name;                     // +0x00
    int m_04;                       // +0x04 index into TEXdb::m_names or -1
    int m_08;                       // +0x08 index into TEXdb::m_names or -1
    int m_0c;                       // +0x0c
};

// SIZE 0x10
class TEXdir {
public:
    void Read(void *file);          // 0x10002e30

    // Name of the entry stored for (level, sublevel, variant); index -1 = none.
    const char *FindEntry(int level, int sublevel, int variant) const
    {
        for (unsigned int i = 0; i < m_numEntries; i++) {
            if (m_entries[i].m_04 == level && m_entries[i].m_08 == sublevel && m_entries[i].m_0c == variant)
                return m_entries[i].name;
        }
        return NULL;
    }

    char *m_name;                   // +0x00
    int m_nameLen;                  // +0x04
    unsigned int m_numEntries;      // +0x08
    TEXentry *m_entries;            // +0x0c
};

#define TEXDB_MAX_NAMES 0x200

// SIZE 0x1010 (allocated with HeapAlloc and zeroed, no constructor)
class TEXdb {
public:
    int AddName(const char *name, int insert);  // 0x10002f20
    TEXdir *FindDir(const char *name, int *pos); // 0x10003140
    void Close();                   // 0x10003280
    int Load(const char *name);     // 0x10003380

    unsigned int m_numDirs;         // +0x000
    unsigned int m_maxDirs;         // +0x004
    TEXdir *m_dirs;                 // +0x008
    unsigned int m_numNames;        // +0x00c
    char *m_names[TEXDB_MAX_NAMES]; // +0x010
    int m_nameLens[TEXDB_MAX_NAMES]; // +0x810
};

#endif

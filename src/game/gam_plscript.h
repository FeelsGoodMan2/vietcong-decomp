// Per-player mission script (c_GAM_PlScript).
#ifndef GAME_GAM_PLSCRIPT_H
#define GAME_GAM_PLSCRIPT_H

#include <logs.h>

// Message codes passed to player scripts.
#define SC_P_MES_HIT        1
#define SC_P_MES_EVENT      2
#define SC_P_MES_KILLED     7
#define SC_P_MES_SHOTAROUND 8
#define SC_P_MES_GOTO_PC    9

#define GAM_PLSCRIPT_MESSAGES 16

// Block passed to the script's ScriptMain.
// SIZE 0x1c
struct s_SC_P_info {
    unsigned long mes;              // +0x00
    unsigned long param1;           // +0x04
    unsigned long param2;           // +0x08
    unsigned long param3;           // +0x0c
    float elapsed_time;             // +0x10
    unsigned long pl_id;            // +0x14
    float next_exe_time;            // +0x18
};

struct s_GAM_shot {
    unsigned char _000[0x10c];
    unsigned long m_shooter;        // +0x10c
};

class c_GAM_PlScript {
public:
    void Hit(void *by);                             // 0x101aa6a0
    void Kill(void *by);                            // 0x101aa770
    void ShotAround(s_GAM_shot *shot);              // 0x101aa840
    unsigned long GotoPC();                         // 0x101aa910
    void Message(unsigned long param1, unsigned long param2); // 0x101aa9d0
    int DoTick();                                   // 0x101aaa10
    void TimeTick(float dt);

    int m_disabled;                 // +0x00
    unsigned long _04;
    float m_elapsed;                // +0x08
    int m_script;                   // +0x0c
    float m_nextExe;                // +0x10
    float m_14;                     // +0x14
    unsigned long m_param3;         // +0x18
    unsigned int m_numMessages;     // +0x1c
    unsigned long m_mesParam1[GAM_PLSCRIPT_MESSAGES]; // +0x20
    unsigned long m_mesParam2[GAM_PLSCRIPT_MESSAGES]; // +0x60
};

unsigned long GAM_1014b590(void *pl);               // 0x1014b590

#endif

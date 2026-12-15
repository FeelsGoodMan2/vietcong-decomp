// Per-player mission script (c_GAM_PlScript).
#include "gam_plscript.h"

// Each script call is bracketed by two exception-handler markers.
#define GAM_EXCP_MARK(id)        \
    COM_EXCP_SetProc(0, (id));   \
    COM_EXCP_SetProc(7, (id))

// FUNCTION: GAME 0x101aa6a0
void c_GAM_PlScript::Hit(void *by)
{
    if (m_disabled)
        return;
    s_SC_P_info info;
    info.mes = SC_P_MES_HIT;
    info.param1 = GAM_1014b590(by);
    info.param3 = m_param3;
    info.elapsed_time = m_elapsed;
    info.pl_id = 0;
    info.next_exe_time = m_nextExe;
    GAM_EXCP_MARK(0x63d6dc);
    void *ok = SCR_ExecScript(m_script, &info);
    GAM_EXCP_MARK(0x63d6dd);
    if (!ok)
        COM_message("c_GAM_PlScript::Hit: %s", SCR_GetExecError(m_script));
    m_param3 = info.param3;
    m_nextExe = info.next_exe_time;
    m_14 = info.next_exe_time;
}

// FUNCTION: GAME 0x101aa770
void c_GAM_PlScript::Kill(void *by)
{
    if (m_disabled)
        return;
    s_SC_P_info info;
    info.mes = SC_P_MES_KILLED;
    info.param1 = GAM_1014b590(by);
    info.param3 = m_param3;
    info.elapsed_time = m_elapsed;
    info.pl_id = 0;
    info.next_exe_time = m_nextExe;
    GAM_EXCP_MARK(0x63d6de);
    void *ok = SCR_ExecScript(m_script, &info);
    GAM_EXCP_MARK(0x63d6df);
    if (!ok)
        COM_message("c_GAM_PlScript::Kill: %s", SCR_GetExecError(m_script));
    m_param3 = info.param3;
    m_nextExe = info.next_exe_time;
    m_14 = info.next_exe_time;
}

// FUNCTION: GAME 0x101aa840
void c_GAM_PlScript::ShotAround(s_GAM_shot *shot)
{
    if (m_disabled)
        return;
    s_SC_P_info info;
    info.mes = SC_P_MES_SHOTAROUND;
    info.param3 = m_param3;
    info.elapsed_time = m_elapsed;
    info.pl_id = 0;
    info.next_exe_time = m_nextExe;
    info.param1 = shot->m_shooter;
    GAM_EXCP_MARK(0x63d6e0);
    void *ok = SCR_ExecScript(m_script, &info);
    GAM_EXCP_MARK(0x63d6e1);
    if (!ok)
        COM_message("c_GAM_PlScript::ShotAround: %s", SCR_GetExecError(m_script));
    m_param3 = info.param3;
    m_nextExe = info.next_exe_time;
    m_14 = info.next_exe_time;
}

// FUNCTION: GAME 0x101aa910
unsigned long c_GAM_PlScript::GotoPC()
{
    if (m_disabled)
        return 0;
    s_SC_P_info info;
    info.mes = SC_P_MES_GOTO_PC;
    info.param3 = m_param3;
    info.elapsed_time = m_elapsed;
    info.pl_id = 0;
    info.next_exe_time = m_nextExe;
    info.param1 = 0;
    GAM_EXCP_MARK(0x63d6f4);
    void *ok = SCR_ExecScript(m_script, &info);
    GAM_EXCP_MARK(0x63d6f5);
    if (!ok)
        COM_message("c_GAM_PlScript::GotoPC: %s", SCR_GetExecError(m_script));
    m_param3 = info.param3;
    m_nextExe = info.next_exe_time;
    m_14 = info.next_exe_time;
    return info.param1;
}

// FUNCTION: GAME 0x101aa9d0
void c_GAM_PlScript::Message(unsigned long param1, unsigned long param2)
{
    if (m_numMessages == GAM_PLSCRIPT_MESSAGES) {
        COM_message("c_GAM_PlScript::Message() failed - list full");
        return;
    }
    m_mesParam1[m_numMessages] = param1;
    m_mesParam2[m_numMessages] = param2;
    m_numMessages++;
}

// STUB: GAME 0x101aaa10
// Same code, but VC6 keeps the constant 0 for pl_id in a register across the
// loop (and rotates the loop) where the original stores an immediate.
int c_GAM_PlScript::DoTick()
{
    s_SC_P_info info;
    int ret = m_numMessages > 0;
    for (unsigned int i = 0; i < m_numMessages; i++) {
        info.param1 = m_mesParam1[i];
        info.param2 = m_mesParam2[i];
        info.mes = SC_P_MES_EVENT;
        info.param3 = m_param3;
        info.elapsed_time = m_elapsed;
        info.pl_id = 0;
        info.next_exe_time = m_nextExe;
        GAM_EXCP_MARK(0x63d6ea);
        void *ok = SCR_ExecScript(m_script, &info);
        GAM_EXCP_MARK(0x63d6eb);
        if (!ok)
            COM_message("c_GAM_PlScript::DoTick: SC_P_MES_EVENT: %s", SCR_GetExecError(m_script));
        m_param3 = info.param3;
        m_nextExe = info.next_exe_time;
        m_14 = info.next_exe_time;
    }
    m_numMessages = 0;
    return ret;
}

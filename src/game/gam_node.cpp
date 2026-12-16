// game.dll - c_GAM_node helpers kept out of line.
#include <windows.h>
#include <logs.h>
#include "gam_obj.h"

// FUNCTION: GAME 0x10003170
void c_GAM_node::MarkDirty() { m_flags |= 0x10; }

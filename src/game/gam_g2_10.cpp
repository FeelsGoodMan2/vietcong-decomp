// Paint method of the Join Game dialog (vtable 0x101e89cc, slot +0x20). The analysis had it glued to the jump table of 0x10104670.
#include <windows.h>

class c_GUI_canvas {
public:
    void SetColor(int c);                           // 0x100060f0
    void Frame(RECT *r, int c);                     // 0x10005ba0
};

class c_GAM_joinDlg {
public:
    virtual void V00();
    void Flush(RECT *r);                            // 0x10001a20
    void OnPaint();

    int _04[2];
    RECT m_0c;
    c_GUI_canvas *m_1c;
    int _20[12];
    int m_50;
    int _54;
    int m_58;
};

// FUNCTION: GAME 0x10104be0
void c_GAM_joinDlg::OnPaint()
{
    m_1c->SetColor(m_58);
    m_1c->Frame(&m_0c, m_50);
    Flush(&m_0c);
}

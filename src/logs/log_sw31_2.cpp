// logs.dll: AVI_PlayAVI (DirectShow movie player).
#define _WIN32_DCOM
#include <windows.h>
#include <objbase.h>
#include <strmif.h>
#include <control.h>

extern HWND g_1106ec58;
extern IBasicVideo *g_1106ec5c;
extern IMediaEvent *g_1106ec60;
extern HINSTANCE g_1106ec64;
extern bool g_1106ec6c;
extern IMediaControl *g_1106ec70;
extern IGraphBuilder *g_1106ec74;
extern IVideoWindow *g_1106ec78;
extern IGraphBuilder *g_1106ec7c;

extern const GUID g_10161588;
extern const GUID g_10161598;
extern const GUID g_101615a8;
extern const GUID g_101615b8;
extern const GUID g_101615c8;
extern const GUID g_101615d8;
extern const GUID g_101615e8;
extern const GUID g_101615f8;

// FUNCTION: LOGS 0x10128b40
void LOG_10128b40()
{
    ULONG r = 1;
    if (g_1106ec5c) {
        g_1106ec5c->Release();
        g_1106ec5c = 0;
    }
    if (g_1106ec74) {
        g_1106ec74->Release();
        g_1106ec74 = 0;
    }
    if (g_1106ec70) {
        r = g_1106ec70->Release();
        g_1106ec70 = 0;
    }
    if (g_1106ec78) {
        r = g_1106ec78->Release();
        g_1106ec78 = 0;
    }
    if (g_1106ec60) {
        r = g_1106ec60->Release();
        g_1106ec60 = 0;
    }
    if (g_1106ec7c) {
        while (r > 0)
            r = g_1106ec7c->Release();
        g_1106ec7c = 0;
    }
    g_1106ec64 = 0;
}

// STUB: LOGS 0x10128bf0 switch compare tail (jne;jmp vs je;jmp)
LRESULT CALLBACK LOG_10128bf0(HWND wnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_CLOSE:
    case WM_RBUTTONDOWN:
quit:
        g_1106ec6c = true;
        break;
    case WM_KEYDOWN:
        if (wp == VK_ESCAPE)
            goto quit;
        break;
    }
    return DefWindowProc(wnd, msg, wp, lp);
}

// FUNCTION: LOGS 0x10128c30
bool LOG_10128c30()
{
    g_1106ec64 = 0;
    g_1106ec7c = 0;
    g_1106ec60 = 0;
    g_1106ec78 = 0;
    g_1106ec74 = 0;
    g_1106ec70 = 0;
    g_1106ec5c = 0;
    g_1106ec58 = 0;
    g_1106ec6c = false;
    HRESULT hr = CoInitializeEx(0, 0);
    if (hr != S_OK && hr != S_FALSE)
        return false;
    if (CoCreateInstance(g_101615c8, 0, 1, g_101615d8, (void **)&g_1106ec7c))
        return false;
    if (g_1106ec7c->QueryInterface(g_101615b8, (void **)&g_1106ec60))
        return false;
    if (g_1106ec7c->QueryInterface(g_101615a8, (void **)&g_1106ec78))
        return false;
    if (g_1106ec7c->QueryInterface(g_10161598, (void **)&g_1106ec74))
        return false;
    WNDCLASS wc;
    wc.style = 3;
    wc.lpszClassName = "Pokot";
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.hCursor = 0;
    wc.hIcon = 0;
    wc.hInstance = g_1106ec64;
    wc.lpszMenuName = 0;
    wc.lpfnWndProc = LOG_10128bf0;
    RegisterClass(&wc);
    g_1106ec58 = CreateWindowEx(8, "Pokot", "Playing movie ...", WS_POPUP, 0, 0, GetSystemMetrics(0),
        GetSystemMetrics(1), 0, 0, g_1106ec64, 0);
    ShowWindow(g_1106ec58, SW_SHOW);
    ShowCursor(0);
    UnregisterClass("Pokot", g_1106ec64);
    return true;
}

// FUNCTION: LOGS 0x10128dc0
int AVI_PlayAVI(char *name)
{
    WCHAR wname[260];
    MSG msg;
    RECT rc;
    long ev = 0, p1, p2;
    bool res = false;
    long w, h;

    g_1106ec64 = GetModuleHandle(0);
    if (!LOG_10128c30()) {
        LOG_10128b40();
        return 0;
    }
    MultiByteToWideChar(0, 0, name, -1, wname, 260);
    HRESULT hr = g_1106ec74->RenderFile(wname, 0);
    if (hr == 0 || hr == 0x40258) {
        g_1106ec78->put_Owner((OAHWND)g_1106ec58);
        g_1106ec78->put_MessageDrain((OAHWND)g_1106ec58);
        g_1106ec78->put_WindowStyle(WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN);
        GetClientRect(g_1106ec58, &rc);
        if (!g_1106ec7c->QueryInterface(g_101615f8, (void **)&g_1106ec5c)) {
            g_1106ec5c->GetVideoSize(&w, &h);
            float sx = (float)rc.right / (float)w;
            float sy = (float)rc.bottom / (float)h;
            if (sx > sy) {
                w = (long)(sy * (float)w);
                h = (long)(sy * (float)h);
            } else {
                w = (long)(sx * (float)w);
                h = (long)(sx * (float)h);
            }
            rc.left = (rc.right - w) >> 1;
            rc.top = (rc.bottom - h) >> 1;
            g_1106ec78->SetWindowPosition(rc.left, rc.top, w, h);
            if (g_1106ec7c->QueryInterface(g_101615e8, (void **)&g_1106ec70) || g_1106ec70->Run()) {
                HCURSOR cur = GetCursor();
                SetCursor(0);
                while (!g_1106ec6c) {
                    g_1106ec60->GetEvent(&ev, &p1, &p2, 1);
                    g_1106ec60->FreeEventParams(ev, p1, p2);
                    if (ev == 1 || ev == 2 || ev == 3)
                        g_1106ec6c = true;
                    if (PeekMessage(&msg, 0, 0, 0, PM_REMOVE)) {
                        TranslateMessage(&msg);
                        DispatchMessage(&msg);
                    }
                }
                SetCursor(cur);
                g_1106ec70->Pause();
                g_1106ec70->Stop();
                IMediaPosition *pos;
                g_1106ec7c->QueryInterface(g_10161588, (void **)&pos);
                pos->put_CurrentPosition(0.0);
                pos->Release();
                CoUninitialize();
                res = true;
            }
        }
    }
    LOG_10128b40();
    CoUninitialize();
    DestroyWindow(g_1106ec58);
    ShowCursor(1);
    return res;
}

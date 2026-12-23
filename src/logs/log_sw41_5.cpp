// logs.dll: script debugger key wait.
struct SDB_LIST {
    int M_1012dce0(int chk); // 0x1012dce0
    int M_1012dd30(int chk); // 0x1012dd30
    int M_1012dd80(int chk); // 0x1012dd80
    int M_1012ddd0(int chk); // 0x1012ddd0
    int M_1012de20(int chk); // 0x1012de20
    int M_1012de70(int chk); // 0x1012de70
    int M_1012dec0(int chk); // 0x1012dec0
    int M_1012e780();        // 0x1012e780
    int M_1012e7c0();        // 0x1012e7c0
    int M_1012e7f0();        // 0x1012e7f0
};

extern SDB_LIST g_1106f940;

// FUNCTION: LOGS 0x1001e3f0
int LOG_1001e3f0(int n)
{
    while (g_1106f940.M_1012dce0(0) == 1) {
    }
    while (g_1106f940.M_1012dd80(0) == 1) {
    }
    for (int i = 0; i <= n; i++) {
        if (!g_1106f940.M_1012e780())
            g_1106f940.M_1012e7c0();
        if (g_1106f940.M_1012de70(1) == 1)
            g_1106f940.M_1012dd30(0);
        else if (g_1106f940.M_1012dec0(0) == 1)
            g_1106f940.M_1012ddd0(0);
        else if (g_1106f940.M_1012de20(0) == 1) {
            g_1106f940.M_1012dce0(0);
            i--;
        }
    }
    int k = 0;
    while (g_1106f940.M_1012e7f0() == 1)
        k++;
    return k - 1;
}

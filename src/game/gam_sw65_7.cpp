// Build the scrambled user file dev\gameu.dat from the text list dev\gameu.txt.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

__declspec(dllimport) void COM_message(char *fmt, ...);

extern char g_107171e8[50][100];
extern char g_106c3a88[50][100];
extern char g_10718958[256];
extern char g_106c77d8[256];

// STUB: GAME 0x100dadb0 second name copy loop increments in another order
void GAM_100dadb0()
{
    FILE *f = fopen("dev\\gameu.txt", "r");
    if (!f)
        return;
    fseek(f, 0, SEEK_END);
    int size = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *buf = new char[size];
    if (buf) {
        fread(buf, size, 1, f);
        int num = 0;
        int i = 0;
        while (i <= size) {
            while (buf[i] != '"') {
                if (i >= size)
                    goto done;
                i++;
            }
            if (i >= size)
                goto done;
            int k;
            for (k = 0; k < 100; k++) {
                i++;
                if (i >= size) {
                    COM_message("GAM_CheckUserFileCreate() : Error - symbol '\"' expected on line ");
                    return;
                }
                char c = buf[i];
                if (c == '"') {
                    g_107171e8[num][k] = 0;
                    k++;
                    i++;
                    for (; k < 100; k++)
                        g_107171e8[num][k] = (char)(rand() % 256);
                    break;
                }
                if (c == '\\') {
                    if (i + 1 > size) {
                        COM_message("GAM_CheckUserFileCreate() : Error - missplaced symbol '\\' on line ");
                        return;
                    }
                    char d = buf[i + 1];
                    if (!d) {
                        COM_message("GAM_CheckUserFileCreate() : Error - missplaced symbol EOS on line ");
                        return;
                    }
                    i++;
                    g_107171e8[num][k] = d;
                } else
                    g_107171e8[num][k] = c;
            }
            while (buf[i] != '"') {
                if (i >= size)
                    goto done;
                i++;
            }
            if (i >= size)
                goto done;
            for (k = 0; k < 100; k++) {
                i++;
                if (i >= size) {
                    COM_message("GAM_CheckUserFileCreate() : Error - symbol '\"' expected on line ");
                    return;
                }
                char c = buf[i];
                if (c == '"') {
                    g_106c3a88[num][k] = 0;
                    k++;
                    i++;
                    for (; k < 100; k++)
                        g_106c3a88[num][k] = (char)(rand() % 256);
                    break;
                }
                if (c == '\\') {
                    if (i + 1 > size) {
                        COM_message("GAM_CheckUserFileCreate() : Error - missplaced symbol '\\' on line ");
                        return;
                    }
                    char d = buf[i + 1];
                    if (!d) {
                        COM_message("GAM_CheckUserFileCreate() : Error - missplaced symbol EOS on line ");
                        return;
                    }
                    i++;
                    g_106c3a88[num][k] = d;
                } else
                    g_106c3a88[num][k] = c;
            }
            num++;
        }
    done:
        int j;
        int k;
        for (j = num; j < 50; j++)
            for (k = 0; k < 100; k++) {
                g_107171e8[j][k] = (char)(rand() % 256);
                g_106c3a88[j][k] = (char)(rand() % 256);
            }
        for (k = 0; k < 256; k++)
            g_10718958[k] = g_106c77d8[k] = (char)k;
        for (k = 0; k < 1000; k++) {
            int a = rand() % 256;
            int b = rand() % 256;
            int t = g_10718958[a];
            g_10718958[a] = g_10718958[b];
            g_10718958[b] = (char)t;
            a = rand() % 256;
            b = rand() % 256;
            t = g_106c77d8[a];
            g_106c77d8[a] = g_106c77d8[b];
            g_106c77d8[b] = (char)t;
        }
        for (j = 0; j < num; j++) {
            for (k = 0; k < 100; k++) {
                if (!g_107171e8[j][k])
                    break;
                g_107171e8[j][k] = g_10718958[g_107171e8[j][k]];
            }
            for (k = 0; k < 100; k++) {
                if (!g_106c3a88[j][k])
                    break;
                g_106c3a88[j][k] = g_106c77d8[g_106c3a88[j][k]];
            }
        }
        SetFileAttributesA("dev\\gameu.dat", FILE_ATTRIBUTE_NORMAL);
        FILE *o = fopen("dev\\gameu.dat", "wb");
        if (o) {
            fwrite(&num, 4, 1, o);
            fwrite(g_107171e8, sizeof(g_107171e8), 1, o);
            fwrite(g_10718958, sizeof(g_10718958), 1, o);
            fwrite(g_106c3a88, sizeof(g_106c3a88), 1, o);
            fwrite(g_106c77d8, sizeof(g_106c77d8), 1, o);
            fclose(o);
        }
        delete buf;
    }
    fclose(f);
}

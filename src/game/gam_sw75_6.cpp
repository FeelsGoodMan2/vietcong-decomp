// keyboard: virtual key code + modifier flags -> character code (US layout)
class c_GUI_root {
public:
    int AddMods(unsigned int k);                    // 0x10011d40
};

// STUB: GAME 0x10011d40 register allocation; every key value replayed with emutest, no difference
int c_GUI_root::AddMods(unsigned int k)
{
    int shift = 0;
    int upper = 0;
    unsigned int ext = k & 0x80000000;
    unsigned int ch = 0;
    if (ext || (k & 0x40000000)) {
        shift = 1;
        upper = 1;
    }
    if (k & 0x800000)
        upper = !upper;
    unsigned short c = (unsigned short)k;
    if (c >= '0' && c <= '9') {
        if (!ext && !(k & 0x40000000))
            return (k & 0xffff0000) | (k & 0xffff) | 0x10000;
        switch (c - '0') {
        case 1:
            ch = '!';
            break;
        case 2:
            ch = '@';
            break;
        case 3:
            ch = '#';
            break;
        case 4:
            ch = '$';
            break;
        case 5:
            ch = '%';
            break;
        case 6:
            ch = '^';
            break;
        case 7:
            ch = '&';
            break;
        case 8:
            ch = '*';
            break;
        case 9:
            ch = '(';
            break;
        case 0:
            ch = ')';
            break;
        }
        return (k & 0xffff0000) | ch | 0x10000;
    }
    if (c >= 'A' && c <= 'Z') {
        if (upper)
            return (k & 0xffff0000) | c | 0x10000;
        return (k & 0xffff0000) | (c + 0x20) | 0x10000;
    }
    if (c >= 0x60 && c <= 0x69 && (k & 0x400000)) {
        switch (c) {
        case 0x61:
            ch = '1';
            break;
        case 0x62:
            ch = '2';
            break;
        case 0x63:
            ch = '3';
            break;
        case 0x64:
            ch = '4';
            break;
        case 0x65:
            ch = '5';
            break;
        case 0x66:
            ch = '6';
            break;
        case 0x67:
            ch = '7';
            break;
        case 0x68:
            ch = '8';
            break;
        case 0x69:
            ch = '9';
            break;
        case 0x60:
            ch = '0';
            break;
        }
        return (k & 0xffff0000) | ch | 0x10000;
    }
    switch (c) {
    case 0x20:
        return (k & 0xffff0000) | ' ' | 0x10000;
    case 0x6a:
        return (k & 0xffff0000) | '*' | 0x10000;
    case 0x6b:
        return (k & 0xffff0000) | '+' | 0x10000;
    case 0x6d:
        return (k & 0xffff0000) | '-' | 0x10000;
    case 0x6f:
        return (k & 0xffff0000) | '/' | 0x10000;
    case 0x6e:
        return (k & 0xffff0000) | ((k & 0x400000) ? 0x1002e : 0x2e);
    case 0xbd:
        return (k & 0xffff0000) | (shift ? '_' : '-') | 0x10000;
    case 0xbb:
        return (k & 0xffff0000) | (shift ? '+' : '=') | 0x10000;
    case 0xdc:
        return (k & 0xffff0000) | (shift ? '|' : '\\') | 0x10000;
    case 0xdb:
        return (k & 0xffff0000) | (shift ? '{' : '[') | 0x10000;
    case 0xdd:
        return (k & 0xffff0000) | (shift ? '}' : ']') | 0x10000;
    case 0xba:
        return (k & 0xffff0000) | (shift ? ':' : ';') | 0x10000;
    case 0xde:
        return (k & 0xffff0000) | (shift ? '"' : '\'') | 0x10000;
    case 0xbc:
        return (k & 0xffff0000) | (shift ? '<' : ',') | 0x10000;
    case 0xbe:
        return (k & 0xffff0000) | (shift ? '>' : '.') | 0x10000;
    case 0xbf:
        return (k & 0xffff0000) | (shift ? '?' : '/') | 0x10000;
    case 0xc0:
        return (k & 0xffff0000) | (shift ? '~' : '`') | 0x10000;
    }
    return k;
}

#include <unistd.h>
#include <alloca.h>
#include "contracts.h"
#include "utils.h"

int read_line(char *buf, int max_len) {
    int i = 0;
    char c;
    while (i < max_len - 1 && read(STDIN_FILENO, &c, 1) > 0) {
        if (c == '\n') break;
        buf[i++] = c;
    }
    buf[i] = '\0';
    return i;
}

int main() {
    char *buf = (char *)alloca(256);
    while (read_line(buf, 256) > 0) {
        if (*buf == '1') {
            const char *p1 = next_arg(buf);
            const char *p2 = next_arg(p1);
            print_str("GCD: ");
            print_int(gcd(parse_int(p1), parse_int(p2)));
            print_str("\n");
        } else if (*buf == '2') {
            const char *p1 = next_arg(buf);
            const char *p2 = next_arg(p1);
            print_str("Area: ");
            print_float(area(parse_float(p1), parse_float(p2)));
            print_str("\n");
        }
    }
    return 0;
}

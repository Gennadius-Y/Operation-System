#include <unistd.h>
#include <alloca.h>
#include <dlfcn.h>
#include "utils.h"

typedef int (*gcd_func)(int, int);
typedef float (*area_func)(float, float);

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
    const char *lib1 = "./lib1.so";
    const char *lib2 = "./lib2.so";
    int cur = 1;

    void *handle = dlopen(lib1, RTLD_LAZY);
    if (!handle) {
        print_str("Error loading library\n");
        return 1;
    }

    gcd_func gcd = (gcd_func)dlsym(handle, "gcd");
    area_func area = (area_func)dlsym(handle, "area");

    char *buf = (char *)alloca(256);
    while (read_line(buf, 256) > 0) {
        if (*buf == '0') {
            dlclose(handle);
            cur = (cur == 1) ? 2 : 1;
            handle = dlopen((cur == 1) ? lib1 : lib2, RTLD_LAZY);
            if (!handle) {
                print_str("Error switching library\n");
                return 1;
            }
            gcd = (gcd_func)dlsym(handle, "gcd");
            area = (area_func)dlsym(handle, "area");
            print_str("Switched library!\n");
        } else if (*buf == '1') {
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

    dlclose(handle);
    return 0;
}

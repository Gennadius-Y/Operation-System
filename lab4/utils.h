#ifndef UTILS_H
#define UTILS_H

#include <unistd.h>
#include <alloca.h>

void print_str(const char *s) {
    int len = 0;
    while (s[len] != '\0') len++;
    write(STDOUT_FILENO, s, len);
}

void print_int(int n) {
    char *buf = (char *)alloca(32);
    int i = 0;
    if (n == 0) {
        print_str("0");
        return;
    }
    if (n < 0) {
        print_str("-");
        n = -n;
    }
    while (n > 0) {
        buf[i++] = (n % 10) + '0';
        n /= 10;
    }
    while (i > 0) {
        write(STDOUT_FILENO, &buf[--i], 1);
    }
}

void print_float(float f) {
    if (f < 0) {
        print_str("-");
        f = -f;
    }
    int ip = (int)f;
    int fp = (int)((f - ip) * 100.0f + 0.5f);
    if (fp >= 100) {
        ip++;
        fp -= 100;
    }
    print_int(ip);
    print_str(".");
    if (fp < 10) print_str("0");
    print_int(fp);
}

int parse_int(const char *s) {
    int res = 0, sign = 1;
    while (*s == ' ') s++;
    if (*s == '-') { sign = -1; s++; }
    while (*s >= '0' && *s <= '9') {
        res = res * 10 + (*s - '0');
        s++;
    }
    return res * sign;
}

float parse_float(const char *s) {
    float res = 0.0f, frac = 0.1f, sign = 1.0f;
    while (*s == ' ') s++;
    if (*s == '-') { sign = -1.0f; s++; }
    while (*s >= '0' && *s <= '9') {
        res = res * 10.0f + (*s - '0');
        s++;
    }
    if (*s == '.' || *s == ',') {
        s++;
        while (*s >= '0' && *s <= '9') {
            res += (*s - '0') * frac;
            frac *= 0.1f;
            s++;
        }
    }
    return res * sign;
}

const char* next_arg(const char *s) {
    while (*s == ' ') s++;
    while (*s != ' ' && *s != '\0' && *s != '\n' && *s != '\r') s++;
    while (*s == ' ') s++;
    return s;
}

#endif

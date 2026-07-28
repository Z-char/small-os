#include "common.h"

void putchar(char ch);
void print_int(int x, const uint32_t base);
void print_string(const char* str);
void print_uint(uint32_t x, const uint32_t base);

void printf(const char *fmt, ...) {
    const char *ptr = fmt;

    va_list args;
    va_start(args, fmt);

    while (*ptr != '\0') {
        if (*ptr != '%') {
            putchar(*ptr);
            ptr++;
            continue;
        }

        ptr++;

        if (*ptr == '\0') {
            putchar('%');
            break;
        }

        switch (*ptr) {
            case 'u': {
                unsigned int x = va_arg(args, unsigned int);
                print_uint((uint32_t)x, DEC_BASE);
                break;
            }

            case 'd': {
                int x = va_arg(args, int);
                print_int(x, DEC_BASE);
                break;
            }

            case 'x': {
                unsigned int x = va_arg(args, unsigned int);
                print_uint((uint32_t)x, HEX_BASE);
                break;
            }

            case 's': {
                const char *str = va_arg(args, const char *);
                print_string(str);
                break;
            }

            case '%': {
                putchar('%');
                break;
            }

            default: {
                putchar('%');
                putchar(*ptr);
                break;
            }
        }

        ptr++;
    }

    va_end(args);
}

static const char digits[] = "0123456789ABCDEF";
void print_int(int x, uint32_t base) {
    if (x < 0) {
        putchar('-');

        uint32_t magnitude = (uint32_t)(-(x + 1)) + 1;
        print_uint(magnitude, base);
    } else {
        print_uint((uint32_t)x, base);
    }
}

void print_uint(uint32_t x, uint32_t base) {
    if (base < 2 || base > 16) {
        return;
    }
    if (x == 0) {
        putchar('0');
        return;
    }

    uint32_t cur = 1;

    while (cur <= x / base) {
        cur *= base;
    }

    while (cur != 0) {
        putchar(digits[x / cur]);
        x %= cur;
        cur /= base;
    }
}

void print_string(const char* str) {
    while (*str != '\0') {
        putchar(*str);
        str += 1;
    }
}

void* memcpy(void* dst, const void* src, size_t n) {
    uint8_t *d = (uint8_t*)dst;
    const uint8_t *s = (const uint8_t*)src;
    while (n--) {
        *d++ = *s++;
    }
    return dst;
}

void * memset(void *buf, char c, size_t n) {
    uint8_t* start_ = (uint8_t *)buf;
    for (size_t i = 0; i < n; ++i) {
        *(start_ + i) = c;
    }
    return buf;
}

char* strcpy(char* dst, const char* src) {
    char* d = dst;
    while (*src != '\0') {
        *d++ = *src++;
    }
    *d = '\0';
    return dst;
}

errno_t strcpy_s(char* dst, size_t dstsz, const char* src) {
    if (dst == 0) {
        return EINVAL;
    }

    if (dstsz == 0) {
        return ERANGE;
    }

    if (src == 0) {
        dst[0] = '\0';
        return EINVAL;
    }

    size_t i = 0;

    while (src[i] != '\0') {
        if (i + 1 >= dstsz) {
            dst[0] = '\0';
            return ERANGE;
        }

        dst[i] = src[i];
        i += 1;
    }

    dst[i] = '\0';
    return EOK;
}

int strcmp(const char* s1, const char* s2) {
    while (*s1 && *s2) {
        if (*s1 != *s2) {
            break;
        }
        s1++;
        s2++;
    }
    return *(const unsigned char*)s1 - *(const unsigned char*)s2;
}

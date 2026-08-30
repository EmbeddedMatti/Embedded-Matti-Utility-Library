#include "utils_memory.h"

/* =========================
 * Memory helpers
 * ========================= */

bool mem_copy(void *dst, size_t dst_size,
              const void *src, size_t src_size)
{
    if (!dst || !src || dst_size == 0) {
        return false;
    }

    size_t n = (src_size < dst_size) ? src_size : dst_size;
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;

    for (size_t i = 0; i < n; i++) {
        d[i] = s[i];
    }

    return (src_size <= dst_size);
}

bool mem_set(void *dst, size_t dst_size, uint8_t value)
{
    if (!dst || dst_size == 0) {
        return false;
    }

    uint8_t *d = (uint8_t *)dst;
    for (size_t i = 0; i < dst_size; i++) {
        d[i] = value;
    }
    return true;
}

void mem_zero(void *dst, size_t size)
{
    if (!dst) {
        return;
    }

    uint8_t *d = (uint8_t *)dst;
    for (size_t i = 0; i < size; i++) {
        d[i] = 0;
    }
}

void mem_secure_clear(void *dst, size_t size)
{
    if (!dst) {
        return;
    }

    volatile uint8_t *d = (volatile uint8_t *)dst;
    for (size_t i = 0; i < size; i++) {
        d[i] = 0;
    }
}

bool mem_equal(const void *a, const void *b, size_t size)
{
    if (!a || !b) {
        return false;
    }

    const uint8_t *pa = (const uint8_t *)a;
    const uint8_t *pb = (const uint8_t *)b;

    for (size_t i = 0; i < size; i++) {
        if (pa[i] != pb[i]) {
            return false;
        }
    }
    return true;
}


/* =========================
 * String helpers
 * ========================= */

size_t strn_len(const char *str, size_t max_len)
{
    if (!str) {
        return 0;
    }

    size_t len = 0;
    while (len < max_len && str[len] != '\0') {
        len++;
    }
    return len;
}

size_t str_copy(char *dst, size_t dst_size, const char *src)
{
    if (!src) {
        if (dst && dst_size) {
            dst[0] = '\0';
        }
        return 0;
    }

    size_t src_len = 0;

    if (dst && dst_size) {
        while (src[src_len] != '\0' && src_len < (dst_size - 1)) {
            dst[src_len] = src[src_len];
            src_len++;
        }
        dst[src_len] = '\0';
    }

    while (src[src_len] != '\0') {
        src_len++;
    }

    return src_len;
}

size_t str_append(char *dst, size_t dst_size, const char *src)
{
    if (!dst || !src || dst_size == 0) {
        return 0;
    }

    size_t dst_len = strn_len(dst, dst_size);
    size_t i = 0;

    while (src[i] != '\0' && (dst_len + i + 1) < dst_size) {
        dst[dst_len + i] = src[i];
        i++;
    }

    if (dst_len + i < dst_size) {
        dst[dst_len + i] = '\0';
    }

    while (src[i] != '\0') {
        i++;
    }

    return dst_len + i;
}


/* =========================
 * Integer <-> string helpers
 * ========================= */

bool u32_to_str(uint32_t value, char *buf, size_t buf_size)
{
    if (!buf || buf_size == 0) {
        return false;
    }

    char tmp[10];
    size_t i = 0;

    do {
        tmp[i++] = (char)('0' + (value % 10));
        value /= 10;
    } while (value && i < sizeof(tmp));

    if (i + 1 > buf_size) {
        buf[0] = '\0';
        return false;
    }

    size_t j = 0;
    while (i > 0) {
        buf[j++] = tmp[--i];
    }
    buf[j] = '\0';

    return true;
}

bool i32_to_str(int32_t value, char *buf, size_t buf_size)
{
    if (!buf || buf_size < 2) {
        return false;
    }

    if (value < 0) {
        buf[0] = '-';
        return u32_to_str((uint32_t)(-value), &buf[1], buf_size - 1);
    }

    return u32_to_str((uint32_t)value, buf, buf_size);
}

bool str_to_u32(const char *str, uint32_t *out)
{
    if (!str || !out) {
        return false;
    }

    uint32_t value = 0;
    bool has_digit = false;

    char c;
    while ((c = *str++) != '\0') {
        if (c < '0' || c > '9') {
            return false;
        }

        has_digit = true;

        uint32_t next = value * 10 + (uint32_t)(c - '0');
        if (next < value) {
            return false; /* overflow */
        }
        value = next;
    }

    if (!has_digit) {
        return false; /* empty string */
    }

    *out = value;
    return true;
}

/* =========================
 * Debug helpers
 * ========================= */

bool mem_to_hex(const uint8_t *data, size_t len,
                char *out, size_t out_size)
{
    static const char hex[] = "0123456789ABCDEF";

    if (!data || !out || out_size == 0) {
        return false;
    }

    size_t needed = (len * 3); /* "FF " */
    if (needed > 0) {
        needed--; /* last space removed */
    }

    if (out_size <= needed) {
        out[0] = '\0';
        return false;
    }

    size_t pos = 0;
    for (size_t i = 0; i < len; i++) {
        out[pos++] = hex[(data[i] >> 4) & 0xF];
        out[pos++] = hex[data[i] & 0xF];
        if (i < (len - 1)) {
            out[pos++] = ' ';
        }
    }

    out[pos] = '\0';
    return true;
}

#include "mask.h"

#include <stddef.h>

int mask_parse(const char *mask, const charset_t **positions, size_t capacity,
               size_t *length) {
    if (mask == NULL || positions == NULL || length == NULL) {
        return -1;
    }

    size_t count = 0;
    const char *p = mask;

    while (*p != '\0') {
        if (*p != '?') {
            return -1;
        }

        p++;

        if (*p == '\0') {
            return -1;
        }

        if (count >= capacity) {
            return -1;
        }

        const charset_t *cs = charset_get(*p);

        if (cs == NULL) {
            return -1;
        }

        positions[count] = cs;
        count++;

        p++;
    }

    *length = count;

    return 0;
}

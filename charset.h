#ifndef CHARSET_H
#define CHARSET_H

#include <stddef.h>

typedef struct {
    char symbol;
    const unsigned char *characters;
    size_t length;
} charset_t;

int charset_init(void);

const charset_t *charset_get(char symbol);

#endif

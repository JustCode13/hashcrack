#ifndef MASK_H
#define MASK_H

#include <stddef.h>

#include "charset.h"

int mask_parse(const char *mask, const charset_t **positions, size_t capacity,
               size_t *length);

#endif

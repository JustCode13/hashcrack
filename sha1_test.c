#include "sha1.h"

#include <stdio.h>
#include <string.h>

int sha1_test(char *text, char *output) {
    if (text == NULL || output == NULL) {
        return -1;
    }

    const char *input = text;
    uint8_t digest[20];

    sha1_digest(input, strlen(input), digest);

    for (size_t i = 0; i < sizeof(digest); i++) {
        sprintf(output + (i * 2), "%02x", digest[i]);
    }

    output[40] = '\0';

    return 0;
}

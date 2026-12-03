#include "md5.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int md5_test(char *text, char *output) {
    if (text == NULL || output == NULL) {
        return -1;
    }

    if (!text) {
        printf("No text given\n");
        return 0;
    }
    const char *message = text;
    uint8_t digest[16];

    md5_context ctx;

    md5_init(&ctx);
    md5_digest(&ctx, (void *)message, strlen(message));
    md5_output(&ctx, digest);

    for (int i = 0; i < 16; i++) {
        sprintf(output + (i * 2), "%02x", digest[i]);
    }

    output[32] = '\0';

    return 0;
}

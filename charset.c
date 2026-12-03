#include "charset.h"

#include <string.h>

static const unsigned char lowercase[] = "abcdefghijklmnopqrstuvwxyz";

static const unsigned char uppercase[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

static const unsigned char digits[] = "0123456789";

static const unsigned char hex_lowercase[] = "0123456789abcdef";

static const unsigned char hex_uppercase[] = "0123456789ABCDEF";

static const unsigned char special[] = "!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~";

static unsigned char all_printable[95];
static unsigned char all_bytes[256];

static charset_t charsets[8];

static void initialize_charsets(void) {
    size_t offset = 0;

    memcpy(all_printable + offset, lowercase, sizeof(lowercase) - 1);
    offset += sizeof(lowercase) - 1;

    memcpy(all_printable + offset, uppercase, sizeof(uppercase) - 1);
    offset += sizeof(uppercase) - 1;

    memcpy(all_printable + offset, digits, sizeof(digits) - 1);
    offset += sizeof(digits) - 1;

    memcpy(all_printable + offset, special, sizeof(special) - 1);

    for (size_t i = 0; i < sizeof(all_bytes); i++) {
        all_bytes[i] = (unsigned char)i;
    }

    charsets[0] = (charset_t){.symbol = 'l',
                              .characters = lowercase,
                              .length = sizeof(lowercase) - 1};

    charsets[1] = (charset_t){.symbol = 'u',
                              .characters = uppercase,
                              .length = sizeof(uppercase) - 1};

    charsets[2] = (charset_t){
        .symbol = 'd', .characters = digits, .length = sizeof(digits) - 1};

    charsets[3] = (charset_t){.symbol = 'h',
                              .characters = hex_lowercase,
                              .length = sizeof(hex_lowercase) - 1};

    charsets[4] = (charset_t){.symbol = 'H',
                              .characters = hex_uppercase,
                              .length = sizeof(hex_uppercase) - 1};

    charsets[5] = (charset_t){
        .symbol = 's', .characters = special, .length = sizeof(special) - 1};

    charsets[6] = (charset_t){.symbol = 'a',
                              .characters = all_printable,
                              .length = sizeof(all_printable)};

    charsets[7] = (charset_t){
        .symbol = 'b', .characters = all_bytes, .length = sizeof(all_bytes)};
}

int charset_init(void) {
    initialize_charsets();
    return 0;
}

const charset_t *charset_get(char symbol) {
    for (size_t i = 0; i < sizeof(charsets) / sizeof(charsets[0]); i++) {
        if (charsets[i].symbol == symbol) {
            return &charsets[i];
        }
    }

    return NULL;
}

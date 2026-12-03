#include "charset.h"
#include "mask.h"
#include "md5.h"
#include "sha1.h"
#include <ctype.h>
#include <fcntl.h>
#include <getopt.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static char *hash_mode = NULL;
static char *attack_mode = NULL;
static char *hash_file = NULL;
static char target_hash[41];
static char *wordlist_filename = NULL;
static char *character_set = NULL;
// static int hash_check = 0;

int validate_arguments(char *hash_mode, char *attack_mode);

int open_file(char *file_name);

int read_file(FILE *file_ptr, char *output, size_t output_size);

int validate_hash(void);

int dictionary_attack(FILE *wordlist_file_ptr);

int mask_attack(const charset_t **positions, size_t mask_length);

int main(int argc, char *argv[]) {
    int opt;

    hash_mode = NULL;
    attack_mode = NULL;

    while ((opt = getopt(argc, argv, "m:a:")) != -1) {
        switch (opt) {
        case 'm':
            hash_mode = optarg;
            break;

        case 'a':
            attack_mode = optarg;
            break;

        default:
            printf("Invalid Option: %s\n", optarg);
            return 0;
        }
    }

    if (hash_mode == NULL && attack_mode == NULL) {
        printf("Error: Invalid Options\n");
        return -1;
    }

    if (validate_arguments(hash_mode, attack_mode) != 0) {
        return -1;
    }

    if (optind + 1 >= argc) {
        fprintf(stderr,
                "Usage: %s -m <hash_mode> -a <attack_mode> "
                "<hash_file> <wordlist>\n",
                argv[0]);
        return 1;
    }

    hash_file = argv[optind];

    if (strcmp(attack_mode, "0") == 0) {
        wordlist_filename = argv[optind + 1];
    } else {
        character_set = argv[optind + 1];
    }

    FILE *hash_file_ptr = fopen(hash_file, "r");

    if (hash_file_ptr == NULL) {
        perror("open");
        return -1;
    }

    FILE *wordlist_file_ptr = NULL;

    if (strcmp(attack_mode, "0") == 0) {
        wordlist_file_ptr = fopen(wordlist_filename, "r");

        if (wordlist_file_ptr == NULL) {
            perror("fopen wordlist");
            fclose(hash_file_ptr);
            return 1;
        }
    }

    if (read_file(hash_file_ptr, target_hash, sizeof(target_hash)) == -1) {
        return -1;
    }

    if (validate_hash() != 0) {
        return -1;
    }

    if (strcmp(attack_mode, "0") == 0) {
        if (dictionary_attack(wordlist_file_ptr) != 0) {
            fclose(wordlist_file_ptr);
            return 1;
        }

        fclose(wordlist_file_ptr);
    } else if (strcmp(attack_mode, "3") == 0) {
        if (charset_init() != 0) {
            fprintf(stderr, "Failed to initialize charsets\n");
            return 1;
        }

        const charset_t *positions[256];
        size_t mask_length = 0;

        if (mask_parse(character_set, positions,
                       sizeof(positions) / sizeof(positions[0]),
                       &mask_length) != 0) {
            fprintf(stderr, "Invalid mask: %s\n", character_set);
            return 1;
        }

        if (mask_attack(positions, mask_length) != 0) {
            return 1;
        }
    }

    return 0;
}

int validate_arguments(char *hash_mode, char *attack_mode) {
    if (strcmp(hash_mode, "0") != 0 && strcmp(hash_mode, "100") != 0) {
        printf("Error: Invalid Hash Mode: %s\n", hash_mode);
        return -1;
    }

    if (strcmp(attack_mode, "0") != 0 && strcmp(attack_mode, "3") != 0) {
        printf("Error: Invalid Attack Option: %s\n", attack_mode);
        return -1;
    }

    return 0;
}

int dictionary_attack(FILE *wordlist_file_ptr) {
    char current_text[1025];

    bool cracked = false;

    printf("target_hash: %s\n", target_hash);

    while (fgets(current_text, sizeof(current_text), wordlist_file_ptr) !=
           NULL) {

        current_text[strcspn(current_text, "\r\n")] = '\0';

        char hash[41] = {0};

        if (strcmp(hash_mode, "0") == 0) {
            if (md5_test(current_text, hash) != 0) {
                return -1;
            }
        } else if (strcmp(hash_mode, "100") == 0) {
            if (sha1_test(current_text, hash) != 0) {
                return -1;
            }
        } else {
            printf("Invalid hash mode\n");
        }

        if (strcmp(hash, target_hash) == 0) {
            cracked = true;

            printf("Status: Cracked\n");
            printf("Password: %s\n", current_text);

            break;
        }
    }

    if (!cracked) {
        printf("Sorry couldn't crack the hash\n");
    }

    return 0;
}

int open_file(char *file_name) {
    int fd = open(file_name, O_RDONLY);

    if (fd == -1) {
        perror("Open");
        return -1;
    }

    return fd;
}

int read_file(FILE *file_ptr, char *output, size_t output_size) {
    size_t bytes_read = fread(output, sizeof(char), output_size, file_ptr);

    for (size_t i = 0; i < bytes_read; i++) {

        if (output[i] == '\n') {
            output[i] = '\0';
        }
    }

    if (bytes_read < 1) {
        perror("read");
        return -1;
    }

    return 0;
}

int validate_hash(void) {
    size_t hash_length = strlen(target_hash);
    size_t expected_length;

    if (strcmp(hash_mode, "0") == 0) {
        expected_length = 32;
    } else if (strcmp(hash_mode, "100") == 0) {
        expected_length = 40;
    } else {
        fprintf(stderr, "Invalid hash mode\n");
        return -1;
    }

    if (hash_length != expected_length) {
        fprintf(stderr, "Invalid hash length: %zu\n", hash_length);
        return -1;
    }

    for (size_t i = 0; i < hash_length; i++) {
        if (!isxdigit((unsigned char)target_hash[i])) {
            fprintf(stderr, "Invalid hash character: %c\n", target_hash[i]);
            return -1;
        }
    }

    return 0;
}

int mask_attack(const charset_t **positions, size_t mask_length) {
    if (positions == NULL || mask_length == 0) {
        fprintf(stderr, "Invalid mask\n");
        return -1;
    }

    /*
     * Each position stores an index into its charset.
     * For ?l?l, the initial indexes are [0, 0].
     */
    size_t indexes[256] = {0};

    /*
     * Candidate buffer: one byte per position + '\0'.
     * This implementation supports printable/text candidates.
     */
    char candidate[257];

    bool cracked = false;

    while (true) {
        /* Build the current candidate. */
        for (size_t i = 0; i < mask_length; i++) {
            candidate[i] = (char)positions[i]->characters[indexes[i]];
        }

        candidate[mask_length] = '\0';

        /* Hash the candidate using the selected hash algorithm. */
        char calculated_hash[41] = {0};

        if (strcmp(hash_mode, "0") == 0) {
            if (md5_test(candidate, calculated_hash) != 0) {
                return -1;
            }
        } else if (strcmp(hash_mode, "100") == 0) {
            if (sha1_test(candidate, calculated_hash) != 0) {
                return -1;
            }
        } else {
            fprintf(stderr, "Unsupported hash mode\n");
            return -1;
        }

        /* Compare the calculated hash with the target hash. */
        hash_check++;

        if (strcmp(calculated_hash, target_hash) == 0) {
            printf("\nStatus: Cracked\n");
            printf("Password: %s\n", candidate);
            printf("Hashes compared: %d\n", hash_check);

            cracked = true;
            break;
        }

        /*
         * Advance the indexes, starting from the last position.
         * For ?l?l: aa -> ab -> ac ... -> az -> ba.
         */
        size_t position = mask_length;

        while (position > 0) {
            position--;

            indexes[position]++;

            if (indexes[position] < positions[position]->length) {
                break;
            }

            indexes[position] = 0;
        }

        /* All positions rolled over: every candidate was checked. */
        if (position == 0 && indexes[0] == 0) {
            break;
        }
    }

    if (!cracked) {
        printf("\nSorry, couldn't crack the hash\n");
        printf("Hashes compared: %d\n", hash_check);
    }

    return 0;
}

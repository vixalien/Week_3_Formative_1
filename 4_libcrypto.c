#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ENCRYPTION_KEY 4

void encrypt_entry(const char *input, char *output, int length) {
    for (int i = 0; i < length; i++) {
        output[i] = input[i] ^ ENCRYPTION_KEY;
    }
    output[length] = '\0';
}

void decrypt_entry(const char *input, char *output, int length) {
    for (int i = 0; i < length; i++) {
        output[i] = input[i] ^ ENCRYPTION_KEY;
    }
    output[length] = '\0';
}

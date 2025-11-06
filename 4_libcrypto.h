#ifndef LIBCRYPTO_H
#define LIBCRYPTO_H

void encrypt_entry(const char *input, char *output, int length);
void decrypt_entry(const char *input, char *output, int length);

#endif

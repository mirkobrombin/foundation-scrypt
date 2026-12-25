/* The one operation of the scrypt package, done with OpenSSL's libcrypto. */

#include <stdint.h>
#include <stdlib.h>

#include <openssl/crypto.h>
#include <openssl/err.h>
#include <openssl/evp.h>

/* Returns a buffer of at least one byte, so that empty inputs have a place. */
uint8_t *scrypt_buffer(uint64_t size) {
    return calloc(1, size > 0 ? (size_t)size : 1);
}

void scrypt_release(uint8_t *buffer, uint64_t size) {
    if (buffer != NULL)
        OPENSSL_cleanse(buffer, (size_t)size);
    free(buffer);
}

/* Makes `room` bytes of the first bytes of the input, which are the password,
 * and the others, which are the salt. Returns 0, or -1 when it fails. */
int32_t scrypt_derive(const uint8_t *input, uint64_t size, uint64_t password, uint64_t n,
                      uint64_t r, uint64_t p, uint64_t memory, uint8_t *out, uint64_t room) {
    int32_t result = -1;
    if (input == NULL || out == NULL || password > size)
        return -1;
    if (EVP_PBE_scrypt((const char *)input, (size_t)password, input + password,
                       (size_t)(size - password), n, r, p, memory, out, (size_t)room) == 1)
        result = 0;
    ERR_clear_error();
    return result;
}

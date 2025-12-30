#ifndef _HMAC_SHA256_H_
#define _HMAC_SHA256_H_

void hmac_sha256(const uint8_t *key, size_t key_len, const uint8_t *data, size_t data_len, uint8_t *digest);

#endif  // _HMAC_SHA256_H_

#ifndef _HMAC_SHA256_H_
#define _HMAC_SHA256_H_

void hmac_from_bytes_to_ascii(const uint8_t *key_bytes, size_t key_len,
                              const uint8_t *msg_bytes, size_t msg_len,
                              uint8_t digest[32]);

#endif  // _HMAC_SHA256_H_

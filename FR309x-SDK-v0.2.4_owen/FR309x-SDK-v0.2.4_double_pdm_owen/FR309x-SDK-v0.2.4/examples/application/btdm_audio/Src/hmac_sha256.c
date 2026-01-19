#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include "FreeRTOS.h"
#include "fr30xx.h"
#include "app_config.h"
#include "hmac_sha256.h"
#include "app_event_ble.h"

#define ROTR(x, n) (((x) >> (n)) | ((x) << (32 - (n))))
#define CH(x, y, z) (((x) & (y)) ^ (~(x) & (z)))
#define MAJ(x, y, z) (((x) & (y)) ^ ((x) & (z)) ^ ((y) & (z)))
#define SIGMA0(x) (ROTR(x, 2) ^ ROTR(x, 13) ^ ROTR(x, 22))
#define SIGMA1(x) (ROTR(x, 6) ^ ROTR(x, 11) ^ ROTR(x, 25))
#define sigma0(x) (ROTR(x, 7) ^ ROTR(x, 18) ^ ((x) >> 3))
#define sigma1(x) (ROTR(x, 17) ^ ROTR(x, 19) ^ ((x) >> 10))

static const uint32_t K[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

void sha256_process_block(const uint8_t block[64], uint32_t state[8]) {
    uint32_t a, b, c, d, e, f, g, h, t1, t2;
    uint32_t w[64];
    int i;
    
    // 将块转换为16个大端序的32位字
    for (i = 0; i < 16; i++) {
        w[i] = ((uint32_t)block[i*4] << 24) |
               ((uint32_t)block[i*4 + 1] << 16) |
               ((uint32_t)block[i*4 + 2] << 8) |
               ((uint32_t)block[i*4 + 3]);
    }
    
    // 扩展消息
    for (i = 16; i < 64; i++) {
        w[i] = sigma1(w[i-2]) + w[i-7] + sigma0(w[i-15]) + w[i-16];
    }
    
    // 初始化工作变量
    a = state[0];
    b = state[1];
    c = state[2];
    d = state[3];
    e = state[4];
    f = state[5];
    g = state[6];
    h = state[7];
    
    // 压缩函数主循环
    for (i = 0; i < 64; i++) {
        t1 = h + SIGMA1(e) + CH(e, f, g) + K[i] + w[i];
        t2 = SIGMA0(a) + MAJ(a, b, c);
        h = g;
        g = f;
        f = e;
        e = d + t1;
        d = c;
        c = b;
        b = a;
        a = t1 + t2;
    }
    
    // 更新状态
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
    state[5] += f;
    state[6] += g;
    state[7] += h;
}

void sha256_correct(const uint8_t *data, size_t len, uint8_t digest[32]) {
    uint32_t state[8] = {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
    };
    
    uint64_t bit_len = (uint64_t)len * 8;
    uint8_t block[64];
    size_t offset = 0;
    
    // 处理完整的64字节块
    while (len - offset >= 64) {
        memcpy(block, data + offset, 64);
        sha256_process_block(block, state);
        offset += 64;
    }
    
    // 处理最后一个块
    size_t remaining = len - offset;
    memset(block, 0, 64);
    
    if (remaining > 0) {
        memcpy(block, data + offset, remaining);
    }
    
    // 添加填充位
    block[remaining] = 0x80;
    
    // 如果剩余空间不足8字节存放长度，需要处理两个块
    if (remaining >= 56) {
        sha256_process_block(block, state);
        memset(block, 0, 64);
    }
    
    // 添加长度（大端序64位）
    block[56] = (uint8_t)(bit_len >> 56);
    block[57] = (uint8_t)(bit_len >> 48);
    block[58] = (uint8_t)(bit_len >> 40);
    block[59] = (uint8_t)(bit_len >> 32);
    block[60] = (uint8_t)(bit_len >> 24);
    block[61] = (uint8_t)(bit_len >> 16);
    block[62] = (uint8_t)(bit_len >> 8);
    block[63] = (uint8_t)(bit_len);
    
    sha256_process_block(block, state);
    
    // 将状态转换为大端序字节
    for (int i = 0; i < 8; i++) {
        digest[i*4] = (state[i] >> 24) & 0xFF;
        digest[i*4 + 1] = (state[i] >> 16) & 0xFF;
        digest[i*4 + 2] = (state[i] >> 8) & 0xFF;
        digest[i*4 + 3] = state[i] & 0xFF;
    }
}

void hex_dump(const char *label, const uint8_t *data, size_t len) {
    printf("%s: ", label);
    for (size_t i = 0; i < len; i++)
        printf("%02x", data[i]);
    printf("\n");
}

void hmac_sha256(const uint8_t *key, size_t key_len,
                 const uint8_t *data, size_t data_len,
                 uint8_t digest[32]) {
    uint8_t k_ipad[64] = {0};
    uint8_t k_opad[64] = {0};
    uint8_t temp_key[32] = {0};
    
    // 1. 处理密钥（关键修复：需要同时设置k_ipad和k_opad）
    if (key_len > 64) {
        // 密钥过长时，先哈希
        sha256_correct(key, key_len, temp_key);
        memcpy(k_ipad, temp_key, 32);
        memcpy(k_opad, temp_key, 32);  // 同时拷贝到k_opad！
    } else if (key_len > 0) {
        memcpy(k_ipad, key, key_len);
        memcpy(k_opad, key, key_len);  // 同时拷贝到k_opad！
    }
    
    // 2. 异或操作
    for (int i = 0; i < 64; i++) {
        k_ipad[i] ^= 0x36;
        k_opad[i] ^= 0x5C;
    }
    
    // 3. 计算内部哈希 H(k_ipad || data)
    uint8_t inner_data[64 + data_len];
    memcpy(inner_data, k_ipad, 64);
    memcpy(inner_data + 64, data, data_len);
    
    uint8_t inner_digest[32];
    sha256_correct(inner_data, 64 + data_len, inner_digest);
    
    // 4. 计算外部哈希 H(k_opad || inner_digest)
    uint8_t outer_data[64 + 32];
    memcpy(outer_data, k_opad, 64);
    memcpy(outer_data + 64, inner_digest, 32);
    
    sha256_correct(outer_data, 64 + 32, digest);
}

// 将字节数组转换为十六进制ASCII字符串
// 例如：{0x3B, 0x15} -> "3B15"
// 注意：输出缓冲区大小至少是 input_len * 2 + 1
void bytes_to_hex_string(const uint8_t *input, size_t input_len, char *output) {
    static const char hex_chars[] = "0123456789ABCDEF";
    
    for (size_t i = 0; i < input_len; i++) {
        output[i*2] = hex_chars[(input[i] >> 4) & 0x0F];
        output[i*2 + 1] = hex_chars[input[i] & 0x0F];
    }
    output[input_len * 2] = '\0'; // 字符串结束符
}

// 将字节数组转换为十六进制ASCII字符串（大写）
void bytes_to_hex_string_upper(const uint8_t *input, size_t input_len, char *output) {
    for (size_t i = 0; i < input_len; i++) {
        snprintf(&output[i*2], 3, "%02X", input[i]);
    }
    output[input_len * 2] = '\0';
}

// 完整的HMAC计算流程：字节 -> ASCII字符串 -> HMAC
void hmac_from_bytes_to_ascii(const uint8_t *key_bytes, size_t key_len,
                              const uint8_t *msg_bytes, size_t msg_len,
                              uint8_t digest[32]) {
    // 1. 将密钥字节转换为ASCII字符串
    char key_ascii[key_len * 2 + 1]; // 每个字节变成2个字符
    bytes_to_hex_string_upper(key_bytes, key_len, key_ascii);
    
    // 2. 将消息字节转换为ASCII字符串
    char msg_ascii[msg_len * 2 + 1];
    bytes_to_hex_string_upper(msg_bytes, msg_len, msg_ascii);
    
    printf("Key byte -> ASCII: %s\r\n", key_ascii);
    printf("information byte -> ASCII: %s\r\n", msg_ascii);
    
    // 3. 计算HMAC-SHA256（注意：ASCII字符串作为字节数组传入）
    hmac_sha256((uint8_t*)key_ascii, key_len * 2, 
                (uint8_t*)msg_ascii, msg_len * 2, 
                digest);
}

int hmac_sha256_hw_test() {
    // printf("=== HMAC-SHA256 Correct Test ===\n");
    
    // // 密钥：3B15746B2416E2AD 作为8字节的十六进制值
    // uint8_t key[8] = {0x3B, 0x15, 0x74, 0x6B, 0x24, 0x16, 0xE2, 0xAD};
    
    // // 测试1：消息 "1111111111111111"（16个字符，16字节）
    // uint8_t msg1[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    // uint8_t digest[32];
    
    // hmac_from_bytes_to_ascii(key, 8, msg1, 8, digest);
    
    // printf("Test 1 HMAC: ");
    // for (int i = 0; i < 32; i++) printf("%02x", digest[i]);
    // printf("\n");
    
    // // 正确的期望值（来自Python计算）
    // uint8_t expected1[32] = {
    //     0x34, 0x15, 0x91, 0x3b, 0xc1, 0xa0, 0x66, 0xa1,
    //     0x72, 0xf0, 0xba, 0xa4, 0xe6, 0xfa, 0xa9, 0xff,
    //     0x72, 0x4d, 0x10, 0x08, 0x45, 0x5c, 0x29, 0x7f,
    //     0xdb, 0x1a, 0x9e, 0xbb, 0xd0, 0x28, 0x98, 0x76
    // };
    
    // printf("Expected:    3415913bc1a066a172f0baa4e6faa9ff724d1008455c297fdb1a9ebbd0289876\n");
    
    // int match = 1;
    // for (int i = 0; i < 32; i++) {
    //     if (digest[i] != expected1[i]) {
    //         match = 0;
    //         printf("Mismatch at byte %d: %02x vs %02x\n", i, digest[i], expected1[i]);
    //         break;
    //     }
    // }
    // if (match) printf("✓ Test 1 passed!\n");
    // else printf("✗ Test 1 failed!\n");
    
    // printf("\n=== Test 2: 0000000000000000 ===\n");
    // uint8_t msg2[16] = {'0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0'};
    // hmac_sha256(key, 8, msg2, 16, digest);
    
    // printf("Test 2 HMAC: ");
    // for (int i = 0; i < 32; i++) printf("%02x", digest[i]);
    // printf("\n");
    
    // uint8_t expected2[32] = {
    //     0x75, 0xa3, 0x34, 0x7c, 0x8c, 0xd5, 0xd2, 0x11,
    //     0x84, 0xef, 0x61, 0x26, 0xa2, 0x3c, 0xe8, 0xa2,
    //     0xd4, 0x05, 0x74, 0x93, 0x2f, 0x80, 0x08, 0x6b,
    //     0x00, 0x5f, 0x60, 0xa2, 0x6b, 0x51, 0xb3, 0xa3
    // };
    
    // printf("Expected:    75a3347c8cd5d21184ef6126a23ce8a2d40574932f80086b005f60a26b51b3a3\n");
    
    // match = 1;
    // for (int i = 0; i < 32; i++) {
    //     if (digest[i] != expected2[i]) {
    //         match = 0;
    //         printf("Mismatch at byte %d: %02x vs %02x\n", i, digest[i], expected2[i]);
    //         break;
    //     }
    // }
    // if (match) printf("✓ Test 2 passed!\n");
    // else printf("✗ Test 2 failed!\n");
    
    // printf("\n=== Custom Test: 12345678 ===\n");
    // uint8_t msg3[8] = {'1','2','3','4','5','6','7','8'};
    // hmac_sha256(key, 8, msg3, 8, digest);
    
    // printf("Custom HMAC: ");
    // for (int i = 0; i < 32; i++) printf("%02x", digest[i]);
    // printf("\n");
    
    // uint8_t expected3[32] = {
    //     0x25, 0xc0, 0xa5, 0x83, 0xbb, 0x3d, 0x89, 0x05,
    //     0xa5, 0x44, 0xdb, 0x27, 0x73, 0xb7, 0x7a, 0xa5,
    //     0xb6, 0x9a, 0x99, 0x09, 0xff, 0xb7, 0xd5, 0x40,
    //     0x39, 0x3c, 0xfb, 0x4e, 0xc0, 0x1a, 0xf9, 0x7f
    // };
    
    // printf("Expected:    25c0a583bb3d8905a544db2773b77aa5b69a9909ffb7d540393cfb4ec01af97f\n");
    
    // match = 1;
    // for (int i = 0; i < 32; i++) {
    //     if (digest[i] != expected3[i]) {
    //         match = 0;
    //         printf("Mismatch at byte %d: %02x vs %02x\n", i, digest[i], expected3[i]);
    //         break;
    //     }
    // }
    // if (match) printf("✓ Custom test passed!\n");
    // else printf("✗ Custom test failed!\n");
    
    return 0;
}
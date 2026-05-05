#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

// SHA1常量
#define SHA1_BLOCK_SIZE 64
#define SHA1_DIGEST_SIZE 20

// 循环左移宏
#define ROTL(x, n) (((x) << (n)) | ((x) >> (32-(n))))

// SHA1函数
#define F1(x, y, z) (((x) & (y)) | (~(x) & (z)))
#define F2(x, y, z) ((x) ^ (y) ^ (z))
#define F3(x, y, z) (((x) & (y)) | ((x) & (z)) | ((y) & (z)))
#define F4(x, y, z) ((x) ^ (y) ^ (z))

// 常量K
uint32_t K[4] = {
    0x5A827999,  // K[0-19]
    0x6ED9EBA1,  // K[20-39]
    0x8F1BBCDC,  // K[40-59]
    0xCA62C1D6   // K[60-79]
};

extern unsigned char* read_hex_from_file(const char* filename, size_t* output_len);

// 将32位无符号整数转换为大端字节序
void uint32_to_bytes(uint32_t value, unsigned char *bytes) {
    bytes[0] = (value >> 24) & 0xFF;
    bytes[1] = (value >> 16) & 0xFF;
    bytes[2] = (value >> 8) & 0xFF;
    bytes[3] = value & 0xFF;
}

// 将大端字节序转换为32位无符号整数
uint32_t bytes_to_uint32(const unsigned char *bytes) {
    return ((uint32_t)bytes[0] << 24) |
           ((uint32_t)bytes[1] << 16) |
           ((uint32_t)bytes[2] << 8) |
           ((uint32_t)bytes[3]);
}

// SHA1计算函数
void sha1_transform(uint32_t state[5], const unsigned char block[SHA1_BLOCK_SIZE]) {
    uint32_t W[80];
    uint32_t a, b, c, d, e;
    uint32_t temp;
    int i;

    // 将512位消息块扩展为80个32位字
    for (i = 0; i < 16; i++) {
        W[i] = bytes_to_uint32(block + (i * 4));
    }
    
    for (i = 16; i < 80; i++) {
        W[i] = ROTL(W[i-3] ^ W[i-8] ^ W[i-14] ^ W[i-16], 1);
    }

    // 初始化a, b, c, d, e
    a = state[0];
    b = state[1];
    c = state[2];
    d = state[3];
    e = state[4];

    // 主循环
    for (i = 0; i < 80; i++) {
        int k_index = i / 20;
        
        if (i < 20) {
            temp = ROTL(a, 5) + F1(b, c, d) + e + W[i] + K[0];
        } else if (i < 40) {
            temp = ROTL(a, 5) + F2(b, c, d) + e + W[i] + K[1];
        } else if (i < 60) {
            temp = ROTL(a, 5) + F3(b, c, d) + e + W[i] + K[2];
        } else {
            temp = ROTL(a, 5) + F4(b, c, d) + e + W[i] + K[3];
        }
        
        e = d;
        d = c;
        c = ROTL(b, 30);
        b = a;
        a = temp;
    }

    // 添加到状态
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
}

// 计算字符串的SHA1哈希值
void sha1_hash(const char* input, unsigned char output[SHA1_DIGEST_SIZE], size_t len_input) {
    uint32_t state[5] = {
        0x67452301,
        0xEFCDAB89,
        0x98BADCFE,
        0x10325476,
        0xC3D2E1F0
    };
    
    size_t len = len_input;
    size_t original_len = len;
    
    // 创建填充消息
    unsigned char *message = malloc(len + 128); // 额外空间用于填充
    memcpy(message, input, len);
    
    // 添加1位，即0x80
    message[len++] = 0x80;
    
    // 填充0直到长度模512等于448
    while ((len % SHA1_BLOCK_SIZE) != (SHA1_BLOCK_SIZE - 8)) {
        message[len++] = 0x00;
    }
    
    // 添加原始消息长度（以位为单位）的大端表示
    uint64_t bit_len = original_len * 8;
    for (int i = 0; i < 8; i++) {
        message[len++] = (bit_len >> ((7-i)*8)) & 0xFF;
    }
    
    // 处理所有512位块
    size_t num_blocks = len / SHA1_BLOCK_SIZE;
    for (size_t i = 0; i < num_blocks; i++) {
        sha1_transform(state, message + (i * SHA1_BLOCK_SIZE));
    }
    
    // 转换最终状态为哈希值
    for (int i = 0; i < 5; i++) {
        uint32_to_bytes(state[i], output + (i * 4));
    }
    
    free(message);
}

// 将二进制哈希值转换为十六进制字符串
void hash_to_hex(unsigned char hash[SHA1_DIGEST_SIZE], char output[41]) {
    for (int i = 0; i < SHA1_DIGEST_SIZE; i++) {
        sprintf(output + (i * 2), "%02x", hash[i]);
    }
    output[40] = '\0';
}

int main() {
    system("chcp 65001");  // <--- 加这一行！

    char input[1024];
    unsigned char hash[SHA1_DIGEST_SIZE];
    char hex_output[41];

    size_t len1;
    unsigned char* data1 = read_hex_from_file("input.txt", &len1);

    
    sha1_hash(data1, hash, len1);
    hash_to_hex(hash, hex_output);
    
    printf("输入hex数组: ");    
    for(int i=0; i<len1; i++){
        printf("%02X", data1[i]);
    }
    printf("\n");  
    printf("SHA1哈希值: %s\n", hex_output);
    
    // 测试一些标准测试用例
    #if 0
    printf("\n--- 测试标准用例 ---\n");
    
    const char* test_cases[] = {
        "",
        "a",
        "abc",
        "message digest",
        "abcdefghijklmnopqrstuvwxyz"
    };
    
    for (int i = 0; i < 5; i++) {
        sha1_hash(test_cases[i], hash, strlen(test_cases[i]));
        hash_to_hex(hash, hex_output);
        printf("'%s' -> %s\n", test_cases[i], hex_output);
    }
    #endif

    return 0;
}

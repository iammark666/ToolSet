#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// 从十六进制字符转换为字节
unsigned char hex_char_to_byte(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    } else if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    } else if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    return 0;
}

// 从txt文件中读取hex格式的字符串并转换为unsigned char数组
unsigned char* read_hex_from_file(const char* filename, size_t* output_len) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("无法打开文件: %s\n", filename);
        return NULL;
    }
    
    // 获取文件大小
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);
    
    // 读取文件内容
    char* content = (char*)malloc(file_size + 1);
    fread(content, 1, file_size, file);
    content[file_size] = '\0';
    fclose(file);
    
    // 提取十六进制字符（忽略非十六进制字符如空格、换行符等）
    char* hex_chars = (char*)malloc(file_size + 1);
    size_t hex_len = 0;
    
    for (size_t i = 0; i < file_size; i++) {
        char c = content[i];
        if (isxdigit(c)) {  // 检查是否为十六进制字符
            hex_chars[hex_len++] = c;
        }
    }
    hex_chars[hex_len] = '\0';
    
    // 检查长度是否为偶数（每两个字符代表一个字节）
    if (hex_len % 2 != 0) {
        printf("错误：十六进制字符串长度必须是偶数\n");
        free(content);
        free(hex_chars);
        return NULL;
    }
    
    *output_len = hex_len / 2;
    unsigned char* result = (unsigned char*)malloc(*output_len);
    
    // 转换十六进制字符串为字节数组
    for (size_t i = 0; i < *output_len; i++) {
        char high_nibble = hex_chars[i * 2];
        char low_nibble = hex_chars[i * 2 + 1];
        result[i] = (hex_char_to_byte(high_nibble) << 4) | hex_char_to_byte(low_nibble);
    }
    
    free(content);
    free(hex_chars);
    return result;
}

// 辅助函数：打印字节数组为十六进制格式
void print_hex_array(unsigned char* data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        printf("%02X ", data[i]);
    }
    printf("\n");
}

// 辅助函数：创建测试文件
void create_test_file() {
    FILE* file = fopen("test_hex.txt", "w");
    if (file) {
        fprintf(file, "48656C6C6F20576F726C6421");  // "Hello World!"
        fclose(file);
    }
    
    FILE* file2 = fopen("test_hex_spaces.txt", "w");
    if (file2) {
        fprintf(file2, "48 65 6C 6C 6F 20 57 6F 72 6C 64 21");  // "Hello World!" with spaces
        fclose(file2);
    }
    
    FILE* file3 = fopen("test_hex_mixed.txt", "w");
    if (file3) {
        fprintf(file3, "This is some text with hex: 48656C6C6F\n");
        fprintf(file3, "More hex: 576F726C6421 and more text\n");
        fclose(file3);
    }
}

int main_tmp_01() {
    system("chcp 65001");
    // 创建测试文件
    create_test_file();
    
    printf("=== 十六进制文件读取函数测试 ===\n\n");
    
    // 测试1: 读取纯十六进制文件
    printf("测试1: 读取纯十六进制文件 (test_hex.txt)\n");
    size_t len1;
    unsigned char* data1 = read_hex_from_file("test_hex.txt", &len1);
    if (data1 != NULL) {
        printf("成功读取 %zu 字节数据: ", len1);
        print_hex_array(data1, len1);
        printf("转换为字符串: %.*s\n", (int)len1, data1);
        free(data1);
    } else {
        printf("读取失败\n");
    }
    printf("\n");
    
    // 测试2: 读取带空格的十六进制文件
    printf("测试2: 读取带空格的十六进制文件 (test_hex_spaces.txt)\n");
    size_t len2;
    unsigned char* data2 = read_hex_from_file("test_hex_spaces.txt", &len2);
    if (data2 != NULL) {
        printf("成功读取 %zu 字节数据: ", len2);
        print_hex_array(data2, len2);
        printf("转换为字符串: %.*s\n", (int)len2, data2);
        free(data2);
    } else {
        printf("读取失败\n");
    }
    printf("\n");
    
    // 测试3: 读取混合内容文件
    printf("测试3: 读取混合内容文件 (test_hex_mixed.txt)\n");
    size_t len3;
    unsigned char* data3 = read_hex_from_file("test_hex_mixed.txt", &len3);
    if (data3 != NULL) {
        printf("成功读取 %zu 字节数据: ", len3);
        print_hex_array(data3, len3);
        printf("转换为字符串: %.*s\n", (int)len3, data3);
        free(data3);
    } else {
        printf("读取失败\n");
    }
    printf("\n");
    
    // 测试4: 错误情况（奇数长度的十六进制）
    printf("测试4: 创建奇数长度十六进制文件 (odd_length.txt)\n");
    FILE* odd_file = fopen("odd_length.txt", "w");
    if (odd_file) {
        fprintf(odd_file, "48656C6C6");  // 奇数长度
        fclose(odd_file);
    }
    
    size_t len4;
    unsigned char* data4 = read_hex_from_file("odd_length.txt", &len4);
    if (data4 != NULL) {
        printf("成功读取 %zu 字节数据: ", len4);
        print_hex_array(data4, len4);
        free(data4);
    } else {
        printf("由于长度为奇数，读取失败（这是预期行为）\n");
    }
    
    // 清理测试文件
    //remove("test_hex.txt");
    remove("test_hex_spaces.txt");
    remove("test_hex_mixed.txt");
    remove("odd_length.txt");
    
    return 0;
}

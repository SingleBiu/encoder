#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 动态数组初始容量
#define INIT_CAPACITY 10

// 根据序号 n（从0开始）生成对应的二进制编码字符串
char* generate_code(int n) {
    int m = n + 2;                     // 映射到 m，其二进制去掉最高位即为编码
    int temp = m;
    int bits = 0;
    while (temp > 0) {                  // 计算 m 的二进制位数
        bits++;
        temp >>= 1;
    }
    int code_len = bits - 1;            // 编码长度 = bits - 1
    char* code = (char*)malloc(code_len + 1);
    if (code == NULL) return NULL;

    // 从高位到低位取出除最高位以外的所有位
    int idx = 0;
    for (int i = bits - 2; i >= 0; i--) {
        int bit = (m >> i) & 1;
        code[idx++] = bit + '0';
    }
    code[idx] = '\0';
    return code;
}

// 输出所有已存储的字符串及其编码
void print_all(char** inputs, char** codes, int count) {
    printf("\n已存储的字符串及其编码：\n");
    for (int i = 0; i < count; i++) {
        printf("编码: %s\t字符串: %s\n", codes[i], inputs[i]);
    }
}

// 释放动态分配的内存
void free_all(char** inputs, char** codes, int count) {
    for (int i = 0; i < count; i++) {
        free(inputs[i]);
        free(codes[i]);
    }
    free(inputs);
    free(codes);
}

int main() {
    // 动态数组，存储输入的字符串和对应的编码
    char** inputs = (char**)malloc(INIT_CAPACITY * sizeof(char*));
    char** codes = (char**)malloc(INIT_CAPACITY * sizeof(char*));
    if (inputs == NULL || codes == NULL) {
        fprintf(stderr, "内存分配失败\n");
        return 1;
    }

    int capacity = INIT_CAPACITY;
    int count = 0;                       // 当前已存储的条目数
    char buffer[1024];                   // 输入缓冲区

    printf("请输入字符串（每行一个，输入空行或END结束输入）：\n");

    while (1) {
        // 读取一行
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            break;                        // EOF
        }
        // 去除末尾的换行符
        buffer[strcspn(buffer, "\n")] = '\0';

        // 如果输入空字符串或 "END"，结束输入
        if (strlen(buffer) == 0 || strcmp(buffer, "END") == 0) {
            break;
        }

        // 为输入的字符串分配内存并复制
        char* str = strdup(buffer);
        if (str == NULL) {
            fprintf(stderr, "内存分配失败\n");
            break;
        }

        // 生成对应的编码
        char* code = generate_code(count);
        if (code == NULL) {
            fprintf(stderr, "编码生成失败\n");
            free(str);
            break;
        }

        // 存储到数组
        inputs[count] = str;
        codes[count] = code;
        count++;

        // 如果数组容量不足，扩展
        if (count >= capacity) {
            capacity *= 2;
            char** new_inputs = (char**)realloc(inputs, capacity * sizeof(char*));
            char** new_codes = (char**)realloc(codes, capacity * sizeof(char*));
            if (new_inputs == NULL || new_codes == NULL) {
                fprintf(stderr, "内存扩展失败\n");
                // 如果其中一个失败，需要恢复原指针并停止
                if (new_inputs) inputs = new_inputs;
                if (new_codes) codes = new_codes;
                break;
            }
            inputs = new_inputs;
            codes = new_codes;
        }
    }

    // 调用API输出所有存储的内容
    print_all(inputs, codes, count);

    // 释放内存
    free_all(inputs, codes, count);

    return 0;
}
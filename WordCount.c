#include <stdio.h>
#include <string.h>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("用法错误。正确格式: wordCount.exe [-c|-w] [input_file_name]\n");
        return 1;
    }

    char* param = argv[1];
    char* filename = argv[2];
    FILE* file = fopen(filename, "r");

    if (!file) {
        printf("错误: 无法打开文件 %s\n", filename);
        return 1;
    }

    int count = 0;
    int ch;

    if (strcmp(param, "-c") == 0) {
        // 统计字符数：包括空格、制表符、换行符
        while ((ch = fgetc(file)) != EOF) {
            count++;
        }
        printf("字符数：%d\n", count);
    }
    else if (strcmp(param, "-w") == 0) {
        // 统计单词数：以空格、逗号、换行、制表符为分隔
        int in_word = 0;
        while ((ch = fgetc(file)) != EOF) {
            if (ch == ' ' || ch == ',' || ch == '\n' || ch == '\t') {
                in_word = 0;
            }
            else if (!in_word) {
                in_word = 1;
                count++;
            }
        }
        printf("单词数：%d\n", count);
    }
    else {
        printf("无效参数。请使用 -c 或 -w。\n");
    }

    fclose(file);
    return 0;
}
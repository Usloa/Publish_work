/**
 * @file store.c
 * @brief 存储接口模块实现 - JSON和二进制文件的读写操作
 * @author Library Management System
 * @date 2024
 */

#include "store.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

/* ========== JSON文件操作实现 ========== */

/**
 * @brief 转义JSON字符串中的特殊字符
 * @param input 输入字符串
 * @param output 输出缓冲区
 * @param output_size 输出缓冲区大小
 */
static void json_escape_string(const char *input, char *output, size_t output_size) {
    if (!input || !output || output_size == 0) {
        return;
    }

    size_t i = 0, j = 0;
    while (input[i] != '\0' && j < output_size - 1) {
        switch (input[i]) {
            case '"':  // 双引号
                if (j + 2 < output_size - 1) {
                    output[j++] = '\\';
                    output[j++] = '"';
                }
                break;
            case '\\':  // 反斜杠
                if (j + 2 < output_size - 1) {
                    output[j++] = '\\';
                    output[j++] = '\\';
                }
                break;
            case '\n':  // 换行
                if (j + 2 < output_size - 1) {
                    output[j++] = '\\';
                    output[j++] = 'n';
                }
                break;
            case '\r':  // 回车
                if (j + 2 < output_size - 1) {
                    output[j++] = '\\';
                    output[j++] = 'r';
                }
                break;
            case '\t':  // 制表符
                if (j + 2 < output_size - 1) {
                    output[j++] = '\\';
                    output[j++] = 't';
                }
                break;
            default:
                output[j++] = input[i];
                break;
        }
        i++;
    }
    output[j] = '\0';
}

/**
 * @brief 从JSON文件加载图书数据到链表
 */
Book* store_load_books_from_json(const char *filename) {
    if (!filename) {
        return NULL;
    }

    FILE *file = fopen(filename, "r");
    if (!file) {
        // 文件不存在时返回空链表（不报错）
        return NULL;
    }

    Book *head = NULL;
    char line[1024];
    char isbn[MAX_ISBN_LEN] = {0};
    char title[MAX_TITLE_LEN] = {0};
    char author[MAX_AUTHOR_LEN] = {0};
    char publisher[MAX_PUBLISHER_LEN] = {0};
    int total_count = 0, available_count = 0, borrow_count = 0;
    int in_book = 0;
    char key[256] = {0};
    char value[512] = {0};

    // 简单的JSON解析（支持基本格式）
    while (fgets(line, sizeof(line), file)) {
        // 去除首尾空白
        char *trimmed = line;
        while (isspace((unsigned char)*trimmed)) trimmed++;
        
        // 跳过注释和空行
        if (*trimmed == '\0' || *trimmed == '#') {
            continue;
        }

        // 检查是否开始新对象
        if (strstr(trimmed, "{") != NULL) {
            // 重置当前图书数据
            memset(isbn, 0, sizeof(isbn));
            memset(title, 0, sizeof(title));
            memset(author, 0, sizeof(author));
            memset(publisher, 0, sizeof(publisher));
            total_count = 0;
            available_count = 0;
            borrow_count = 0;
            in_book = 1;
            continue;
        }

        // 检查是否结束对象
        if (strstr(trimmed, "}") != NULL && in_book) {
            // 创建图书节点
            if (strlen(isbn) > 0) {
                Book *book = book_create(isbn, title, author, publisher, total_count);
                if (book) {
                    book->available_count = available_count;
                    book->borrow_count = borrow_count;
                    book_add(&head, book);
                }
            }
            in_book = 0;
            continue;
        }

        // 解析键值对
        if (in_book) {
            // 提取键和值（简化解析）
            if (sscanf(trimmed, "\"%255[^\"]\":\"%511[^\"]\"", key, value) == 2 ||
                sscanf(trimmed, "\"%255[^\"]\": %d", key, &total_count) == 2) {
                
                // 移除转义字符（简化处理）
                if (strcmp(key, "isbn") == 0) {
                    strncpy(isbn, value, MAX_ISBN_LEN - 1);
                } else if (strcmp(key, "title") == 0) {
                    strncpy(title, value, MAX_TITLE_LEN - 1);
                } else if (strcmp(key, "author") == 0) {
                    strncpy(author, value, MAX_AUTHOR_LEN - 1);
                } else if (strcmp(key, "publisher") == 0) {
                    strncpy(publisher, value, MAX_PUBLISHER_LEN - 1);
                } else if (strcmp(key, "total_count") == 0) {
                    // total_count已在sscanf中设置
                } else if (strcmp(key, "available_count") == 0) {
                    sscanf(trimmed, "\"%255[^\"]\": %d", key, &available_count);
                } else if (strcmp(key, "borrow_count") == 0) {
                    sscanf(trimmed, "\"%255[^\"]\": %d", key, &borrow_count);
                }
            }
        }
    }

    fclose(file);
    return head;
}

/**
 * @brief 将图书链表保存到JSON文件
 */
bool store_save_books_to_json(Book *head, const char *filename) {
    if (!filename) {
        return false;
    }

    FILE *file = fopen(filename, "w");
    if (!file) {
        return false;
    }

    fprintf(file, "[\n");
    
    Book *current = head;
    int first = 1;
    char escaped_value[1024];

    while (current) {
        if (!first) {
            fprintf(file, ",\n");
        }
        first = 0;

        fprintf(file, "  {\n");
        
        // ISBN
        json_escape_string(current->isbn, escaped_value, sizeof(escaped_value));
        fprintf(file, "    \"isbn\": \"%s\",\n", escaped_value);
        
        // 书名
        json_escape_string(current->title, escaped_value, sizeof(escaped_value));
        fprintf(file, "    \"title\": \"%s\",\n", escaped_value);
        
        // 作者
        json_escape_string(current->author, escaped_value, sizeof(escaped_value));
        fprintf(file, "    \"author\": \"%s\",\n", escaped_value);
        
        // 出版社
        json_escape_string(current->publisher, escaped_value, sizeof(escaped_value));
        fprintf(file, "    \"publisher\": \"%s\",\n", escaped_value);
        
        // 数量信息
        fprintf(file, "    \"total_count\": %d,\n", current->total_count);
        fprintf(file, "    \"available_count\": %d,\n", current->available_count);
        fprintf(file, "    \"borrow_count\": %d\n", current->borrow_count);
        
        fprintf(file, "  }");
        
        current = current->next;
    }

    fprintf(file, "\n]\n");
    fclose(file);
    return true;
}

/**
 * @brief 将图书链表导出为JSON文件（同保存功能）
 */
bool store_export_books_to_json(Book *head, const char *filename) {
    return store_save_books_to_json(head, filename);
}

/* ========== 二进制文件操作实现（借阅记录） ========== */

/**
 * @brief 从二进制文件加载借阅记录到链表
 */
BorrowRecord* store_load_records_from_binary(const char *filename) {
    if (!filename) {
        return NULL;
    }

    FILE *file = fopen(filename, "rb");
    if (!file) {
        // 文件不存在时返回空链表
        return NULL;
    }

    BorrowRecord *head = NULL;
    
    // 读取记录数量（文件开头）
    int count = 0;
    if (fread(&count, sizeof(int), 1, file) != 1) {
        fclose(file);
        return NULL;
    }

    // 读取每条记录
    for (int i = 0; i < count; i++) {
        BorrowRecord record;
        if (fread(&record, sizeof(BorrowRecord), 1, file) != 1) {
            break;
        }

        // 创建新节点并复制数据
        BorrowRecord *new_record = borrow_record_create(
            record.isbn, 
            record.borrower, 
            record.borrow_time
        );
        if (new_record) {
            new_record->return_time = record.return_time;
            borrow_record_add(&head, new_record);
        }
    }

    fclose(file);
    return head;
}

/**
 * @brief 将借阅记录链表保存到二进制文件
 */
bool store_save_records_to_binary(BorrowRecord *head, const char *filename) {
    if (!filename) {
        return false;
    }

    FILE *file = fopen(filename, "wb");
    if (!file) {
        return false;
    }

    // 计算记录数量
    int count = borrow_record_list_count(head);
    
    // 写入记录数量
    if (fwrite(&count, sizeof(int), 1, file) != 1) {
        fclose(file);
        return false;
    }

    // 写入每条记录（逆序写入，因为链表是逆序的）
    BorrowRecord *records = NULL;
    BorrowRecord *current = head;
    
    // 先收集所有记录到临时数组（正序）
    while (current) {
        BorrowRecord *record = borrow_record_create(
            current->isbn,
            current->borrower,
            current->borrow_time
        );
        if (record) {
            record->return_time = current->return_time;
            borrow_record_add(&records, record);
        }
        current = current->next;
    }

    // 反转链表
    BorrowRecord *prev = NULL;
    BorrowRecord *curr = records;
    while (curr) {
        BorrowRecord *next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    records = prev;

    // 写入文件
    current = records;
    while (current) {
        if (fwrite(current, sizeof(BorrowRecord), 1, file) != 1) {
            borrow_record_list_free(&records);
            fclose(file);
            return false;
        }
        current = current->next;
    }

    borrow_record_list_free(&records);
    fclose(file);
    return true;
}

/**
 * @brief 将借阅记录链表导出为二进制文件的副本
 */
bool store_export_records_to_binary(BorrowRecord *head, const char *filename) {
    return store_save_records_to_binary(head, filename);
}

/* ========== CSV文件导出函数实现 ========== */

/**
 * @brief 将图书链表导出为CSV文件
 */
bool store_export_books_to_csv(Book *head, const char *filename) {
    if (!filename) {
        return false;
    }

    FILE *file = fopen(filename, "w");
    if (!file) {
        return false;
    }

    // 写入CSV表头
    fprintf(file, "ISBN,书名,作者,出版社,总数量,可借数量,借阅次数\n");

    // 写入数据行
    Book *current = head;
    while (current) {
        fprintf(file, "\"%s\",\"%s\",\"%s\",\"%s\",%d,%d,%d\n",
                current->isbn,
                current->title,
                current->author,
                current->publisher,
                current->total_count,
                current->available_count,
                current->borrow_count);
        current = current->next;
    }

    fclose(file);
    return true;
}

/**
 * @brief 将借阅记录链表导出为CSV文件
 */
bool store_export_records_to_csv(BorrowRecord *head, const char *filename) {
    if (!filename) {
        return false;
    }

    FILE *file = fopen(filename, "w");
    if (!file) {
        return false;
    }

    // 写入CSV表头
    fprintf(file, "ISBN,借阅人,借阅时间,归还时间\n");

    // 写入数据行
    BorrowRecord *current = head;
    char borrow_time_str[64];
    char return_time_str[64];
    
    while (current) {
        // 格式化时间
        struct tm *tm_info = localtime(&current->borrow_time);
        strftime(borrow_time_str, sizeof(borrow_time_str), "%Y-%m-%d %H:%M:%S", tm_info);
        
        if (current->return_time > 0) {
            tm_info = localtime(&current->return_time);
            strftime(return_time_str, sizeof(return_time_str), "%Y-%m-%d %H:%M:%S", tm_info);
        } else {
            strcpy(return_time_str, "未归还");
        }

        fprintf(file, "\"%s\",\"%s\",\"%s\",\"%s\"\n",
                current->isbn,
                current->borrower,
                borrow_time_str,
                return_time_str);
        current = current->next;
    }

    fclose(file);
    return true;
}

/**
 * @brief 将借阅记录链表导出为JSON文件
 */
bool store_export_records_to_json(BorrowRecord *head, const char *filename) {
    if (!filename) {
        return false;
    }

    FILE *file = fopen(filename, "w");
    if (!file) {
        return false;
    }

    fprintf(file, "[\n");
    
    BorrowRecord *current = head;
    int first = 1;
    char escaped_value[512];
    char time_str[64];

    while (current) {
        if (!first) {
            fprintf(file, ",\n");
        }
        first = 0;

        fprintf(file, "  {\n");
        
        // ISBN
        json_escape_string(current->isbn, escaped_value, sizeof(escaped_value));
        fprintf(file, "    \"isbn\": \"%s\",\n", escaped_value);
        
        // 借阅人
        json_escape_string(current->borrower, escaped_value, sizeof(escaped_value));
        fprintf(file, "    \"borrower\": \"%s\",\n", escaped_value);
        
        // 借阅时间
        struct tm *tm_info = localtime(&current->borrow_time);
        strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);
        json_escape_string(time_str, escaped_value, sizeof(escaped_value));
        fprintf(file, "    \"borrow_time\": \"%s\",\n", escaped_value);
        
        // 归还时间
        if (current->return_time > 0) {
            tm_info = localtime(&current->return_time);
            strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);
            json_escape_string(time_str, escaped_value, sizeof(escaped_value));
            fprintf(file, "    \"return_time\": \"%s\"\n", escaped_value);
        } else {
            fprintf(file, "    \"return_time\": null\n");
        }
        
        fprintf(file, "  }");
        
        current = current->next;
    }

    fprintf(file, "\n]\n");
    fclose(file);
    return true;
}

/**
 * @file main.c
 * @brief 程序主入口 - 简易图书馆管理系统
 * @author Library Management System
 * @date 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data.h"
#include "store.h"
#include "logic.h"
#include "cli.h"
#include <windows.h>
#ifdef _WIN32
#endif

/* ========== 常量定义 ========== */
#define BOOKS_FILE "books.json"           // 图书数据JSON文件
#define RECORDS_FILE "records.bin"        // 借阅记录二进制文件

/**
 * @brief 主函数
 * 
 */
int main(void) {
    printf("欢迎使用简易图书馆管理系统\n");
    #ifdef _WIN32                          //设置为仅在WINDOWS下编译，以支持UTF-8编码输出
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    printf("========================================\n");
    printf("      简易图书馆管理系统\n");
    printf("      正在初始化...\n");
    printf("========================================\n");

    // 初始化数据
    Book *books = NULL;
    BorrowRecord *records = NULL;

    // 从文件加载数据
    printf("正在加载图书数据...\n");
    books = store_load_books_from_json(BOOKS_FILE);
    if (books) {
        int count = book_list_count(books);
        printf("成功加载 %d 本图书\n", count);
    } else {
        printf("图书数据文件不存在或为空，将创建新数据\n");
    }

    printf("正在加载借阅记录...\n");
    records = store_load_records_from_binary(RECORDS_FILE);
    if (records) {
        int count = borrow_record_list_count(records);
        printf("成功加载 %d 条借阅记录\n", count);
    } else {
        printf("借阅记录文件不存在或为空\n");
    }

    printf("\n系统初始化完成！\n");

    // 主循环
    bool running = true;
    while (running) {
        running = cli_process_command(&books, &records);
        
        // 每次操作后自动保存数据
        if (running) {
            printf("\n正在保存数据...\n");
            if (store_save_books_to_json(books, BOOKS_FILE)) {
                printf("图书数据保存成功\n");
            } else {
                printf("警告：图书数据保存失败\n");
            }
            
            if (store_save_records_to_binary(records, RECORDS_FILE)) {
                printf("借阅记录保存成功\n");
            } else {
                printf("警告：借阅记录保存失败\n");
            }
        }
    }

    // 退出前保存数据
    printf("\n正在保存数据...\n");
    store_save_books_to_json(books, BOOKS_FILE);
    store_save_records_to_binary(records, RECORDS_FILE);

    // 释放内存
    book_list_free(&books);
    borrow_record_list_free(&records);

    printf("程序已退出，感谢使用！\n");
    return 0;
}
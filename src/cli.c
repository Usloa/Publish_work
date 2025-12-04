/**
 * @file cli.c
 * @brief 命令行界面模块实现 - 提供用户交互接口
 * @author Library Management System
 * @date 2024
 */

#include "cli.h"
#include "logic.h"
#include "store.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

/**
 * @brief 显示主菜单
 */
void cli_show_menu(void) {
    printf("\n");
    printf("========================================\n");
    printf("      简易图书馆管理系统\n");
    printf("========================================\n");
    printf("1.  添加图书\n");
    printf("2.  按ISBN查询图书\n");
    printf("3.  按书名查询图书\n");
    printf("4.  按作者查询图书\n");
    printf("5.  借阅图书\n");
    printf("6.  归还图书\n");
    printf("7.  按库存量排序\n");
    printf("8.  按借阅量排序\n");
    printf("9.  显示所有图书\n");
    printf("10. 显示借阅记录\n");
    printf("11. 导出图书数据（JSON）\n");
    printf("12. 导出图书数据（CSV）\n");
    printf("13. 导出借阅记录（JSON）\n");
    printf("14. 导出借阅记录（CSV）\n");
    printf("15. 显示统计信息\n");
    printf("0.  退出程序\n");
    printf("========================================\n");
    printf("请选择操作 (0-15): ");
}

/**
 * @brief 清理输入缓冲区
 */
void cli_clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // 清空缓冲区
    }
}

/**
 * @brief 安全读取字符串输入
 */
bool cli_read_string(char *buffer, int size) {
    if (!buffer || size <= 0) {
        return false;
    }

    if (fgets(buffer, size, stdin) == NULL) {
        return false;
    }

    // 移除换行符
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }

    return true;
}

/**
 * @brief 安全读取整数输入
 */
bool cli_read_int(int *value) {
    if (!value) {
        return false;
    }

    char buffer[256];
    if (!cli_read_string(buffer, sizeof(buffer))) {
        return false;
    }

    char *endptr;
    *value = (int)strtol(buffer, &endptr, 10);
    
    // 检查是否成功转换
    if (*endptr != '\0' && *endptr != '\n') {
        return false;
    }

    return true;
}

/**
 * @brief 显示图书信息
 */
void cli_show_book(Book *book) {
    if (!book) {
        printf("图书信息为空\n");
        return;
    }

    printf("----------------------------------------\n");
    printf("ISBN:           %s\n", book->isbn);
    printf("书名:           %s\n", book->title);
    printf("作者:           %s\n", book->author);
    printf("出版社:         %s\n", book->publisher);
    printf("总数量:         %d\n", book->total_count);
    printf("可借数量:       %d\n", book->available_count);
    printf("借阅次数:       %d\n", book->borrow_count);
    printf("----------------------------------------\n");
}

/**
 * @brief 显示借阅记录信息
 */
void cli_show_record(BorrowRecord *record) {
    if (!record) {
        printf("借阅记录为空\n");
        return;
    }

    char borrow_time_str[64];
    char return_time_str[64];
    
    struct tm *tm_info = localtime(&record->borrow_time);
    strftime(borrow_time_str, sizeof(borrow_time_str), "%Y-%m-%d %H:%M:%S", tm_info);
    
    if (record->return_time > 0) {
        tm_info = localtime(&record->return_time);
        strftime(return_time_str, sizeof(return_time_str), "%Y-%m-%d %H:%M:%S", tm_info);
    } else {
        strcpy(return_time_str, "未归还");
    }

    printf("----------------------------------------\n");
    printf("ISBN:           %s\n", record->isbn);
    printf("借阅人:         %s\n", record->borrower);
    printf("借阅时间:       %s\n", borrow_time_str);
    printf("归还时间:       %s\n", return_time_str);
    printf("----------------------------------------\n");
}

/**
 * @brief 处理用户输入并执行相应操作
 */
bool cli_process_command(Book **books, BorrowRecord **records) {
    int choice;
    char input_buffer[512];
    char isbn[MAX_ISBN_LEN];
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    char publisher[MAX_PUBLISHER_LEN];
    char borrower[MAX_BORROWER_LEN];
    int total_count;
    Book *results[100];
    int result_count;

    cli_show_menu();
    
    if (!cli_read_int(&choice)) {
        printf("无效的输入，请输入数字\n");
        return true;
    }

    switch (choice) {
        case 0:  // 退出程序
            printf("感谢使用，再见！\n");
            return false;

        case 1:  // 添加图书
            printf("\n=== 添加图书 ===\n");
            printf("请输入ISBN: ");
            if (!cli_read_string(isbn, sizeof(isbn))) break;
            
            printf("请输入书名: ");
            if (!cli_read_string(title, sizeof(title))) break;
            
            printf("请输入作者: ");
            if (!cli_read_string(author, sizeof(author))) break;
            
            printf("请输入出版社: ");
            if (!cli_read_string(publisher, sizeof(publisher))) break;
            
            printf("请输入总数量: ");
            if (!cli_read_int(&total_count) || total_count < 0) {
                printf("无效的数量\n");
                break;
            }

            if (logic_add_book(books, isbn, title, author, publisher, total_count)) {
                printf("图书添加成功！\n");
            } else {
                printf("添加失败：ISBN已存在或数据无效\n");
            }
            break;

        case 2:  // 按ISBN查询
            printf("\n=== 按ISBN查询图书 ===\n");
            printf("请输入ISBN: ");
            if (!cli_read_string(isbn, sizeof(isbn))) break;
            
            Book *book = logic_search_by_isbn(*books, isbn);
            if (book) {
                cli_show_book(book);
            } else {
                printf("未找到ISBN为 %s 的图书\n", isbn);
            }
            break;

        case 3:  // 按书名查询
            printf("\n=== 按书名查询图书 ===\n");
            printf("请输入书名关键字: ");
            if (!cli_read_string(title, sizeof(title))) break;
            
            result_count = logic_search_by_title(*books, title, results, 100);
            if (result_count > 0) {
                printf("找到 %d 本图书：\n", result_count);
                for (int i = 0; i < result_count; i++) {
                    cli_show_book(results[i]);
                }
            } else {
                printf("未找到包含 '%s' 的图书\n", title);
            }
            break;

        case 4:  // 按作者查询
            printf("\n=== 按作者查询图书 ===\n");
            printf("请输入作者关键字: ");
            if (!cli_read_string(author, sizeof(author))) break;
            
            result_count = logic_search_by_author(*books, author, results, 100);
            if (result_count > 0) {
                printf("找到 %d 本图书：\n", result_count);
                for (int i = 0; i < result_count; i++) {
                    cli_show_book(results[i]);
                }
            } else {
                printf("未找到作者包含 '%s' 的图书\n", author);
            }
            break;

        case 5:  // 借阅图书
            printf("\n=== 借阅图书 ===\n");
            printf("请输入ISBN: ");
            if (!cli_read_string(isbn, sizeof(isbn))) break;
            
            printf("请输入借阅人姓名: ");
            if (!cli_read_string(borrower, sizeof(borrower))) break;
            
            if (logic_borrow_book(*books, records, isbn, borrower)) {
                printf("借阅成功！\n");
            } else {
                printf("借阅失败：图书不存在或库存不足\n");
            }
            break;

        case 6:  // 归还图书
            printf("\n=== 归还图书 ===\n");
            printf("请输入ISBN: ");
            if (!cli_read_string(isbn, sizeof(isbn))) break;
            
            printf("请输入借阅人姓名: ");
            if (!cli_read_string(borrower, sizeof(borrower))) break;
            
            if (logic_return_book(*books, *records, isbn, borrower)) {
                printf("归还成功！\n");
            } else {
                printf("归还失败：未找到对应的借阅记录\n");
            }
            break;

        case 7:  // 按库存量排序
            printf("\n=== 按库存量排序 ===\n");
            logic_sort_by_stock(books);
            printf("排序完成（按可借数量降序）\n");
            break;

        case 8:  // 按借阅量排序
            printf("\n=== 按借阅量排序 ===\n");
            logic_sort_by_borrow_count(books);
            printf("排序完成（按借阅次数降序）\n");
            break;

        case 9:  // 显示所有图书
            printf("\n=== 所有图书 ===\n");
            if (!*books) {
                printf("暂无图书\n");
            } else {
                Book *current = *books;
                int count = 0;
                while (current) {
                    count++;
                    printf("\n[%d]\n", count);
                    cli_show_book(current);
                    current = current->next;
                }
                printf("共 %d 本图书\n", count);
            }
            break;

        case 10:  // 显示借阅记录
            printf("\n=== 借阅记录 ===\n");
            if (!*records) {
                printf("暂无借阅记录\n");
            } else {
                BorrowRecord *current = *records;
                int count = 0;
                while (current) {
                    count++;
                    printf("\n[%d]\n", count);
                    cli_show_record(current);
                    current = current->next;
                }
                printf("共 %d 条记录\n", count);
            }
            break;

        case 11:  // 导出图书数据（JSON）
            printf("\n=== 导出图书数据（JSON） ===\n");
            printf("请输入文件名（如：books_export.json）: ");
            if (!cli_read_string(input_buffer, sizeof(input_buffer))) break;
            
            if (store_export_books_to_json(*books, input_buffer)) {
                printf("导出成功：%s\n", input_buffer);
            } else {
                printf("导出失败\n");
            }
            break;

        case 12:  // 导出图书数据（CSV）
            printf("\n=== 导出图书数据（CSV） ===\n");
            printf("请输入文件名（如：books_export.csv）: ");
            if (!cli_read_string(input_buffer, sizeof(input_buffer))) break;
            
            if (store_export_books_to_csv(*books, input_buffer)) {
                printf("导出成功：%s\n", input_buffer);
            } else {
                printf("导出失败\n");
            }
            break;

        case 13:  // 导出借阅记录（JSON）
            printf("\n=== 导出借阅记录（JSON） ===\n");
            printf("请输入文件名（如：records_export.json）: ");
            if (!cli_read_string(input_buffer, sizeof(input_buffer))) break;
            
            if (store_export_records_to_json(*records, input_buffer)) {
                printf("导出成功：%s\n", input_buffer);
            } else {
                printf("导出失败\n");
            }
            break;

        case 14:  // 导出借阅记录（CSV）
            printf("\n=== 导出借阅记录（CSV） ===\n");
            printf("请输入文件名（如：records_export.csv）: ");
            if (!cli_read_string(input_buffer, sizeof(input_buffer))) break;
            
            if (store_export_records_to_csv(*records, input_buffer)) {
                printf("导出成功：%s\n", input_buffer);
            } else {
                printf("导出失败\n");
            }
            break;

        case 15:  // 显示统计信息
            printf("\n=== 统计信息 ===\n");
            {
                int total_books = 0, total_stock = 0, total_available = 0;
                logic_get_stock_statistics(*books, &total_books, &total_stock, &total_available);
                
                printf("图书种类总数:   %d\n", total_books);
                printf("图书总库存量:   %d\n", total_stock);
                printf("可借图书数量:   %d\n", total_available);
                printf("已借出数量:     %d\n", total_stock - total_available);
                printf("借阅记录总数:   %d\n", borrow_record_list_count(*records));
            }
            break;

        default:
            printf("无效的选择，请输入 0-15 之间的数字\n");
            break;
    }

    return true;
}

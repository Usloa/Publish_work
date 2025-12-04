/**
 * @file cli.h
 * @brief 命令行界面模块 - 提供用户交互接口
 * @author Library Management System
 * @date 2024
 */

#ifndef CLI_H
#define CLI_H

#include "data.h"

/**
 * @brief 显示主菜单
 */
void cli_show_menu(void);

/**
 * @brief 处理用户输入并执行相应操作
 * @param books 图书链表头指针的地址
 * @param records 借阅记录链表头指针的地址
 * @return 返回false表示退出程序，true表示继续
 */
bool cli_process_command(Book **books, BorrowRecord **records);

/**
 * @brief 显示图书信息
 * @param book 图书指针
 */
void cli_show_book(Book *book);

/**
 * @brief 显示借阅记录信息
 * @param record 借阅记录指针
 */
void cli_show_record(BorrowRecord *record);

/**
 * @brief 清理输入缓冲区
 */
void cli_clear_input(void);

/**
 * @brief 安全读取字符串输入
 * @param buffer 缓冲区
 * @param size 缓冲区大小
 * @return 成功返回true，失败返回false
 */
bool cli_read_string(char *buffer, int size);

/**
 * @brief 安全读取整数输入
 * @param value 输出参数：读取的整数值
 * @return 成功返回true，失败返回false
 */
bool cli_read_int(int *value);

#endif // CLI_H

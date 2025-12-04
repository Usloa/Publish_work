/**
 * @file store.h
 * @brief 存储接口模块 - 处理JSON和二进制文件的读写操作
 * @author Library Management System
 * @date 2024
 */

#ifndef STORE_H
#define STORE_H

#include "data.h"

/* ========== JSON文件操作函数 ========== */

/**
 * @brief 从JSON文件加载图书数据到链表
 * @param filename JSON文件路径
 * @return 成功返回链表头指针，失败返回NULL
 */
Book* store_load_books_from_json(const char *filename);

/**
 * @brief 将图书链表保存到JSON文件
 * @param head 图书链表头指针
 * @param filename JSON文件路径
 * @return 成功返回true，失败返回false
 */
bool store_save_books_to_json(Book *head, const char *filename);

/**
 * @brief 将图书链表导出为JSON文件
 * @param head 图书链表头指针
 * @param filename 导出文件路径
 * @return 成功返回true，失败返回false
 */
bool store_export_books_to_json(Book *head, const char *filename);

/* ========== 二进制文件操作函数（借阅记录） ========== */

/**
 * @brief 从二进制文件加载借阅记录到链表
 * @param filename 二进制文件路径
 * @return 成功返回链表头指针，失败返回NULL
 */
BorrowRecord* store_load_records_from_binary(const char *filename);

/**
 * @brief 将借阅记录链表保存到二进制文件
 * @param head 借阅记录链表头指针
 * @param filename 二进制文件路径
 * @return 成功返回true，失败返回false
 */
bool store_save_records_to_binary(BorrowRecord *head, const char *filename);

/**
 * @brief 将借阅记录链表导出为二进制文件的副本
 * @param head 借阅记录链表头指针
 * @param filename 导出文件路径
 * @return 成功返回true，失败返回false
 */
bool store_export_records_to_binary(BorrowRecord *head, const char *filename);

/* ========== CSV文件导出函数 ========== */

/**
 * @brief 将图书链表导出为CSV文件
 * @param head 图书链表头指针
 * @param filename CSV文件路径
 * @return 成功返回true，失败返回false
 */
bool store_export_books_to_csv(Book *head, const char *filename);

/**
 * @brief 将借阅记录链表导出为CSV文件
 * @param head 借阅记录链表头指针
 * @param filename CSV文件路径
 * @return 成功返回true，失败返回false
 */
bool store_export_records_to_csv(BorrowRecord *head, const char *filename);

/**
 * @brief 将借阅记录链表导出为JSON文件
 * @param head 借阅记录链表头指针
 * @param filename JSON文件路径
 * @return 成功返回true，失败返回false
 */
bool store_export_records_to_json(BorrowRecord *head, const char *filename);

#endif // STORE_H

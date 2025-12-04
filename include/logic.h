/**
 * @file logic.h
 * @brief 业务逻辑模块 - 实现图书管理的核心业务功能
 * @author Library Management System
 * @date 2024
 */

#ifndef LOGIC_H
#define LOGIC_H

#include "data.h"

/* ========== 图书管理业务函数 ========== */

/**
 * @brief 添加新图书（带ISBN冲突检测）
 * @param head 图书链表头指针的地址
 * @param isbn ISBN号
 * @param title 书名
 * @param author 作者
 * @param publisher 出版社
 * @param total_count 总数量
 * @return 成功返回true，ISBN冲突或失败返回false
 */
bool logic_add_book(Book **head, const char *isbn, const char *title,
                    const char *author, const char *publisher, int total_count);

/**
 * @brief 根据ISBN精确查询图书
 * @param head 图书链表头指针
 * @param isbn ISBN号
 * @return 找到返回图书指针，否则返回NULL
 */
Book* logic_search_by_isbn(Book *head, const char *isbn);

/**
 * @brief 根据书名模糊查询图书
 * @param head 图书链表头指针
 * @param title 书名关键字
 * @param results 输出参数，存储匹配结果的数组（需要调用者分配足够空间）
 * @param max_results 最大结果数量
 * @return 实际找到的匹配数量
 */
int logic_search_by_title(Book *head, const char *title, Book **results, 
                          int max_results);

/**
 * @brief 根据作者模糊查询图书
 * @param head 图书链表头指针
 * @param author 作者关键字
 * @param results 输出参数，存储匹配结果的数组（需要调用者分配足够空间）
 * @param max_results 最大结果数量
 * @return 实际找到的匹配数量
 */
int logic_search_by_author(Book *head, const char *author, Book **results,
                           int max_results);

/**
 * @brief 借阅图书
 * @param books 图书链表头指针
 * @param records 借阅记录链表头指针的地址
 * @param isbn ISBN号
 * @param borrower 借阅人
 * @return 成功返回true，失败返回false
 */
bool logic_borrow_book(Book *books, BorrowRecord **records, 
                       const char *isbn, const char *borrower);

/**
 * @brief 归还图书
 * @param books 图书链表头指针
 * @param records 借阅记录链表头指针
 * @param isbn ISBN号
 * @param borrower 借阅人
 * @return 成功返回true，失败返回false
 */
bool logic_return_book(Book *books, BorrowRecord *records,
                       const char *isbn, const char *borrower);

/* ========== 排序统计函数 ========== */

/**
 * @brief 按库存量对图书链表进行快速排序（降序）
 * @param head 图书链表头指针的地址
 */
void logic_sort_by_stock(Book **head);

/**
 * @brief 按借阅量对图书链表进行快速排序（降序）
 * @param head 图书链表头指针的地址
 */
void logic_sort_by_borrow_count(Book **head);

/**
 * @brief 获取图书库存统计信息
 * @param head 图书链表头指针
 * @param total_books 输出参数：图书种类总数
 * @param total_stock 输出参数：总库存量
 * @param total_available 输出参数：可借数量
 */
void logic_get_stock_statistics(Book *head, int *total_books, 
                                int *total_stock, int *total_available);

#endif // LOGIC_H

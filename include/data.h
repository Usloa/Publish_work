/**
 * @file data.h
 * @brief 数据容器模块 - 定义图书和借阅记录的数据结构
 * @author Library Management System
 * @date 2024
 */

#ifndef DATA_H
#define DATA_H

#include <stdbool.h>
#include <time.h>

/* ========== 常量定义 ========== */
#define MAX_ISBN_LEN 20          // ISBN最大长度
#define MAX_TITLE_LEN 200        // 书名最大长度
#define MAX_AUTHOR_LEN 100       // 作者最大长度
#define MAX_PUBLISHER_LEN 100    // 出版社最大长度
#define MAX_BORROWER_LEN 50      // 借阅人姓名最大长度

/* ========== 数据结构定义 ========== */

/**
 * @brief 图书信息结构体
 */
typedef struct Book {
    char isbn[MAX_ISBN_LEN];         // ISBN号
    char title[MAX_TITLE_LEN];       // 书名
    char author[MAX_AUTHOR_LEN];     // 作者
    char publisher[MAX_PUBLISHER_LEN]; // 出版社
    int total_count;                 // 总数量
    int available_count;             // 可借数量
    int borrow_count;                // 借阅次数
    struct Book *next;               // 链表指针
} Book;

/**
 * @brief 借阅记录结构体
 */
typedef struct BorrowRecord {
    char isbn[MAX_ISBN_LEN];         // 图书ISBN
    char borrower[MAX_BORROWER_LEN]; // 借阅人
    time_t borrow_time;              // 借阅时间（Unix时间戳）
    time_t return_time;              // 归还时间（Unix时间戳，0表示未归还）
    struct BorrowRecord *next;       // 链表指针
} BorrowRecord;

/* ========== 图书链表操作函数 ========== */

/**
 * @brief 创建新的图书节点
 * @param isbn ISBN号
 * @param title 书名
 * @param author 作者
 * @param publisher 出版社
 * @param total_count 总数量
 * @return 成功返回新节点指针，失败返回NULL
 */
Book* book_create(const char *isbn, const char *title, 
                  const char *author, const char *publisher, int total_count);

/**
 * @brief 在图书链表中查找指定ISBN的图书
 * @param head 链表头指针
 * @param isbn ISBN号
 * @return 找到返回节点指针，否则返回NULL
 */
Book* book_find_by_isbn(Book *head, const char *isbn);

/**
 * @brief 向图书链表添加新节点（不检查重复）
 * @param head 链表头指针的地址
 * @param book 要添加的图书节点
 */
void book_add(Book **head, Book *book);

/**
 * @brief 删除指定ISBN的图书节点
 * @param head 链表头指针的地址
 * @param isbn ISBN号
 * @return 成功返回true，失败返回false
 */
bool book_remove(Book **head, const char *isbn);

/**
 * @brief 释放图书链表所有内存
 * @param head 链表头指针的地址
 */
void book_list_free(Book **head);

/**
 * @brief 获取图书链表的节点数量
 * @param head 链表头指针
 * @return 节点数量
 */
int book_list_count(Book *head);

/* ========== 借阅记录链表操作函数 ========== */

/**
 * @brief 创建新的借阅记录节点
 * @param isbn ISBN号
 * @param borrower 借阅人
 * @param borrow_time 借阅时间
 * @return 成功返回新节点指针，失败返回NULL
 */
BorrowRecord* borrow_record_create(const char *isbn, const char *borrower, 
                                   time_t borrow_time);

/**
 * @brief 向借阅记录链表添加新节点
 * @param head 链表头指针的地址
 * @param record 要添加的记录节点
 */
void borrow_record_add(BorrowRecord **head, BorrowRecord *record);

/**
 * @brief 归还图书（更新借阅记录的归还时间）
 * @param head 链表头指针
 * @param isbn ISBN号
 * @param borrower 借阅人
 * @return 成功返回true，失败返回false
 */
bool borrow_record_return(BorrowRecord *head, const char *isbn, 
                          const char *borrower);

/**
 * @brief 释放借阅记录链表所有内存
 * @param head 链表头指针的地址
 */
void borrow_record_list_free(BorrowRecord **head);

/**
 * @brief 获取借阅记录链表的节点数量
 * @param head 链表头指针
 * @return 节点数量
 */
int borrow_record_list_count(BorrowRecord *head);

/* ========== 辅助函数 ========== */

/**
 * @brief 模糊匹配字符串（用于书名/作者搜索）
 * @param text 主文本
 * @param pattern 匹配模式
 * @return 匹配返回true，否则返回false
 */
bool fuzzy_match(const char *text, const char *pattern);

#endif // DATA_H

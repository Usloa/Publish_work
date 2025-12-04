/**
 * @file data.c
 * @brief 数据容器模块实现 - 图书和借阅记录的数据结构操作
 * @author Library Management System
 * @date 2024
 */

#include "data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ========== 图书链表操作实现 ========== */

/**
 * @brief 创建新的图书节点
 */
Book* book_create(const char *isbn, const char *title, 
                  const char *author, const char *publisher, int total_count) {
    // 参数验证
    if (!isbn || !title || !author || !publisher || total_count < 0) {
        return NULL;
    }

    // 分配内存
    Book *book = (Book*)malloc(sizeof(Book));
    if (!book) {
        return NULL;
    }

    // 初始化结构体
    memset(book, 0, sizeof(Book));
    
    // 复制字符串数据
    strncpy(book->isbn, isbn, MAX_ISBN_LEN - 1);
    strncpy(book->title, title, MAX_TITLE_LEN - 1);
    strncpy(book->author, author, MAX_AUTHOR_LEN - 1);
    strncpy(book->publisher, publisher, MAX_PUBLISHER_LEN - 1);
    
    // 设置数量
    book->total_count = total_count;
    book->available_count = total_count;  // 初始可借数量等于总数量
    book->borrow_count = 0;               // 初始借阅次数为0
    book->next = NULL;

    return book;
}

/**
 * @brief 在图书链表中查找指定ISBN的图书
 */
Book* book_find_by_isbn(Book *head, const char *isbn) {
    if (!isbn) {
        return NULL;
    }

    Book *current = head;
    while (current) {
        if (strcmp(current->isbn, isbn) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

/**
 * @brief 向图书链表添加新节点（头部插入）
 */
void book_add(Book **head, Book *book) {
    if (!book || !head) {
        return;
    }
    
    book->next = *head;
    *head = book;
}

/**
 * @brief 删除指定ISBN的图书节点
 */
bool book_remove(Book **head, const char *isbn) {
    if (!head || !isbn || !*head) {
        return false;
    }

    // 如果删除的是头节点
    if (strcmp((*head)->isbn, isbn) == 0) {
        Book *temp = *head;
        *head = (*head)->next;
        free(temp);
        return true;
    }

    // 查找要删除的节点
    Book *current = *head;
    while (current->next) {
        if (strcmp(current->next->isbn, isbn) == 0) {
            Book *temp = current->next;
            current->next = current->next->next;
            free(temp);
            return true;
        }
        current = current->next;
    }

    return false;
}

/**
 * @brief 释放图书链表所有内存
 */
void book_list_free(Book **head) {
    if (!head) {
        return;
    }

    Book *current = *head;
    while (current) {
        Book *next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;
}

/**
 * @brief 获取图书链表的节点数量
 */
int book_list_count(Book *head) {
    int count = 0;
    Book *current = head;
    while (current) {
        count++;
        current = current->next;
    }
    return count;
}

/* ========== 借阅记录链表操作实现 ========== */

/**
 * @brief 创建新的借阅记录节点
 */
BorrowRecord* borrow_record_create(const char *isbn, const char *borrower, 
                                   time_t borrow_time) {
    if (!isbn || !borrower) {
        return NULL;
    }

    BorrowRecord *record = (BorrowRecord*)malloc(sizeof(BorrowRecord));
    if (!record) {
        return NULL;
    }

    memset(record, 0, sizeof(BorrowRecord));
    strncpy(record->isbn, isbn, MAX_ISBN_LEN - 1);
    strncpy(record->borrower, borrower, MAX_BORROWER_LEN - 1);
    record->borrow_time = borrow_time;
    record->return_time = 0;  // 0表示未归还
    record->next = NULL;

    return record;
}

/**
 * @brief 向借阅记录链表添加新节点（头部插入）
 */
void borrow_record_add(BorrowRecord **head, BorrowRecord *record) {
    if (!record || !head) {
        return;
    }
    
    record->next = *head;
    *head = record;
}

/**
 * @brief 归还图书（更新借阅记录的归还时间）
 */
bool borrow_record_return(BorrowRecord *head, const char *isbn, 
                          const char *borrower) {
    if (!head || !isbn || !borrower) {
        return false;
    }

    BorrowRecord *current = head;
    while (current) {
        // 找到匹配的未归还记录
        if (strcmp(current->isbn, isbn) == 0 &&
            strcmp(current->borrower, borrower) == 0 &&
            current->return_time == 0) {
            current->return_time = time(NULL);
            return true;
        }
        current = current->next;
    }

    return false;
}

/**
 * @brief 释放借阅记录链表所有内存
 */
void borrow_record_list_free(BorrowRecord **head) {
    if (!head) {
        return;
    }

    BorrowRecord *current = *head;
    while (current) {
        BorrowRecord *next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;
}

/**
 * @brief 获取借阅记录链表的节点数量
 */
int borrow_record_list_count(BorrowRecord *head) {
    int count = 0;
    BorrowRecord *current = head;
    while (current) {
        count++;
        current = current->next;
    }
    return count;
}

/* ========== 辅助函数实现 ========== */

/**
 * @brief 模糊匹配字符串（大小写不敏感，部分匹配）
 */
bool fuzzy_match(const char *text, const char *pattern) {
    if (!text || !pattern) {
        return false;
    }

    // 如果模式为空，匹配所有
    if (strlen(pattern) == 0) {
        return true;
    }

    // 转换为小写进行比较
    const char *t = text;
    const char *p = pattern;

    // 简单的子串匹配（大小写不敏感）
    while (*t) {
        const char *t_start = t;
        const char *p_start = p;
        
        // 尝试匹配
        while (*t && *p && (tolower((unsigned char)*t) == tolower((unsigned char)*p))) {
            t++;
            p++;
        }
        
        // 如果模式匹配完，说明找到了
        if (*p == '\0') {
            return true;
        }
        
        // 重置，继续搜索
        p = p_start;
        t = t_start + 1;
    }

    return false;
}

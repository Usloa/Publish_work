/**
 * @file logic.c
 * @brief 业务逻辑模块实现 - 图书管理的核心业务功能
 * @author Library Management System
 * @date 2024
 */

#include "logic.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ========== 图书管理业务函数实现 ========== */

/**
 * @brief 添加新图书（带ISBN冲突检测）
 */
bool logic_add_book(Book **head, const char *isbn, const char *title,
                    const char *author, const char *publisher, int total_count) {
    if (!head || !isbn || !title || !author || !publisher || total_count < 0) {
        return false;
    }

    // ISBN冲突检测
    if (book_find_by_isbn(*head, isbn) != NULL) {
        return false;  // ISBN已存在
    }

    // 创建新图书
    Book *book = book_create(isbn, title, author, publisher, total_count);
    if (!book) {
        return false;
    }

    // 添加到链表
    book_add(head, book);
    return true;
}

/**
 * @brief 根据ISBN精确查询图书
 */
Book* logic_search_by_isbn(Book *head, const char *isbn) {
    return book_find_by_isbn(head, isbn);
}

/**
 * @brief 根据书名模糊查询图书
 */
int logic_search_by_title(Book *head, const char *title, Book **results, 
                          int max_results) {
    if (!head || !title || !results || max_results <= 0) {
        return 0;
    }

    int count = 0;
    Book *current = head;

    while (current && count < max_results) {
        if (fuzzy_match(current->title, title)) {
            results[count++] = current;
        }
        current = current->next;
    }

    return count;
}

/**
 * @brief 根据作者模糊查询图书
 */
int logic_search_by_author(Book *head, const char *author, Book **results,
                           int max_results) {
    if (!head || !author || !results || max_results <= 0) {
        return 0;
    }

    int count = 0;
    Book *current = head;

    while (current && count < max_results) {
        if (fuzzy_match(current->author, author)) {
            results[count++] = current;
        }
        current = current->next;
    }

    return count;
}

/**
 * @brief 借阅图书
 */
bool logic_borrow_book(Book *books, BorrowRecord **records, 
                       const char *isbn, const char *borrower) {
    if (!books || !records || !isbn || !borrower) {
        return false;
    }

    // 查找图书
    Book *book = book_find_by_isbn(books, isbn);
    if (!book) {
        return false;  // 图书不存在
    }

    // 检查是否有可借数量
    if (book->available_count <= 0) {
        return false;  // 库存不足
    }

    // 减少可借数量
    book->available_count--;
    
    // 增加借阅次数
    book->borrow_count++;

    // 创建借阅记录
    BorrowRecord *record = borrow_record_create(isbn, borrower, time(NULL));
    if (!record) {
        // 恢复库存
        book->available_count++;
        book->borrow_count--;
        return false;
    }

    // 添加到借阅记录链表
    borrow_record_add(records, record);
    return true;
}

/**
 * @brief 归还图书
 */
bool logic_return_book(Book *books, BorrowRecord *records,
                       const char *isbn, const char *borrower) {
    if (!books || !records || !isbn || !borrower) {
        return false;
    }

    // 查找图书
    Book *book = book_find_by_isbn(books, isbn);
    if (!book) {
        return false;  // 图书不存在
    }

    // 更新借阅记录
    if (!borrow_record_return(records, isbn, borrower)) {
        return false;  // 未找到对应的借阅记录
    }

    // 增加可借数量
    book->available_count++;

    return true;
}

/* ========== 排序统计函数实现 ========== */

/**
 * @brief 快速排序的分区函数（按库存量）
 */
static Book* partition_by_stock(Book *low, Book *high) {
    int pivot = low->available_count;
    Book *i = low;
    Book *j = low->next;

    while (j != high) {
        if (j->available_count >= pivot) {  // 降序排列
            i = i->next;
            // 交换数据（简化实现，只交换数据不交换节点）
            int temp_count = i->available_count;
            i->available_count = j->available_count;
            j->available_count = temp_count;
            
            temp_count = i->total_count;
            i->total_count = j->total_count;
            j->total_count = temp_count;
            
            temp_count = i->borrow_count;
            i->borrow_count = j->borrow_count;
            j->borrow_count = temp_count;

            char temp_str[MAX_ISBN_LEN];
            strcpy(temp_str, i->isbn);
            strcpy(i->isbn, j->isbn);
            strcpy(j->isbn, temp_str);

            strcpy(temp_str, i->title);
            strcpy(i->title, j->title);
            strcpy(j->title, temp_str);

            strcpy(temp_str, i->author);
            strcpy(i->author, j->author);
            strcpy(j->author, temp_str);

            strcpy(temp_str, i->publisher);
            strcpy(i->publisher, j->publisher);
            strcpy(j->publisher, temp_str);
        }
        j = j->next;
    }

    return i;
}

/**
 * @brief 快速排序的递归函数（按库存量）
 */
static void quick_sort_by_stock_recursive(Book *low, Book *high) {
    if (low == NULL || low == high || low->next == high) {
        return;
    }

    Book *pivot = partition_by_stock(low, high);
    quick_sort_by_stock_recursive(low, pivot);
    quick_sort_by_stock_recursive(pivot->next, high);
}

/**
 * @brief 按库存量对图书链表进行快速排序（降序）
 */
void logic_sort_by_stock(Book **head) {
    if (!head || !*head) {
        return;
    }

    // 找到链表末尾
    Book *tail = *head;
    while (tail->next) {
        tail = tail->next;
    }

    // 执行快速排序
    quick_sort_by_stock_recursive(*head, NULL);
}

/**
 * @brief 快速排序的分区函数（按借阅量）
 */
static Book* partition_by_borrow_count(Book *low, Book *high) {
    int pivot = low->borrow_count;
    Book *i = low;
    Book *j = low->next;

    while (j != high) {
        if (j->borrow_count >= pivot) {  // 降序排列
            i = i->next;
            // 交换数据
            int temp_count = i->borrow_count;
            i->borrow_count = j->borrow_count;
            j->borrow_count = temp_count;
            
            temp_count = i->total_count;
            i->total_count = j->total_count;
            j->total_count = temp_count;
            
            temp_count = i->available_count;
            i->available_count = j->available_count;
            j->available_count = temp_count;

            char temp_str[MAX_ISBN_LEN];
            strcpy(temp_str, i->isbn);
            strcpy(i->isbn, j->isbn);
            strcpy(j->isbn, temp_str);

            strcpy(temp_str, i->title);
            strcpy(i->title, j->title);
            strcpy(j->title, temp_str);

            strcpy(temp_str, i->author);
            strcpy(i->author, j->author);
            strcpy(j->author, temp_str);

            strcpy(temp_str, i->publisher);
            strcpy(i->publisher, j->publisher);
            strcpy(j->publisher, temp_str);
        }
        j = j->next;
    }

    return i;
}

/**
 * @brief 快速排序的递归函数（按借阅量）
 */
static void quick_sort_by_borrow_count_recursive(Book *low, Book *high) {
    if (low == NULL || low == high || low->next == high) {
        return;
    }

    Book *pivot = partition_by_borrow_count(low, high);
    quick_sort_by_borrow_count_recursive(low, pivot);
    quick_sort_by_borrow_count_recursive(pivot->next, high);
}

/**
 * @brief 按借阅量对图书链表进行快速排序（降序）
 */
void logic_sort_by_borrow_count(Book **head) {
    if (!head || !*head) {
        return;
    }

    // 找到链表末尾
    Book *tail = *head;
    while (tail->next) {
        tail = tail->next;
    }

    // 执行快速排序
    quick_sort_by_borrow_count_recursive(*head, NULL);
}

/**
 * @brief 获取图书库存统计信息
 */
void logic_get_stock_statistics(Book *head, int *total_books, 
                                int *total_stock, int *total_available) {
    if (total_books) *total_books = 0;
    if (total_stock) *total_stock = 0;
    if (total_available) *total_available = 0;

    if (!head) {
        return;
    }

    Book *current = head;
    while (current) {
        if (total_books) (*total_books)++;
        if (total_stock) (*total_stock) += current->total_count;
        if (total_available) (*total_available) += current->available_count;
        current = current->next;
    }
}

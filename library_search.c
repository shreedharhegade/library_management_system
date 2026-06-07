#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "library.h"

/* ── Utility: Case-insensitive string compare ── */
static int str_icmp(const char *a, const char *b) {
    while (*a && *b) {
        int diff = tolower((unsigned char)*a) - tolower((unsigned char)*b);
        if (diff != 0) return diff;
        a++; b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

/* ── Comparators for qsort ── */
static int cmp_by_acc(const void *x, const void *y) {
    return strcmp(((const Book *)x)->accession_no, ((const Book *)y)->accession_no);
}
static int cmp_by_isbn(const void *x, const void *y) {
    return strcmp(((const Book *)x)->isbn, ((const Book *)y)->isbn);
}
static int cmp_by_title(const void *x, const void *y) {
    return str_icmp(((const Book *)x)->title, ((const Book *)y)->title);
}

void sort_by_accession(Book books[], int n) { qsort(books, n, sizeof(Book), cmp_by_acc); }
void sort_by_isbn(Book books[], int n) { qsort(books, n, sizeof(Book), cmp_by_isbn); }
void sort_by_title(Book books[], int n) { qsort(books, n, sizeof(Book), cmp_by_title); }


/* ── Core Searches ── */
SearchResult binary_search_accession(const Book books[], int n, const char *target) {
    SearchResult res = {0, NOT_FOUND, 0};
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        res.comparisons++;
        int cmp = strcmp(books[mid].accession_no, target);
        if (cmp == 0) { res.first_index = mid; res.match_count = 1; return res; }
        else if (cmp < 0) lo = mid + 1;
        else hi = mid - 1;
    }
    return res;
}

SearchResult binary_search_isbn(const Book books[], int n, const char *target) {
    SearchResult res = {0, NOT_FOUND, 0};
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        res.comparisons++;
        int cmp = strcmp(books[mid].isbn, target);
        if (cmp == 0) {
            int left = mid, right = mid;
            while (left > 0 && strcmp(books[left-1].isbn, target) == 0) left--;
            while (right < n - 1 && strcmp(books[right+1].isbn, target) == 0) right++;
            res.first_index = left;
            res.match_count = (right - left) + 1;
            return res;
        }
        else if (cmp < 0) lo = mid + 1;
        else hi = mid - 1;
    }
    return res;
}

SearchResult binary_search_title(const Book books[], int n, const char *target) {
    SearchResult res = {0, NOT_FOUND, 0};
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        res.comparisons++;
        int cmp = str_icmp(books[mid].title, target);
        if (cmp == 0) {
            int left = mid, right = mid;
            while (left > 0 && str_icmp(books[left-1].title, target) == 0) left--;
            while (right < n - 1 && str_icmp(books[right+1].title, target) == 0) right++;
            res.first_index = left;
            res.match_count = (right - left) + 1;
            return res;
        }
        else if (cmp < 0) lo = mid + 1;
        else hi = mid - 1;
    }
    return res;
}

/* ── Database I/O ── */
int load_books_from_file(const char *filepath, Book books[], int max_books) {
    FILE *fp = fopen(filepath, "r");
    if (!fp) return -1;

    char line[1024];
    int count = 0;
    int is_first = 1;

    while (fgets(line, sizeof(line), fp) && count < max_books) {
        line[strcspn(line, "\r\n")] = '\0';
        if (is_first) { is_first = 0; continue; } 
        if (strlen(line) == 0) continue;

        Book b;
        memset(&b, 0, sizeof(b));
        
        char *token = strtok(line, ",");
        if (token) strncpy(b.accession_no, token, MAX_ACCESSION-1);
        token = strtok(NULL, ",");
        if (token) strncpy(b.isbn, token, MAX_ISBN-1);
        token = strtok(NULL, ",");
        if (token) strncpy(b.title, token, MAX_TITLE-1);
        token = strtok(NULL, ",");
        if (token) strncpy(b.author, token, MAX_AUTHOR-1);
        token = strtok(NULL, ",");
        if (token) strncpy(b.category, token, MAX_CATEGORY-1);
        token = strtok(NULL, ",");
        if (token) b.year = atoi(token);
        token = strtok(NULL, ",");
        if (token) b.is_borrowed = atoi(token);
        token = strtok(NULL, ",");
        if (token) strncpy(b.borrower_usn, token, MAX_USN-1);
        token = strtok(NULL, ",");
        if (token) b.rack = atoi(token);
        token = strtok(NULL, ",");
        if (token) b.row = atoi(token);

        books[count++] = b;
    }
    fclose(fp);
    return count;
}

int save_books_to_file(const char *filepath, Book books[], int n) {
    FILE *fp = fopen(filepath, "w");
    if (!fp) return -1;

    fprintf(fp, "Accession,ISBN,Title,Author,Category,Year,IsBorrowed,BorrowerUSN,Rack,Row\n");
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%s,%s,%s,%s,%s,%d,%d,%s,%d,%d\n",
                books[i].accession_no, books[i].isbn, books[i].title,
                books[i].author, books[i].category, books[i].year,
                books[i].is_borrowed, books[i].borrower_usn,
                books[i].rack, books[i].row);
    }
    fclose(fp);
    return 0;
}

#ifndef LIBRARY_H
#define LIBRARY_H

#define MAX_BOOKS      1024
#define MAX_TITLE      128
#define MAX_AUTHOR     64
#define MAX_ISBN       16
#define MAX_CATEGORY   32
#define MAX_ACCESSION  16
#define MAX_USN        16
#define NOT_FOUND      -1

/* The Upgraded Book Struct */
typedef struct {
    char accession_no[MAX_ACCESSION];
    char isbn[MAX_ISBN];
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    char category[MAX_CATEGORY];
    int  year;
    int  is_borrowed; 
    char borrower_usn[MAX_USN]; /* NEW: Tracks the student who holds the book */
    int  rack;
    int  row;
} Book;

/* Tracks search results, including multiple copies */
typedef struct {
    int  comparisons;
    int  first_index; 
    int  match_count; 
} SearchResult;

/* Core Function Prototypes */
int load_books_from_file(const char *filepath, Book books[], int max_books);
int save_books_to_file(const char *filepath, Book books[], int n);

void sort_by_accession(Book books[], int n);
void sort_by_isbn(Book books[], int n);
void sort_by_title(Book books[], int n);

SearchResult binary_search_accession(const Book books[], int n, const char *target);
SearchResult binary_search_isbn(const Book books[], int n, const char *target);
SearchResult binary_search_title(const Book books[], int n, const char *target);

#endif

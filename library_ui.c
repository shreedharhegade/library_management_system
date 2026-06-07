#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "library.h"

#define DB_FILE "books.csv"

#define COLOR_RESET   "\x1b[0m"
#define COLOR_GREEN   "\x1b[92m"
#define COLOR_RED     "\x1b[91m"
#define COLOR_CYAN    "\x1b[96m"
#define COLOR_YELLOW  "\x1b[93m"
#define COLOR_MAGENTA "\x1b[95m"
#define COLOR_BOLD    "\x1b[1m"

void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void wait_for_enter() {
    printf("\n" COLOR_YELLOW "Press Enter to continue..." COLOR_RESET);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void clear_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void print_header() {
    printf(COLOR_BOLD COLOR_CYAN);
    printf("\n");
    printf("     _       _ _                             \n");
    printf("    | |     (_) |                            \n");
    printf("    | |      _| |__  _ __ __ _ _ __ _   _    \n");
    printf("    | |     | | '_ \\| '__/ _` | '__| | | |   \n");
    printf("    | |____ | | |_) | | | (_| | |  | |_| |   \n");
    printf("    |______||_|_.__/|_|  \\__,_|_|   \\__, |   \n");
    printf("                                     __/ |   \n");
    printf("                                    |___/    \n");
    printf(COLOR_MAGENTA "  +=========================================+\n");
    printf("  |   " COLOR_YELLOW "[       MANAGEMENT  SYSTEM       ]" COLOR_MAGENTA "    |\n");
    printf("  +=========================================+\n" COLOR_RESET);
}

void print_student_results(Book books[], SearchResult res) {
    if (res.first_index == NOT_FOUND) {
        printf(COLOR_RED "\n[-] ERROR: Book not found in the catalog.\n" COLOR_RESET);
        return;
    }

    int available = 0;
    for (int i = 0; i < res.match_count; i++) {
        if (books[res.first_index + i].is_borrowed == 0) available++;
    }

    Book *b = &books[res.first_index]; 
    printf(COLOR_MAGENTA "\n  +----------------------------------------------------+\n");
    printf("  | " COLOR_GREEN "SEARCH RESULTS MATCH" COLOR_MAGENTA "                               |\n");
    printf("  +----------------------------------------------------+\n" COLOR_RESET);
    printf(COLOR_CYAN "  | Title    :" COLOR_RESET " %s\n", b->title);
    printf(COLOR_CYAN "  | Author   :" COLOR_RESET " %s\n", b->author);
    printf(COLOR_CYAN "  | ISBN     :" COLOR_RESET " %s\n", b->isbn);
    printf(COLOR_CYAN "  | Category :" COLOR_RESET " %s\n", b->category);
    printf(COLOR_CYAN "  | Location :" COLOR_YELLOW " Rack %d, Row %d\n", b->rack, b->row);
    printf(COLOR_MAGENTA "  +----------------------------------------------------+\n");
    printf("  |" COLOR_CYAN " >> Copies Owned     :" COLOR_RESET " %d\n", res.match_count);
    printf("  |" COLOR_CYAN " >> Copies Available :" COLOR_GREEN " %d\n", available);
    printf(COLOR_MAGENTA "  +----------------------------------------------------+\n" COLOR_RESET);
}

void list_all_books(Book books[], int n) {
    printf(COLOR_CYAN "\n======================================================================================================================\n");
    printf("%-10s | %-15s | %-32s | %-12s | %-14s | %-15s\n", "Accession", "ISBN", "Title", "Status", "Location", "Checked Out To");
    printf("======================================================================================================================\n" COLOR_RESET);
    
    for (int i = 0; i < n; i++) {
        char status_str[15];
        if (books[i].is_borrowed) {
            strcpy(status_str, "CHECKED OUT");
        } else {
            strcpy(status_str, "AVAILABLE");
        }

        char loc_str[16];
        sprintf(loc_str, "R%d Row%d", books[i].rack, books[i].row);

        printf(COLOR_CYAN "%-10s " COLOR_MAGENTA "|" COLOR_RESET " %-15s " COLOR_MAGENTA "|" COLOR_RESET " %-32.32s " COLOR_MAGENTA "|" COLOR_YELLOW " %-12s " COLOR_MAGENTA "|" COLOR_GREEN " %-14s " COLOR_MAGENTA "|" COLOR_RESET " %-15s\n",
               books[i].accession_no,
               books[i].isbn,
               books[i].title,
               status_str,
               loc_str,
               books[i].is_borrowed ? books[i].borrower_usn : "---");
    }
    printf(COLOR_CYAN "======================================================================================================================\n");
    printf(COLOR_GREEN "TOTAL PHYSICAL ASSETS IN INVENTORY: %d\n" COLOR_RESET, n);
}

void student_menu(Book books[], int n) {
    int choice;
    char query[128];
    while (1) {
        clear_screen();
        printf(COLOR_MAGENTA "\n  +-----------------------------------------+\n");
        printf("  | " COLOR_GREEN "STUDENT CATALOG" COLOR_MAGENTA "                         |\n");
        printf("  +-----------------------------------------+\n");
        printf("  |  " COLOR_YELLOW "[1]" COLOR_CYAN " Search by Title                    " COLOR_MAGENTA "|\n");
        printf("  |  " COLOR_YELLOW "[2]" COLOR_CYAN " Search by ISBN                     " COLOR_MAGENTA "|\n");
        printf("  |  " COLOR_YELLOW "[3]" COLOR_CYAN " Return to Main Menu                " COLOR_MAGENTA "|\n");
        printf("  +-----------------------------------------+\n" COLOR_RESET);
        printf(COLOR_GREEN "\n  SYS_PROMPT> " COLOR_RESET);
        scanf("%d", &choice);
        clear_buffer();

        if (choice == 3) break;

        printf(COLOR_YELLOW "  [INPUT] Enter search query: " COLOR_RESET);
        fgets(query, sizeof(query), stdin);
        query[strcspn(query, "\n")] = '\0';

        if (choice == 1) {
            sort_by_title(books, n);
            SearchResult res = binary_search_title(books, n, query);
            print_student_results(books, res);
            wait_for_enter();
        } else if (choice == 2) {
            sort_by_isbn(books, n);
            SearchResult res = binary_search_isbn(books, n, query);
            print_student_results(books, res);
            wait_for_enter();
        }
    }
}

void librarian_menu(Book books[], int n) {
    int choice;
    char acc_query[16];
    while (1) {
        clear_screen();
        printf(COLOR_MAGENTA "\n  +-----------------------------------------+\n");
        printf("  | " COLOR_RED "LIBRARIAN ADMIN PORTAL" COLOR_MAGENTA "                  |\n");
        printf("  +-----------------------------------------+\n");
        printf("  |  " COLOR_YELLOW "[1]" COLOR_CYAN " Check Out Book                     " COLOR_MAGENTA "|\n");
        printf("  |  " COLOR_YELLOW "[2]" COLOR_CYAN " Return Book                        " COLOR_MAGENTA "|\n");
        printf("  |  " COLOR_YELLOW "[3]" COLOR_CYAN " List Entire Inventory              " COLOR_MAGENTA "|\n");
        printf("  |  " COLOR_YELLOW "[4]" COLOR_CYAN " Return to Main Menu                " COLOR_MAGENTA "|\n");
        printf("  +-----------------------------------------+\n" COLOR_RESET);
        printf(COLOR_GREEN "\n  SYS_PROMPT> " COLOR_RESET);
        scanf("%d", &choice);
        clear_buffer();

        if (choice == 4) break;
        if (choice == 3) {
            list_all_books(books, n);
            wait_for_enter();
            continue; 
        }

        printf(COLOR_YELLOW "  [INPUT] Scan/Enter Accession Number: " COLOR_RESET);
        scanf("%15s", acc_query);
        clear_buffer();

        sort_by_accession(books, n);
        SearchResult res = binary_search_accession(books, n, acc_query);

        if (res.first_index == NOT_FOUND) {
            printf(COLOR_RED "\n[-] ERROR: Accession Number '%s' not found in system.\n" COLOR_RESET, acc_query);
            wait_for_enter();
            continue;
        }

        Book *b = &books[res.first_index];

        if (choice == 1) { 
            if (b->is_borrowed == 1) {
                printf(COLOR_YELLOW "\n[!] WARNING: Book is already checked out to USN: %s\n" COLOR_RESET, b->borrower_usn);
                wait_for_enter();
            } else {
                printf(COLOR_YELLOW "  [INPUT] Enter Student USN: " COLOR_RESET);
                scanf("%15s", b->borrower_usn);
                clear_buffer();
                
                b->is_borrowed = 1;
                save_books_to_file(DB_FILE, books, n);
                printf(COLOR_GREEN "\n[+] SUCCESS: '%s' has been checked out to %s.\n" COLOR_RESET, b->title, b->borrower_usn);
                wait_for_enter();
            }
        } else if (choice == 2) { 
            if (b->is_borrowed == 0) {
                printf(COLOR_RED "\n[!] ERROR: Book is already marked as available in the library.\n" COLOR_RESET);
                wait_for_enter();
            } else {
                b->is_borrowed = 0;
                strcpy(b->borrower_usn, "NONE"); 
                save_books_to_file(DB_FILE, books, n);
                printf(COLOR_GREEN "\n[+] SUCCESS: '%s' has been returned and logged.\n" COLOR_RESET, b->title);
                wait_for_enter();
            }
        }
    }
}

int main() {
    Book books[MAX_BOOKS];
    int n = load_books_from_file(DB_FILE, books, MAX_BOOKS);

    if (n < 0) {
        printf(COLOR_RED "CRITICAL ERROR: Failed to load database file.\n" COLOR_RESET);
        return 1;
    }

    int role;
    while (1) {
        clear_screen();
        print_header();
        printf(COLOR_MAGENTA "  +-----------------------------------------+\n");
        printf("  |  " COLOR_YELLOW "[1]" COLOR_CYAN " Student Portal                     " COLOR_MAGENTA "|\n");
        printf("  |  " COLOR_YELLOW "[2]" COLOR_CYAN " Librarian Portal                   " COLOR_MAGENTA "|\n");
        printf("  |  " COLOR_YELLOW "[3]" COLOR_CYAN " Exit Terminal                      " COLOR_MAGENTA "|\n");
        printf("  +-----------------------------------------+\n" COLOR_RESET);
        
        printf(COLOR_GREEN "\n  SYS_PROMPT> " COLOR_RESET);
        if (scanf("%d", &role) != 1) break;
        clear_buffer();

        if (role == 1) student_menu(books, n);
        else if (role == 2) librarian_menu(books, n);
        else if (role == 3) break;
        else {
            printf(COLOR_RED "\n[-] Invalid access level selected.\n" COLOR_RESET);
            wait_for_enter();
        }
    }

    printf(COLOR_GREEN "\nSystem shutting down safely. Goodbye.\n" COLOR_RESET);
    return 0;
}

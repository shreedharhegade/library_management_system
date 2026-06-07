# Library Management System

A console-based Library Management System written in C. This system provides distinct portals for students (to search the catalog) and librarians (to manage checkouts, returns, and inventory). Data is persistently stored in a CSV file (`books.csv`).

## Core Algorithms

The core of this application's performance relies on sorting and searching algorithms to handle the library database efficiently:

### 1. Sorting (`qsort`)
Before any search operation, the program dynamically sorts the array of books using the standard library's Quick Sort (`qsort`) algorithm. Depending on the user's query, the data is sorted by:
- **Title** (Case-insensitive comparison)
- **ISBN**
- **Accession Number**

*Time Complexity*: $O(N \log N)$ average case for sorting the catalog.

### 2. Binary Search
To ensure rapid retrieval of book records, the system implements custom **Binary Search** functions (`binary_search_title`, `binary_search_isbn`, `binary_search_accession`). 
Instead of a slow linear scan, the search space is repeatedly halved, resulting in lightning-fast queries even for large databases.
- **Multi-copy Handling**: When searching by Title or ISBN, the binary search algorithm finds an initial match and then intelligently expands left and right to identify all identical copies of a book, displaying the total copies owned versus available copies.

*Time Complexity*: $O(\log N)$ for searching the sorted catalog.

## Getting Started

Follow the instructions below to compile and run the project.

### Prerequisites

You need a C compiler installed on your system (e.g., `gcc`, `clang`, or MSVC).

### Compilation

Compile the project source files together:

```bash
gcc library_ui.c library_search.c -o library_app
```

### Running the Application

Once compiled, run the executable:

- **Windows**:
  ```cmd
  library_app.exe
  ```
- **macOS / Linux**:
  ```bash
  ./library_app
  ```

Ensure that the `books.csv` file is in the same directory where you run the executable, as it serves as the database for the Library Management System.

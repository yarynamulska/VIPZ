#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Book {
    char title[100];
    char author[100];
    int year;
    int pages;
    float price;
    struct Book* next;
} Book;

static void TrimSpaces(char* s) {
    if (!s) return;
    int len = (int)strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\n' ||
        s[len - 1] == '\r' || s[len - 1] == '\t'))
        s[--len] = '\0';
    int start = 0;
    while (s[start] == ' ' || s[start] == '\t') start++;
    if (start > 0) memmove(s, s + start, len - start + 1);
}

static Book* CreateBook(char* author, char* title, int year, int pages, float price) {
    Book* b = (Book*)malloc(sizeof(Book));
    if (!b) return NULL;
    strcpy(b->author, author);
    strcpy(b->title, title);
    b->year = year;
    b->pages = pages;
    b->price = price;
    b->next = NULL;
    return b;
}

static void InsertSorted(Book** pHead, Book* pNew) {
    if (*pHead == NULL || strcmp(pNew->title, (*pHead)->title) < 0) {
        pNew->next = *pHead;
        *pHead = pNew;
        return;
    }
    Book* cur = *pHead;
    while (cur->next && strcmp(cur->next->title, pNew->title) < 0)
        cur = cur->next;
    pNew->next = cur->next;
    cur->next = pNew;
}

static int ReadFromFile(const char* filename, Book** pHead) {
    FILE* f = fopen(filename, "r");
    if (!f) return 0;

    char line[256];
    int bookCount = 0;

    while (fgets(line, sizeof(line), f)) {
        char* a = strtok(line, ",");
        char* t = strtok(NULL, ",");
        char* y = strtok(NULL, ",");
        char* pg = strtok(NULL, ",");
        char* pr = strtok(NULL, ",");

        if (!a || !t || !y || !pg || !pr) continue;

        TrimSpaces(a);
        TrimSpaces(t);
        TrimSpaces(y);
        TrimSpaces(pg);
        TrimSpaces(pr);

        Book* b = CreateBook(a, t, atoi(y), atoi(pg), (float)atof(pr));
        if (b) {
            InsertSorted(pHead, b);
            bookCount++;
        }
    }

    fclose(f);
    return bookCount;
}

static void PrintTable(Book* head) {
    printf("------------------------------------------------------------------------------------------------------\n");
    printf("| %-25s | %-25s | %-6s | %-7s | %-8s |\n",
        "Author", "Title", "Year", "Pages", "Price");
    printf("------------------------------------------------------------------------------------------------------\n");
    while (head) {
        printf("| %-25.25s | %-25.25s | %6d | %7d | %8.2f |\n",
            head->author, head->title, head->year, head->pages, head->price);
        head = head->next;
    }
    printf("------------------------------------------------------------------------------------------------------\n");
}

static float AvgPrice(Book* pList) {
    int   n = 0;
    float sum = 0.0f;
    while (pList) { sum += pList->price; n++; pList = pList->next; }
    return (n == 0) ? 0.0f : sum / n;
}

static Book* FilterAboveAvg(Book* src, float avg) {
    Book* filteredList = NULL;
    while (src) {
        if (src->price > avg) {
            Book* copy = CreateBook(src->author, src->title,
                src->year, src->pages, src->price);
            if (copy) InsertSorted(&filteredList, copy);
        }
        src = src->next;
    }
    return filteredList;
}

static int StartsWithPKL(const char* title) {
    char c = title[0];
    return (c == 'Ï' || c == 'ï' || c == 'Ê' || c == 'ê' || c == 'Ë' || c == 'ë' ||
        c == 'P' || c == 'p' || c == 'K' || c == 'k' || c == 'L' || c == 'l');
}

static void DeletePKL(Book** pHead) {
    while (*pHead && StartsWithPKL((*pHead)->title)) {
        Book* tmp = *pHead;
        *pHead = (*pHead)->next;
        free(tmp);
    }
    if (!*pHead) return;
    Book* p = *pHead;
    while (p->next) {
        if (StartsWithPKL(p->next->title)) {
            Book* tmp = p->next;
            p->next = tmp->next;
            free(tmp);
        }
        else {
            p = p->next;
        }
    }
}

static void FreeList(Book** ppHead) {
    while (*ppHead) {
        Book* tmp = *ppHead;
        *ppHead = (*ppHead)->next;
        free(tmp);
    }
}

int main(void) {
    Book* listBooks = NULL;
    Book* filteredList = NULL;

    int N = ReadFromFile("books.txt", &listBooks);
    if (N == 0) {
        printf("Error reading file.\n");
        return 1;
    }

    printf("================================= Books from file =================================\n");
    PrintTable(listBooks);

    float avgPriceVal = AvgPrice(listBooks);
    printf("Average price = %.2f\n", avgPriceVal);

    filteredList = FilterAboveAvg(listBooks, avgPriceVal);
    printf("================================== Sorted list ====================================\n");
    PrintTable(filteredList);

    printf("================================ Inserting new book ===============================\n");
    Book* pNewBook = CreateBook("Victor Hugo", "Les Miserables", 1862, 1488, 420.0f);
    InsertSorted(&filteredList, pNewBook);
    PrintTable(filteredList);

    printf("==================== Deleting books starting with Ï, Ê, Ë ========================\n");
    DeletePKL(&filteredList);
    PrintTable(filteredList);

    FreeList(&filteredList);
    FreeList(&listBooks);

    return 0;
}
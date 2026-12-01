/*
 * Library Book Management System
 * C Programming Mini Hackathon
 *
 * Features: display all books, search by ID, issue, return,
 *           library statistics (optional), input validation.
 * Data is kept in memory only (lost when the program exits).
 */

#include <stdio.h>

#define MAX_BOOKS 10

struct Book
{
    int id;
    char title[50];
    char author[50];
    int available;   
};


void initBooks(struct Book books[]);
void showMenu(void);
int  readInt(void);
int  findBook(struct Book books[], int id);
void displayBooks(struct Book books[]);
void searchBook(struct Book books[]);
void issueBook(struct Book books[]);
void returnBook(struct Book books[]);
void showStatistics(struct Book books[]);


int main(void)
{
    struct Book books[MAX_BOOKS];
    int choice;

    initBooks(books);

    do
    {
        showMenu();
        choice = readInt();

        switch (choice)
        {
            case 1: displayBooks(books);   break;
            case 2: searchBook(books);     break;
            case 3: issueBook(books);      break;
            case 4: returnBook(books);     break;
            case 5: showStatistics(books); break;
            case 6: printf("\nThank you for using the Library System!\n"); break;
            default: printf("\nInvalid choice. Please enter 1-6.\n");
        }
    } while (choice != 6);

    return 0;
}


void initBooks(struct Book books[])
{
    struct Book initial[MAX_BOOKS] =
    {
        {101, "C Programming",          "Dennis Ritchie",   1},
        {102, "Let Us C",               "Yashavant Kanetkar", 1},
        {103, "Data Structures",        "Seymour Lipschutz", 0},
        {104, "Programming in ANSI C",  "E. Balagurusamy",  1},
        {105, "The C Answer Book",      "Clovis Tondo",     1},
        {106, "Algorithms",             "Robert Sedgewick", 1},
        {107, "Digital Logic Design",   "M. Morris Mano",   1},
        {108, "Discrete Mathematics",   "Kenneth Rosen",    0},
        {109, "Operating Systems",      "Abraham Silberschatz", 1},
        {110, "Computer Networks",      "Andrew Tanenbaum", 1}
    };
    int i;

    for (i = 0; i < MAX_BOOKS; i++)
        books[i] = initial[i];
}


void showMenu(void)
{
    printf("\n==============================\n");
    printf(" LIBRARY MANAGEMENT SYSTEM\n");
    printf("==============================\n");
    printf("1. Display All Books\n");
    printf("2. Search Book\n");
    printf("3. Issue Book\n");
    printf("4. Return Book\n");
    printf("5. Library Statistics\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
}


int readInt(void)
{
    int value;

    if (scanf("%d", &value) != 1)
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;                       
        return -1;
    }
    return value;
}


int findBook(struct Book books[], int id)
{
    int i;

    for (i = 0; i < MAX_BOOKS; i++)
    {
        if (books[i].id == id)
            return i;
    }
    return -1;
}


void displayBooks(struct Book books[])
{
    int i;

    printf("\n%-6s %-25s %-22s %s\n", "ID", "TITLE", "AUTHOR", "STATUS");
    printf("----------------------------------------------------------------\n");

    for (i = 0; i < MAX_BOOKS; i++)
    {
        printf("%-6d %-25s %-22s %s\n",
               books[i].id,
               books[i].title,
               books[i].author,
               books[i].available == 1 ? "Available" : "Issued");
    }
}


void searchBook(struct Book books[])
{
    int id, index;

    printf("Enter Book ID to search: ");
    id = readInt();

    index = findBook(books, id);
    if (index == -1)
    {
        printf("\nBook not found.\n");
        return;
    }

    printf("\nBook found:\n");
    printf("ID     : %d\n", books[index].id);
    printf("Title  : %s\n", books[index].title);
    printf("Author : %s\n", books[index].author);
    printf("Status : %s\n", books[index].available == 1 ? "Available" : "Issued");
}


void issueBook(struct Book books[])
{
    int id, index;

    printf("Enter Book ID to issue: ");
    id = readInt();

    index = findBook(books, id);
    if (index == -1)
        printf("\nBook not found.\n");
    else if (books[index].available == 0)
        printf("\nBook is already issued.\n");
    else
    {
        books[index].available = 0;
        printf("\nBook \"%s\" issued successfully.\n", books[index].title);
    }
}


void returnBook(struct Book books[])
{
    int id, index;

    printf("Enter Book ID to return: ");
    id = readInt();

    index = findBook(books, id);
    if (index == -1)
        printf("\nBook not found.\n");
    else if (books[index].available == 1)
        printf("\nThis book was not issued.\n");
    else
    {
        books[index].available = 1;
        printf("\nBook \"%s\" returned successfully.\n", books[index].title);
    }
}


void showStatistics(struct Book books[])
{
    int i, availableCount = 0;

    for (i = 0; i < MAX_BOOKS; i++)
    {
        if (books[i].available == 1)
            availableCount++;
    }

    printf("\n--- Library Statistics ---\n");
    printf("Total books     : %d\n", MAX_BOOKS);
    printf("Available books : %d\n", availableCount);
    printf("Issued books    : %d\n", MAX_BOOKS - availableCount);
}
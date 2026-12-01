
#include <stdio.h>

struct Book {
    int id;
    char title[50];
    int available;
};

int main() {
    struct Book b[10] = {
        {101, "C Programming", 1},
        {102, "Python Basics", 1},
        {103, "Data Structures", 0},
        {104, "Mathematics", 1},
        {105, "Physics", 1},
        {106, "Chemistry", 1},
        {107, "Algorithms", 1},
        {108, "Computer Networks", 1},
        {109, "Operating Systems", 1},
        {110, "Database Systems", 1}
    };

    int choice, id, i, found;

    do {
        printf("\n===== LIBRARY MENU =====\n");
        printf("1. Display Books\n");
        printf("2. Search Book\n");
        printf("3. Issue Book\n");
        printf("4. Return Book\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            for (i = 0; i < 10; i++) {
                printf("%d  %s  %s\n",
                    b[i].id,
                    b[i].title,
                    b[i].available ? "Available" : "Issued");
            }
        }

        else if (choice >= 2 && choice <= 4) {
            printf("Enter Book ID: ");
            scanf("%d", &id);

            found = -1;

            for (i = 0; i < 10; i++) {
                if (b[i].id == id) {
                    found = i;
                    break;
                }
            }

            if (found == -1) {
                printf("Book not found!\n");
            }

            else if (choice == 2) {
                printf("Book: %s\n", b[found].title);
                printf("Status: %s\n",
                    b[found].available ? "Available" : "Issued");
            }

            else if (choice == 3) {
                if (b[found].available == 1) {
                    b[found].available = 0;
                    printf("Book issued successfully!\n");
                } else {
                    printf("Book already issued!\n");
                }
            }

            else if (choice == 4) {
                if (b[found].available == 0) {
                    b[found].available = 1;
                    printf("Book returned successfully!\n");
                } else {
                    printf("Book is already available!\n");
                }
            }
        }

        else if (choice != 5) {
            printf("Invalid choice!\n");
        }

    } while (choice != 5);

    printf("Thank you!\n");
    return 0;
}
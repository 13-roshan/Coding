#include <stdio.h>
int main() {
    int choice;
    int steps = 0;
    int num;
    while (1) {
        printf("Enter a 4-digit number: ");
        if (scanf("%d", &num) != 1) {
            return 0;
        }
        if (num < 1000 || num > 9999) {
            printf("Error: Number must be a 4-digit integer (1000-9999) \n");
            continue;
        }
        if (num % 1111 == 0) {
            printf("Error: All digits cannot be the same (repdigit) \n");
            continue;
        }
        steps = 0;
        while (num != 6174) {
            steps++;
            int d1 = num / 1000;
            int d2 = (num / 100) % 10;
            int d3 = (num / 10) % 10;
            int d4 = num % 10;
            int temp;
            if (d1 > d2) { temp = d1; d1 = d2; d2 = temp; }
            if (d3 > d4) { temp = d3; d3 = d4; d4 = temp; }
            if (d1 > d3) { temp = d1; d1 = d3; d3 = temp; }
            if (d2 > d4) { temp = d2; d2 = d4; d4 = temp; }
            if (d2 > d3) { temp = d2; d2 = d3; d3 = temp; }
            int asc = d1 * 1000 + d2 * 100 + d3 * 10 + d4;
            int desc = d4 * 1000 + d3 * 100 + d2 * 10 + d1;
            num = desc - asc;
            printf("Step %d: %04d - %04d = %04d\n", steps, desc, asc, num);
        }
        printf("Reached Kaprekar's constant in %d steps!\n", steps);
        int exit_program = 0;
        while (!exit_program) {
            printf("\n1. Try another number\n");
            printf("2. Show total steps taken\n");
            printf("3. Exit\n");
            printf("Enter choice: ");
            scanf("%d", &choice);
            switch (choice) {
                case 1:
                    printf("\n");
                    exit_program = 1; 
                    break;
                case 2:
                    printf("Total steps taken: %d\n", steps);
                    break;
                case 3:
                    return 0;
                default:
                    printf("Invalid choice! Please select 1, 2, or 3.\n");
            }
        }
    }

    return 0;
}
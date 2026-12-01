#include <stdio.h>
int main() {
    char num ;
    printf("Input a grade: ");
    scanf(" %c", &num);
    switch(num)
     {
        case 'A':
        case 'A+':
            printf("excellent\n");
            break;
        case 'B':
        case 'B+':
            printf("good\n");
            break;
        case 'C':
        case 'D':
            printf("needs improvement\n");
            break;
        default:
            printf("Invalid");
    }
    return 0;
}
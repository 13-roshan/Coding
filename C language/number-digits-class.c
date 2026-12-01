#include <stdio.h>
int main() {
    int num;
    printf("Enter a number: ");
    scanf("%d", &num);
    if (num / 10 == 0) {
        printf("Odd number of digits \n");
    }
    else if (num / 100 == 0) {
        printf("Even number of digits \n");
    }
    else if (num / 1000 == 0) {
        printf("Odd number of digits \n");
    }
    return 0;
}
#include <stdio.h>
int main() {
    int n, a[20], count = 0, sum = 0, pos = 1;

    printf("Enter number: ");
    scanf("%d", &n);
    while (n > 0) {
        a[count++] = n % 10;
        n /= 10;
    }

    for (int i = count - 1; i >= 0; i--) {
        if (a[i] % 2 == 0) {
            printf("Digit: %d at Position: %d\n", a[i], pos);
            sum += a[i];
        }
        pos++;
    }

    printf("Sum: %d\n", sum);

    return 0;
}
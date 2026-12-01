#include <stdio.h>

int main() {
    long long num, temp;
    int pos = 1;
    int sum_even = 0;
    int count_even = 0;

    printf("Enter a positive integer: ");
    scanf("%lld", &num);

    if (num <= 0) {
        printf("Please enter a valid positive integer.\n");
        return 0;
    }

    // Step 1: Find the highest place value divisor (e.g., 1000 for 4526)
    temp = num;
    long long divisor = 1;
    while (temp >= 10) {
        divisor *= 10;
        temp /= 10;
    }

    printf("\nEven digits and their positions (left to right):\n");

    // Step 2: Extract digits from left to right
    temp = num;
    while (divisor > 0) {
        int digit = temp / divisor; // Extract leftmost digit

        // Check if the digit is even (0 is explicitly considered even)
        if (digit % 2 == 0) {
            printf("Digit: %d at Position: %d\n", digit, pos);
            sum_even += digit;
            count_even++;
        }

        temp %= divisor; // Remove the leftmost digit
        divisor /= 10;   // Shift divisor to the next place value
        pos++;           // Move to the next position
    }

    // Step 3: Display total results
    printf("\n-------------------------\n");
    printf("Total count of even digits: %d\n", count_even);
    printf("Sum of even digits: %d\n", sum_even);

    return 0;
}
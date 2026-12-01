#include <stdio.h>
#include <stdlib.h>

int main() {
    char piece, color;
    int x1, y1, x2, y2, isCapture;
    printf("Enter piece (K, Q, R, B, N, P): ");
    scanf(" %c", &piece);
    printf("Enter color (W for White, B for Black): ");
    scanf(" %c", &color);
    printf("Enter starting column x1 (1-8): ");
    scanf("%d", &x1);
    printf("Enter starting row y1 (1-8): ");
    scanf("%d", &y1);
    printf("Enter destination column x2 (1-8): ");
    scanf("%d", &x2);
    printf("Enter destination row y2 (1-8): ");
    scanf("%d", &y2);
    printf("Is it a capture move? (1 for Yes, 0 for No): ");
    scanf("%d", &isCapture);
    printf("\n--- Result ---\n");
    if (x1 < 1 || x1 > 8 || y1 < 1 || y1 > 8 || x2 < 1 || x2 > 8 || y2 < 1 || y2 > 8) {
        printf("Invalid coordinates\n");
        return 0;
    }
    if (x1 == x2 && y1 == y2) {
        printf("Invalid move\n");
        return 0;
    }
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int isValid = 0;
    switch (piece) {
        case 'K': 
            if (dx <= 1 && dy <= 1) isValid = 1;
            break;

        case 'R': 
            if (dx == 0 || dy == 0) isValid = 1;
            break;

        case 'B': 
            if (dx == dy) isValid = 1;
            break;

        case 'Q': 
            if ((dx == 0 || dy == 0) || (dx == dy)) isValid = 1;
            break;

        case 'N': 
            if ((dx == 1 && dy == 2) || (dx == 2 && dy == 1)) isValid = 1;
            break;

        case 'P': { 
            int direction = (color == 'W') ? 1 : -1;
            int homeRow   = (color == 'W') ? 2 : 7;
            int stepY     = y2 - y1; 

            if (!isCapture) {
                
                if (dx == 0 && stepY == direction) {
                    isValid = 1;
                }
                
                else if (dx == 0 && stepY == 2 * direction && y1 == homeRow) {
                    isValid = 1;
                }
            } else {
               
                if (dx == 1 && stepY == direction) {
                    isValid = 1;
                }
            }
            break;
        }
    }
    if (isValid) {
        printf("Valid move\n");
    } else {
        printf("Invalid move\n");
    }

    return 0;
}
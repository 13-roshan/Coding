#include <stdio.h>
#include <stdlib.h>

int main() {
    char piece, color;
    int x1, y1, x2, y2, isCapture;

    // Read input: Piece Color x1 y1 x2 y2 isCapture
    if (scanf(" %c %c %d %d %d %d %d", &piece, &color, &x1, &y1, &x2, &y2, &isCapture) != 7) {
        return 0;
    }

    // 1. Check valid coordinate boundaries (1 to 8)
    if (x1 < 1 || x1 > 8 || y1 < 1 || y1 > 8 || x2 < 1 || x2 > 8 || y2 < 1 || y2 > 8) {
        printf("Invalid coordinates\n");
        return 0;
    }

    // 2. Check for zero movement
    if (x1 == x2 && y1 == y2) {
        printf("Invalid move\n");
        return 0;
    }

    // Pre-calculate coordinate differences
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int isValid = 0;

    // 3. Piece-by-piece movement logic
    switch (piece) {
        case 'K': // King: 1 square in any direction
            if (dx <= 1 && dy <= 1) isValid = 1;
            break;

        case 'R': // Rook: Straight horizontal or vertical
            if (dx == 0 || dy == 0) isValid = 1;
            break;

        case 'B': // Bishop: Pure diagonal
            if (dx == dy) isValid = 1;
            break;

        case 'Q': // Queen: Rook + Bishop combination
            if ((dx == 0 || dy == 0) || (dx == dy)) isValid = 1;
            break;

        case 'N': // Knight: "L" shape (1x2 or 2x1)
            if ((dx == 1 && dy == 2) || (dx == 2 && dy == 1)) isValid = 1;
            break;

        case 'P': { // Pawn logic
            int direction = (color == 'W') ? 1 : -1;
            int homeRow   = (color == 'W') ? 2 : 7;
            int stepY     = y2 - y1; // Directional movement

            if (!isCapture) {
                // Normal 1-step forward
                if (dx == 0 && stepY == direction) {
                    isValid = 1;
                }
                // Initial 2-step forward from home row
                else if (dx == 0 && stepY == 2 * direction && y1 == homeRow) {
                    isValid = 1;
                }
            } else {
                // Diagonal capture 1-step forward
                if (dx == 1 && stepY == direction) {
                    isValid = 1;
                }
            }
            break;
        }
    }

    // Output final judgment
    if (isValid) {
        printf("Valid move\n");
    } else {
        printf("Invalid move\n");
    }

    return 0;
}
#include <stdio.h>
#define NUM_PLAYERS 11
int main() {
    int runs[11];
    int total_score = 0;
    printf("Enter runs scored by %d players:\n", NUM_PLAYERS);
    for (int i = 0; i < NUM_PLAYERS; i++) {
        scanf("%d", &runs[i]);
    }
    printf("\n");
    for (int i = 0; i < NUM_PLAYERS; i++) {
        int player_num = i + 1;
        int score = runs[i];
        total_score += score;
        if (score == 0) {
            printf("Player %d: OUT FOR A DUCK!\n", player_num);
        } else if (score > 0 && score < 30) {
            printf("Player %d: Scored %d runs a decent contribution \n", player_num, score);
        } else if (score >= 30 && score < 50) {
            printf("Player %d: Solid knock of %d runs!\n", player_num, score);
        } else if (score >= 50 && score < 100) {
            printf("Player %d: HALF-CENTURY! %d runs\n", player_num, score);
        } else if (score >= 100) {
            printf("Player %d: CENTURY!! What an innings - %d runs!\n", player_num, score);
        }
    }
    printf(" MATCH SUMMARY \n");
    printf("Total Team Score: %d\n", total_score);

    return 0;
}
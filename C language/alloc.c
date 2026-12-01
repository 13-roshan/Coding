#include <stdio.h>
#include <stdlib.h>
int main() {
    int *p, *q, i;
    p = malloc(5 * sizeof(int));
    q = calloc(5, sizeof(int));

    printf("Enter 5 numbers:\n");
    for(i = 0; i < 5; i++)
        scanf("%d", &p[i]);

    printf("Calloc values: ");
    for(i = 0; i < 5; i++)
        printf("%d ", q[i]);

    p = realloc(p, 7 * sizeof(int));
    printf("\nEnter 2 more numbers:\n");
    for(i = 5; i < 7; i++)
        scanf("%d", &p[i]);

    printf("All numbers: ");
    for(i = 0; i < 7; i++)
        printf("%d ", p[i]);
    free(p);
    free(q);

    return 0;
}

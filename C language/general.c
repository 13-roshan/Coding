#include <stdio.h>
#include <stdlib.h>                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                     aA~`
int main() {
    int *ptr, *p, *temp;
    int i, n = 5;
    ptr = (int *)malloc(n * sizeof(int));
    if (ptr == NULL) {
        printf("Memory allocation failed");
        return 1;
    }
    printf("Enter 5 numbers:\n");

    for (i = 0; i < n; i++) {
        scanf("%d", &ptr[i]);
    }
    printf("\nOriginal numbers:\n");

    for (i = 0; i < n; i++) {
        printf("%d ", ptr[i]);
    }
    p = (int *)calloc(n, sizeof(int));

    if (p == NULL) {
        printf("Calloc failed");
        free(ptr);
        return 1;
    }

    printf("\n\nCalloc values:\n");

    for (i = 0; i < n; i++) {
        printf("%d ", p[i]);
    }
    temp = (int *)realloc(ptr, 7 * sizeof(int));

    if (temp == NULL) {
        printf("Reallocation failed");
        free(ptr);
        free(p);
        return 1;
    }

    ptr = temp;

    printf("\n\nEnter 2 more numbers:\n");

    for (i = 5; i < 7; i++) {
        scanf("%d", &ptr[i]);
    }

    printf("\nAll 7 numbers:\n");

    for (i = 0; i < 7; i++) {
        printf("%d ", ptr[i]);
    }
    free(ptr);
    free(p);

    ptr = NULL;
    p = NULL;

    return 0;
}

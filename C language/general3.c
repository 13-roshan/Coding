#include <stdio.h>
struct Rectangle {
    float length;
    float width;
    float area;
    float perimeter;
};
int main() {
    struct Rectangle r[10];
    int i;
    for(i = 0; i < 10; i++) {
        printf("Enter length of rectangle %d: ", i+1);
        scanf("%f", &r[i].length);
        printf("Enter width: ");
        scanf("%f", &r[i].width);
        r[i].area = r[i].length * r[i].width;
        r[i].perimeter = 2 * (r[i].length + r[i].width);
        printf("Area = %.2f\n", r[i].area);
        printf("Perimeter = %.2f\n", r[i].perimeter);
    }
    printf("Size of struct Rectangle = %zu bytes",
           sizeof(struct Rectangle));
    return 0;
}

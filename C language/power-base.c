#include <stdio.h>
#include <math.h>

int main() {
    int  a,b,c;

    printf("Enter two numbers a and b : ");
    scanf("%d %d",&a,&b);

    c = pow(a,b);

    printf("Power of a b times is %d",c);
}
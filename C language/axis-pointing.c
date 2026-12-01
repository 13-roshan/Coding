#include <stdio.h>
int main()
{
   int x;
   int y;
   printf("Enter 1st point : ");
   scanf("%d",&x);
   printf("Enter 2nd point : ");
   scanf("%d",&y);
   if (x==0 && y==0)
        printf("The point lies on origin");
   else if(x==0)
        printf("The point lies on y axis");
   else if(y==0)
        printf("The point lies nn x axis");
   else 
        printf("The point does not lies on either of these axis");
    return 0;
}
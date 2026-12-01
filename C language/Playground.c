#include <stdio.h>
 int main()
 {
  int cp;
  printf("enter cost price :");
  scanf("%d", &cp);
  int sp;
  printf("enter selling price :");
  scanf("%d", &sp);
  if(sp>cp){printf("Profit");}
  else{ printf("Loss");}
  if (sp==cp){printf("Nor Profit Nor Loss");}
  return 0;
  }
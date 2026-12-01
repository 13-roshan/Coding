#include <stdio.h>
int main(){
    char ch;
    printf("enter a character : ");
    scanf("%c",&ch);
 if (ch>='A' && ch<='Z')
    {printf("upper case character");}
 else if(ch>='a' && ch<='z'){
    printf("lower case charactetr");}
 else if(ch==' '){
    printf("space");}
 else if(ch>='0' && ch<='9'){
    printf("number");}
 //else if(ch>='!' && ch<='*'){printf("characters");}

else{
    printf("special char");
}

    return 0;
}
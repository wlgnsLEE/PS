#include <stdio.h>

int main(void)
{
    int num1,num2;
    scanf("%d\n%d",&num1,&num2);
    int Hun = num2/100;
    int Ten = (num2%100)/10;
    int One = num2%10;
    
    printf("%d\n%d\n%d\n%d",(num1*One),(num1*Ten),(num1*Hun),((num1*One)+(num1*Ten*10)+(num1*Hun*100)));
    
}
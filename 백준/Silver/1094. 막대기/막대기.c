#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    int x;
    int bar = 64;
    int count = 0;
    scanf("%d", &x);
    while (x>0)
    {
        if (x >= bar)
        {
            x -= bar;
            count++;
        }
        bar /= 2;
    }
    printf("%d", count);
    return 0;
}
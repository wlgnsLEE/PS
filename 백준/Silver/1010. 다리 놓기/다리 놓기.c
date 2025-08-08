#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <math.h>

unsigned long long comb(int n, int m);

int main(void)
{
    int t, n, m;
    scanf("%d", &t);

    for (int i = 0; i < t; i++)
    {
        scanf("%d%d", &n, &m);
        printf("%llu\n", comb(m, n));
    }

    return 0;
}

unsigned long long comb(int n, int m)
{
    unsigned long long result = 1;
    int count_m = m;

    if ((n / 2) < m)
    {
        m = n - m;
        count_m = m;
    }

    for (int i = 0; i < count_m; i++)
    {
        result *= n;
        n--;
    }
    for (int i = 0; i < count_m; i++)
    {
        result /= m;
        m--;
    }

    return result;
}
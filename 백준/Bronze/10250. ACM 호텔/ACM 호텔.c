#include <stdio.h>
#include <string.h>

int main(void)
{
	int c, h, w, n;
	int floor = 0;
	int room_no = 0;
	scanf("%d", &c);

	for (int i = 0; i < c; i++)
	{
		scanf("%d%d%d", &h, &w, &n);

		if ((n % h) != 0)
		{
			floor = n % h;
			room_no = (n / h) + 1;
		}
		else if ((n % h) == 0)
		{
			floor = h;
			room_no = (n / h);
		}

		printf("%d\n", (floor * 100) + room_no);
	}
}
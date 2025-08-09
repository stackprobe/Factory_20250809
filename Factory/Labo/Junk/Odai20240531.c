#include <stdio.h>

int GetYearByAlpha(int alpha, int minYear)
{
	return minYear + ((alpha - 'A') - (minYear - 2001) % 26 + 26) % 26;
}

int GetYearByAlpha_Test(int alpha, int minYear)
{
	int y;

	for (y = minYear; ; y++)
	{
		int a = (y - 2001) % 26 + 'A';

		if (a == alpha)
		{
			return y;
		}
	}
}

main()
{
	int minYear;
	int alpha;

	for (minYear = 2001; minYear <= 3000; minYear++)
	{
		for (alpha = 'A'; alpha <= 'Z'; alpha++)
		{
			int y = GetYearByAlpha(alpha, minYear);
			int yTest = GetYearByAlpha_Test(alpha, minYear);

			if (y != yTest)
			{
				printf("BUGGED!\n");
				return;
			}
		}
	}
	printf("OK!\n");
}

#include "C:\Factory\Common\all.h"
#include "C:\Factory\Common\Options\CryptoRand.h"

//#define TEST_COUNT 1000000
//#define TEST_COUNT 100000
//#define TEST_COUNT 10000
//#define TEST_COUNT 1000
#define TEST_COUNT 100

uint64 Modulo2P64(uint64 x)
{
	return (~(uint64)0 % x + 1) % x;
}

uint64 Modulo2P64_Test(uint64 x)
{
	char *file = makeTempPath(NULL);
	char *line;
	FILE *fp;
	uint64 ret;

	execute_x(xcout("C:\\Factory\\Tools\\Keisan.exe 2 P 64 M %I64u > \"%s\"", x, file));

	fp = fileOpen(file, "rt");
	memFree(neReadLine(fp));
	line = neReadLine(fp);
	fileClose(fp);

	ret = toValue64(line);
	memFree(line);

	return ret;
}

void DoTest(uint64 x)
{
	uint64 ret = Modulo2P64(x);
	uint64 retTest = Modulo2P64_Test(x);

	if (ret != retTest)
	{
		cout("BUGGED!\n");
		error();
	}
}

int main(int argc, char **argv)
{
	uint64 c;

	for (c = 1; c < TEST_COUNT; c++)
	{
		DoTest(c);
	}
	for (c = 0; c < TEST_COUNT; c++)
	{
		DoTest(0xffffffffffffffff - c);
	}
	for (c = 0; c < TEST_COUNT; c++)
	{
		DoTest(getCryptoRand64());
	}
	cout("OK!\n");
}

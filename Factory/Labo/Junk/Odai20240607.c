#include "C:\Factory\Common\all.h"
#include "C:\Factory\Common\Options\CryptoRand.h"

#define TEST_COUNT 1000000

uint64 Modulo2P64_v01(uint64 x)
{
	return (~0ui64 % x + 1) % x;
}

uint64 Modulo2P64_v02(uint64 x)
{
	return (1ui64 << 63) < x ? (1ui64 << 63) - (x - (1ui64 << 63)) : (((1ui64 << 63) % x) * 2) % x;
}

uint64 Modulo2P64_v03(uint64 x)
{
	return ((~0ui64 - x) + 1) % x;
}

uint64 Modulo2P64_v04(uint64 x)
{
	return (uint64)-(sint64)x % x;
}

void DoTest(uint64 x)
{
	uint64 ret1 = Modulo2P64_v01(x);
	uint64 ret2 = Modulo2P64_v02(x);
	uint64 ret3 = Modulo2P64_v03(x);
	uint64 ret4 = Modulo2P64_v04(x);

	if (
		ret1 != ret2 ||
		ret1 != ret3 ||
		ret1 != ret4
		)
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

/*
	VSSln2010To2022.exe ソリューションファイル
*/

#include "C:\Factory\Common\all.h"

#define S_CR "\r"
#define S_LF "\n"

static void Main2(char *file)
{
	char *bText = readText_b(file);

	bText = replaceLine(bText, S_CR, "", 0);
	bText = replaceLine(
		bText
		, S_LF "# Visual C# Express 2010" S_LF
		, S_LF "# Visual Studio Version 17" S_LF
		, 0
		);
	bText = replaceLine(bText, S_LF, S_CR S_LF, 0);

	semiRemovePath(file);

	writeOneLineNoRet_b_cx(file, bText);
}

int main(int argc, char **argv)
{
	char *file = makeFullPath(nextArg());

	errorCase_m(!existFile(file), "ソリューションファイルが見つかりません。");
	errorCase_m(_stricmp("sln", getExt(file)), "ソリューションファイルではありません。");

	cout("+-------------------+\n");
	cout("| .sln 2010 -> 2022 |\n");
	cout("+-------------------+\n");
	cout("> %s\n", file);

	// confirm
	{
		cout("続行？\n");

		if (clearGetKey() == 0x1b)
			termination(0);

		cout("続行します。\n");
	}

	Main2(file);

	cout("done!\n");

	memFree(file);
}

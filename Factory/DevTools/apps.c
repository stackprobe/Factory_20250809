/*
	apps.exe コマンド名 コマンド引数...

		実行

	apps.exe コマンド名 "?"

		ヘルプ (Readme.txt 表示)
*/

#include "C:\Factory\Common\all.h"

static char *AppsDirs[] =
{
	"C:\\apps",
};

static char *FindCommand(char *commandName)
{
	uint index;

	// ---- check ----

	for (index = 0; index < lengthof(AppsDirs); index++)
	{
		char *appsDir = AppsDirs[index];

		errorCase_m(!existDir(appsDir), "no appsDir");
	}

	// ----

	for (index = 0; index < lengthof(AppsDirs); index++)
	{
		char *appsDir = AppsDirs[index];
		char *dir;
		char *fileNoExt;
		char *file;

		dir = combine(appsDir, commandName);
		fileNoExt = combine(dir, commandName);
		file = addExt(fileNoExt, "exe");

		memFree(dir);
//		memFree(fileNoExt); // addExt は strr なので、解放不要。

		if (existFile(file))
			return file;

		memFree(file);
	}
	error_m("指定されたアプリケーション・コマンドは見つかりません。");
	return NULL; // dummy
}
int main(int argc, char **argv)
{
	char *commandName = nextArg();
	char *command;
	char *commandLine;
	char *sOptions;
	autoList_t *options = newList();

	errorCase_m(!lineExp("<1,,--__09AZaz>", commandName), "不正なアプリケーション・コマンド名");

	command = FindCommand(commandName);

	while (hasArgs(1))
	{
		char *option = nextArg();

		if (strchr(option, ' '))
			addElement(options, (uint)xcout("\"%s\"", option));
		else
			addElement(options, (uint)strx(option));
	}
	sOptions = untokenize(options, " ");

	if (!strcmp(sOptions, "?"))
		commandLine = xcout("START %s", changeLocal(command, "Readme.txt")); // g
	else
		commandLine = xcout("%s %s", command, sOptions);

	coExecute(commandLine);

	memFree(command);
	memFree(commandLine);
	memFree(sOptions);
	releaseDim(options, 1);
}

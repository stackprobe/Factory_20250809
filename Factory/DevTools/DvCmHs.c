/*
	display Dev *Commons dir Hash

	相違発見時、続行しなければ相違のあるファイルセットを FOUNDLISTFILE へ書き出す。
	但し、相違がファイルの有無であった場合 FOUNDLISTFILE は削除される。
	相違無しの場合も FOUNDLISTFILE は削除される。
*/

#include "C:\Factory\Common\all.h"

static autoList_t *CommonsDirNames;
static autoList_t *CommonsDirsList;
static int ExistDiffOverall;

static int IsCommonsDir(char *dir)
{
	return
		!_stricmp(getLocal(dir), "Commons") ||
		!_stricmp(getLocal(dir), "Drawings") ||
		!_stricmp(getLocal(dir), "GameCommons") ||
		!_stricmp(getLocal(dir), "WebServices");
}
static void AddCommonsDirsIfExist(char *projDir)
{
	autoList_t *dirs = slsDirs(projDir);
	char *dir;
	uint index;

	foreach (dirs, dir, index)
	{
		if (IsCommonsDir(dir))
		{
			char *name = getLocal(dir);
			uint namePos;

			cout("< %s\n", dir);
			cout("> %s\n", name);

			namePos = findLineCase(CommonsDirNames, name, 1);

			if (namePos == getCount(CommonsDirNames))
			{
				addElement(CommonsDirNames, (uint)strx(name));
				addElement(CommonsDirsList, (uint)newList());
			}
			addElement(getList(CommonsDirsList, namePos), (uint)strx(dir));
		}
	}
	releaseDim(dirs, 1);
}
static char *GetDirMD5(char *dir)
{
	char *rdrFile = makeTempPath("tmp");
	char *hash;

	execute_x(xcout("C:\\Factory\\Tools\\dmd5.exe /S \"%s\" > \"%s\"", dir, rdrFile));

	hash = readFirstLine(rdrFile);

	errorCase(!lineExp("<32,09af>", hash));

	removeFile(rdrFile);
	memFree(rdrFile);

	return hash;
}
static void OneDiffFileSetToFoundFileList(autoList_t *commonsDirs)
{
	char *firstCommonsDir;
	autoList_t *files;
	char *file;
	uint index;

	LOGPOS();

	firstCommonsDir = getLine(commonsDirs, 0);
	files = slssFiles(firstCommonsDir);
	changeRoots(files, firstCommonsDir, NULL);

	foreach (files, file, index)
	{
		char *commonsDir;
		uint commonsDirIndex;

		foreach (commonsDirs, commonsDir, commonsDirIndex)
		if (commonsDirIndex)
		{
			char *file1 = combine(firstCommonsDir, file);
			char *file2 = combine(commonsDir, file);
			int existAndDiff;

			existAndDiff = existFile(file2) && !isSameFile(file1, file2);

			memFree(file1);
			memFree(file2);

			if (existAndDiff) // ? 相違あり
				break;
		}

		if (commonsDirIndex < getCount(commonsDirs)) // ? 相違を発見した。-> 相違ありファイルセットを FOUNDLISTFILE へ書き出す。
		{
			FILE *fp = fileOpen(FOUNDLISTFILE, "wt");

			foreach (commonsDirs, commonsDir, commonsDirIndex)
				writeLine_x(fp, combine(commonsDir, file));

			fileClose(fp);
			LOGPOS();
			break;
		}
	}
	releaseDim(files, 1);

	LOGPOS();
}
static void ShowCommonsDirs(char *name, autoList_t *commonsDirs)
{
	char *dir;
	uint index;
	char *firstHash = NULL;
	int existDiff = 0;

	cout("\n");
	cout("----\n");
	cout("%s\n", name);

	foreach (commonsDirs, dir, index)
	{
		char *hash = GetDirMD5(dir);

		cout("%s %s\n", hash, dir);

		if (firstHash)
			existDiff |= _stricmp(firstHash, hash);
		else
			firstHash = strx(hash);

		memFree(hash);
	}
	memFree(firstHash);

	if (existDiff)
	{
		cout("+----------+\n");
		cout("| 相違あり |\n");
		cout("+----------+\n");
		cout("続行？この相違を無視して続行しますか？\n");

		if (clearGetKey() == 0x1b)
		{
			OneDiffFileSetToFoundFileList(commonsDirs);
			termination(0);
		}
		cout("続行します。\n");

		ExistDiffOverall = 1;
	}
}
static void ShowAllCommonsDirs(void)
{
	char *name;
	uint index;

	foreach (CommonsDirNames, name, index)
	{
		ShowCommonsDirs(name, getList(CommonsDirsList, index));

		if (ExistDiffOverall) // 相違を発見したらここで中止する。
			break;
	}

	if (ExistDiffOverall)
	{
		cout("\n");
		cout("#####################\n");
		cout("## 1件以上相違あり ##\n");
		cout("#####################\n");
	}
}
int main(int argc, char **argv)
{
	autoList_t *rootDirs = getFollowArgs(0); // g
	char *rootDir;
	uint rootDir_index;
	autoList_t *dirs = newList();
	char *dir;
	uint index;

error(); // 使用停止 @ 2024.12.14

	// 2024.12.12 -- 引数廃止＆対象DIR固定化
	{
		rootDirs = newList();
//		addElement(rootDirs, (uint)"C:\\develop"); // 廃止 @ 2024.12.14
		addElement(rootDirs, (uint)"C:\\temp"); // dummy
	}

	foreach (rootDirs, rootDir, rootDir_index)
	{
		rootDir = makeFullPath(rootDir);
		errorCase(!existDir(rootDir));

		addElements_x(dirs, slsDirs(rootDir));
	}

	removeFileIfExist(FOUNDLISTFILE); // あらかじめ削除しておく。

	CommonsDirNames = newList();
	CommonsDirsList = newList();

	foreach (dirs, dir, index)
	{
		autoList_t *files = lsFiles(dir);
		char *file;
		uint index;

		foreach (files, file, index)
			if (!_stricmp(getExt(file), "csproj"))
				break;

		if (index < getCount(files)) // ? プロジェクトDIR
		{
			AddCommonsDirsIfExist(dir);
		}
		else // ? not プロジェクトDIR
		{
			addElements_x(dirs, slsDirs(dir));
		}
		releaseDim(files, 1);
	}
	releaseDim(dirs, 1);

	ShowAllCommonsDirs();
}

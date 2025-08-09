/*
	display Dev Batch file Hash

	相違発見時、続行しなければ相違のあるファイルセットを FOUNDLISTFILE へ書き出す。
	相違無しの場合 FOUNDLISTFILE は削除される。
*/

#include "C:\Factory\Common\all.h"

static autoList_t *CleanBatches;
static autoList_t *ReleaseBatches;
static autoList_t *ReleaseBatchGroupNames;
static int ExistDiffOverall;

#if 0 // 廃止 @ 2024.12.11
static int IsOutOfNormFile(char *file)
{
	char *line = readFirstLine(file);
	int ret = 0;

	if (!strcmp(line, "REM OUT-OF-NORM"))
	{
		cout("-------------------------------- %s\n", file);
		ret = 1;
	}
	memFree(line);
	return ret;
}
#endif
static char *GetFileMD5(char *file)
{
	char *rdrFile = makeTempPath("tmp");
	char *hash;

	execute_x(xcout("C:\\Factory\\Tools\\md5.exe \"%s\" > \"%s\"", file, rdrFile));

	hash = readFirstLine(rdrFile);

	errorCase(!lineExp("<32,09af>", hash));

	removeFile(rdrFile);
	memFree(rdrFile);

	return hash;
}
static void DiffFileSetToFoundFileList(autoList_t *batches)
{
	writeLines(FOUNDLISTFILE, batches);
}
static void ShowBatchFiles(char *name, autoList_t *batches)
{
	char *batch;
	uint index;
	char *firstHash = NULL;
	int existDiff = 0;

	cout("\n");
	cout("----\n");
	cout("%s\n", name);

	foreach (batches, batch, index)
//	if (!IsOutOfNormFile(batch)) // 廃止 @ 2024.12.11
	{
		char *hash = GetFileMD5(batch);

		cout("%s %s\n", hash, batch);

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
			DiffFileSetToFoundFileList(batches);
			termination(0);
		}
		cout("続行します。\n");

		ExistDiffOverall = 1;
	}
}
static void ShowAllBatchFiles(void)
{
	ShowBatchFiles("Clean.bat", CleanBatches);

	// ReleaseBatchGroupNames の種類毎に ReleaseBatches を処理する。
	{
		autoList_t *groupNames = newList();
		char *groupName;
		uint groupName_index;

		{
			autoList_t *tmpList = copyAutoList(ReleaseBatchGroupNames);
			rapidSortLines(tmpList);
			distinctLines(tmpList, groupNames, NULL);
			releaseAutoList(tmpList);
		}

		foreach (groupNames, groupName, groupName_index)
		{
			char *name = xcout("Release.bat (%s)", groupName);
			autoList_t *batches = newList();
			char *batch;
			uint batch_index;

			foreach (ReleaseBatches, batch, batch_index)
				if (!strcmp(groupName, getLine(ReleaseBatchGroupNames, batch_index)))
					addElement(batches, (uint)batch);

			ShowBatchFiles(name, batches);

			memFree(name);
			releaseAutoList(batches);
		}
		releaseAutoList(groupNames);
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

		addElements_x(dirs, slssDirs(rootDir));
	}

	removeFileIfExist(FOUNDLISTFILE); // あらかじめ削除しておく。

	foreach (dirs, dir, index)
	{
		if (!*dir) // ? 除外済み
		{
			// noop
		}
		else if (lineExp("<1,,AZaz>20200001", getLocal(dir))) // ? プロジェクトDIR
		{
			char *dirYen = xcout("%s\\", dir);
			char *dir2;
			uint index2;

			foreach (dirs, dir2, index2)
				if (startsWithICase(dir2, dirYen))
					*dir2 = '\0'; // 配下を除外

			memFree(dirYen);
		}
		else
		{
			*dir = '\0'; // 除外
		}
	}
	trimLines(dirs);

	CleanBatches           = newList();
	ReleaseBatches         = newList();
	ReleaseBatchGroupNames = newList();

	foreach (dirs, dir, index)
	{
		char *cleanFile   = changeLocal(dir, "Clean.bat");
		char *releaseFile = changeLocal(dir, "Release.bat");

		errorCase(!existFile(cleanFile));
		errorCase(!existFile(releaseFile));

		addElement(CleanBatches, (uint)cleanFile);
		addElement(ReleaseBatches, (uint)releaseFile);
		addElement(ReleaseBatchGroupNames, (uint)strx(getLocal(dir)));
	}
	releaseDim(dirs, 1);

	ShowAllBatchFiles();
}

/*
	lssSetStamp.exe 日時

	lssSetStamp.exe 作成日時 最終更新日時

	lssSetStamp.exe 作成日時 最終アクセス日時 最終更新日時

	----
	使用例

	lssSetStamp.exe 20230916213325000

	lssSetStamp.exe 20230916213311000 20230916213322000

	lssSetStamp.exe 20230916213301000 20230916213302000 20230916213303000
*/

#include "C:\Factory\Common\all.h"

static uint64 ArgToStamp(char *arg)
{
	errorCase_m(!lineExp("<17,09>", arg), "Bad time-stamp arg (not YYYYMMDDHHIISSLLL)");

	return toValue64(arg);
}
static void DoAllSetStamp(uint64 createStamp, uint64 accessStamp, uint64 updateStamp)
{
	autoList_t *files = readLines(FOUNDLISTFILE);
	char *file;
	uint index;

	foreach (files, file, index)
		cout("> %s\n", file);

	cout("<C %I64u\n", createStamp);
	cout("<A %I64u\n", accessStamp);
	cout("<U %I64u\n", updateStamp);

	// confirm
	{
		cout("続行？\n");

		if (clearGetKey() == 0x1b)
			termination(0);

		cout("続行します。\n");
	}

	LOGPOS();

	foreach (files, file, index)
	{
		errorCase_m(!existFile(file), "no file");

		/*
			不正な日時は setFileStamp() 内で error() にしてくれるはず。
		*/
		setFileStamp(file, createStamp, accessStamp, updateStamp);
	}
	LOGPOS();

	releaseDim(files, 1);
}
int main(int argc, char **argv)
{
	if (hasArgs(2))
	{
		uint64 createStamp;
		uint64 accessStamp;
		uint64 updateStamp;

		createStamp = ArgToStamp(nextArg());
		accessStamp = ArgToStamp(nextArg());
		updateStamp = ArgToStamp(nextArg());

		DoAllSetStamp(createStamp, accessStamp, updateStamp);
		return;
	}
	if (hasArgs(2))
	{
		uint64 createStamp;
		uint64 updateStamp;

		createStamp = ArgToStamp(nextArg());
		updateStamp = ArgToStamp(nextArg());

		DoAllSetStamp(createStamp, m_max(createStamp, updateStamp), updateStamp);
		return;
	}
	if (hasArgs(1))
	{
		uint64 stamp;

		stamp = ArgToStamp(nextArg());

		DoAllSetStamp(stamp, stamp, stamp);
		return;
	}
}

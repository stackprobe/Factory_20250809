/*
	acp.exe 入力ファイル 出力ファイル

		入力ファイル, 出力ファイル ... パス内の *P をカレントDIRのローカル名(プロジェクト名)に置き換える。
			プロジェクト名に日付が付いていれば除去する。

		ルートDIRから実行するとプロジェクト名を得られないためエラーになる。
*/

#include "C:\Factory\Common\all.h"

#define REP_PTN_PROJECT_NAME "*P"

int main(int argc, char **argv)
{
	char *rFile;
	char *wFile;
	char *projectName = getLocal(getCwd()); // g

	errorCase(m_isEmpty(projectName));

	if (lineExp("<8,09>_<1,,>", projectName)) // ? 日付が付いている。-> 除去する。
		projectName += 9;

	LOGPOS();
	cout("P %s\n", projectName);

	rFile = strx(nextArg());
	wFile = strx(nextArg());

	rFile = replaceLine(rFile, REP_PTN_PROJECT_NAME, projectName, 0);
	wFile = replaceLine(wFile, REP_PTN_PROJECT_NAME, projectName, 0);

	rFile = makeFullPath_x(rFile);
	wFile = makeFullPath_x(wFile);

	cout("< %s\n", rFile);
	cout("> %s\n", wFile);

	copyFile(rFile, wFile);

	LOGPOS();

	memFree(rFile);
	memFree(wFile);

	LOGPOS();
}

#include "C:\Factory\Common\all.h"

int main(int argc, char **argv)
{
	autoList_t *rootDirs = getFollowArgs(0);
	char *rootDir;
	uint rootDir_index;
	char *strOptRootDirs;

error(); // égópí‚é~ @ 2024.12.14

	// 2024.12.12 -- à¯êîîpé~ÅïëŒè€DIRå≈íËâª
	{
		rootDirs = newList();
//		addElement(rootDirs, (uint)"C:\\develop"); // DvXXHs Ç…ãLèqÇµÇΩÅB
	}

	foreach (rootDirs, rootDir, rootDir_index)
	{
		rootDir = makeFullPath(rootDir);
		errorCase(!existDir(rootDir));
		setElement(rootDirs, rootDir_index, (uint)rootDir);
	}

	// set strOptRootDirs
	{
		char *buff = strx("");

		foreach (rootDirs, rootDir, rootDir_index)
		{
			if (rootDir_index)
				buff = addChar(buff, ' ');

			buff = addChar(buff, '"');
			buff = addLine(buff, rootDir);
			buff = addChar(buff, '"');
		}
		strOptRootDirs = buff;
	}

	coExecute_x(xcout("DvBtHs %s", strOptRootDirs));

	if (lastSystemRet)
		return;

	if (existFile(FOUNDLISTFILE))
		return;

	coExecute_x(xcout("DvUtHs %s", strOptRootDirs));

	if (lastSystemRet)
		return;

	if (existFile(FOUNDLISTFILE))
		return;

	coExecute_x(xcout("DvCmHs %s", strOptRootDirs));

	releaseDim(rootDirs, 1);
}

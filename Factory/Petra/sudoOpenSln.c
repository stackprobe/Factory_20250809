#include "C:\Factory\Common\all.h"

int main(int argc, char **argv)
{
	autoList_t *files = slsFiles(".");
	char *file;
	uint index;

	LOGPOS();
	eraseParents(files);

	foreach (files, file, index)
		if (!_stricmp(getExt(file), "sln"))
			break;

	errorCase_m(!file, "solution file does not exist");

	LOGPOS();
	coExecute_x(xcout("sudo %s", file));
	LOGPOS();

	releaseDim(files, 1);
}

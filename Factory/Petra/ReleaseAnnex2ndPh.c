#include "C:\Factory\Common\all.h"

#define R_DIR "C:\\temp\\Annex.out\\Annex"
#define W_DIR "C:\\app\\Annex"

int main(int argc, char **argv)
{
	errorCase(!existDir(R_DIR));
	errorCase(!existDir(W_DIR)); // ”O‚Ì‚½‚ß‘¶İ‚·‚é‚±‚Æ‚ğ—v‹‚·‚éB‰‰ñ‚Í©•ª‚Åì‚Á‚Ä‚¨‚¢‚Ä‚ËI

	LOGPOS();
	recurClearDir(W_DIR);
	LOGPOS();
	moveDir(R_DIR, W_DIR);
	LOGPOS();
	removeDir(R_DIR);
	LOGPOS();
}

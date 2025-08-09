IF _%1 == _ GOTO END

CALL C:\Factory\SetEnv.bat
CALL ff
CALL Clean

CALL dd
CALL qq

MD C:\home\GitHub\Store%1\Dev
MD C:\home\GitHub\Store%1\Factory
C:\Factory\Petra\makeMITLicense.exe C:\home\GitHub\Store%1\LICENSE

C:\Factory\Petra\GitRelease.exe %1
C:\app\Annex\SubTools\Dev\CopyDevDevBinToStoreJ.exe Dev %1
C:\app\Annex\GitHubRepositoryFilter.exe C:\home\GitHub\Store%1
C:\apps\GitCommit\GitCommit.exe C:\home\GitHub\Store%1

:END
TIMEOUT 2

CALL C:\Factory\SetEnv.bat
CALL Clean.bat
cx **
IF ERRORLEVEL 1 C:\app\MsgBox\MsgBox.exe E "BUILD ERROR"

C:\app\Annex\SubTools\Dev\CheersToGimlet.exe Gattonero20200001 Gattonero20200001 out\Game.exe
C:\app\Annex\SubTools\Dev\CopyDXLibDLL2o.exe Gattonero20200001\Gattonero20200001\Gattonero20200001.csproj out
C:\app\Annex\SubTools\Dev\MakeFormExeHashFile.exe out *
xcp doc out

C:\app\Annex\SubTools\Dev\MakeResourceCluster.exe /R Gattonero20200001\Gattonero20200001 C:\home\Resource out\Resource.dat out\ResourceAuthors.txt
C:\app\Annex\SubTools\Dev\MakeResourceCluster.exe /S Storage out\Storage.dat

C:\app\Annex\SubTools\Dev\PostBuildProcessor.exe . out

C:\Factory\SubTools\zip.exe /D out

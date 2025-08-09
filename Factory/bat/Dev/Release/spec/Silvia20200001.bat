CALL C:\Factory\SetEnv.bat
CALL Clean.bat
cx **
IF ERRORLEVEL 1 C:\app\MsgBox\MsgBox.exe E "BUILD ERROR"

acp Silvia20200001\Silvia20200001\bin\Release\Silvia20200001.exe out\*P.exe
C:\app\Annex\SubTools\Dev\MakeFormExeHashFile.exe out *
xcp doc out

C:\app\Annex\SubTools\Dev\PostBuildProcessor.exe . out

C:\Factory\SubTools\zip.exe /D out

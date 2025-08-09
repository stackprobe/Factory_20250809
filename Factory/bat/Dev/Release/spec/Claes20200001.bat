CALL C:\Factory\SetEnv.bat
CALL Clean.bat
cx **
IF ERRORLEVEL 1 C:\app\MsgBox\MsgBox.exe E "BUILD ERROR"

acp Claes20200001\Claes20200001\bin\Release\Claes20200001.exe out\*P.exe
xcp doc out

C:\app\Annex\SubTools\Dev\PostBuildProcessor.exe . out

C:\Factory\SubTools\zip.exe /D out

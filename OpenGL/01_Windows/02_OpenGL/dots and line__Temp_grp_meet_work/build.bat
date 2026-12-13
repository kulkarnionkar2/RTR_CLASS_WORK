@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
cl.exe /nologo /c /EHsc /I C:\freeglut\include OGL_temp.cpp || exit /b 1
link.exe /nologo OGL_temp.obj /LIBPATH:C:\freeglut\lib\x64 freeglut.lib opengl32.lib /SUBSYSTEM:CONSOLE || exit /b 1
echo BUILD OK
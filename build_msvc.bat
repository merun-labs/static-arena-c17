@echo off
cl /nologo /O2 /std:c17 /W4 arena_bench.c /Fe:arena_bench.exe
if errorlevel 1 exit /b 1
arena_bench.exe

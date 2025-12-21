@echo off
setlocal

REM 実行場所（App）
set ROOT=%CD%

REM 出力先
set ARCHIVE_DIR=%ROOT%\SimpleRuntimeReflection

echo Archiving SimpleRuntimeReflection...
echo From: %ROOT%
echo To  : %ARCHIVE_DIR%
echo.

REM 既存フォルダがあったら中止（事故防止）
if exist "%ARCHIVE_DIR%" (
    echo [ERROR] SimpleRuntimeReflection already exists.
    goto END
)

REM 作成
mkdir "%ARCHIVE_DIR%"
mkdir "%ARCHIVE_DIR%\include"
mkdir "%ARCHIVE_DIR%\src"

REM include をコピー
xcopy "%ROOT%\include" "%ARCHIVE_DIR%\include" /E /I /Y > nul
if errorlevel 1 (
    echo [ERROR] Failed to copy include files.
    goto END
)

REM src をコピー
xcopy "%ROOT%\src" "%ARCHIVE_DIR%\src" /E /I /Y > nul
if errorlevel 1 (
    echo [ERROR] Failed to copy source files.
    goto END
)

echo Archive completed successfully.

:END
echo.
pause
endlocal
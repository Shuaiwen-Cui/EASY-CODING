@echo off
setlocal DisableDelayedExpansion

rem Upload all EASY-CODING changes on the current branch.
rem Usage: windows-upload.bat [commit message]

set "REPO_URL=https://github.com/Shuaiwen-Cui/EASY-CODING.git"

where git >nul 2>&1
if errorlevel 1 (
    echo [ERROR] Git is not installed or is not available in PATH.
    exit /b 1
)

cd /d "%~dp0" || exit /b 1

git rev-parse --is-inside-work-tree >nul 2>&1
if errorlevel 1 (
    echo [ERROR] This script is not inside a Git repository.
    exit /b 1
)

set "PUSH_URL="
for /f "delims=" %%U in ('git remote get-url --push --all origin') do (
    if defined PUSH_URL goto invalid_remote
    if not "%%U"=="%REPO_URL%" goto invalid_remote
    set "PUSH_URL=%%U"
)
if not defined PUSH_URL goto invalid_remote

set "BRANCH="
for /f "delims=" %%B in ('git branch --show-current') do set "BRANCH=%%B"
if not defined BRANCH (
    echo [ERROR] Cannot upload while Git is in detached HEAD state.
    exit /b 1
)

set "COMMIT_MESSAGE=%~1"
:next_arg
shift
if "%~1"=="" goto message_ready
set "COMMIT_MESSAGE=%COMMIT_MESSAGE% %~1"
goto next_arg

:message_ready
if not defined COMMIT_MESSAGE set "COMMIT_MESSAGE=Update EASY-CODING %DATE% %TIME%"

echo [1/3] Staging all changes...
git add -A
if errorlevel 1 exit /b 1

git diff --cached --quiet
if errorlevel 2 exit /b 1
if errorlevel 1 (
    echo [2/3] Creating commit...
    git commit -m "%COMMIT_MESSAGE%"
    if errorlevel 1 exit /b 1
) else (
    echo [2/3] No new changes to commit.
)

echo [3/3] Pushing branch "%BRANCH%" to origin...
git push -u origin "%BRANCH%"
if errorlevel 1 (
    echo [ERROR] Upload failed.
    exit /b 1
)

echo [SUCCESS] Repository uploaded successfully.
exit /b 0

:invalid_remote
echo [ERROR] Expected origin to push only to %REPO_URL% 1>&2
exit /b 1

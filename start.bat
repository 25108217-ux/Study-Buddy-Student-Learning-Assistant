@echo off
setlocal
cd /d "%~dp0"
where python >nul 2>nul
if not errorlevel 1 (
  python run_studybuddy.py
) else (
  where py >nul 2>nul
  if not errorlevel 1 (
    py -3 run_studybuddy.py
  ) else (
    echo Python 3 was not found. Install it from https://www.python.org/downloads/ and enable Add Python to PATH.
    pause
    exit /b 1
  )
)
if errorlevel 1 pause
endlocal

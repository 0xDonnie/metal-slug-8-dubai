@echo off
rem Avvia Metal Slug 8: Dubai da questa cartella, dopo averlo compilato (docs\dubai.md). Serve la ROM in ROM\mslug2.zip.
cd /d "%~dp0"
if not exist "ROM\mslug2.zip" echo Manca la ROM: mettila in ROM\mslug2.zip & pause & exit /b 1
if not exist "build\launch\Release\current.json" echo Il gioco non e' ancora compilato: vedi docs\dubai.md & pause & exit /b 1
powershell -NoProfile -Command "$g = (Get-Content 'build\launch\Release\current.json' -Raw | ConvertFrom-Json).executable; & $g --missions --logo tools\dubai\logo-0xdonnie.png --mods metal-slug-8-dubai %*"
if errorlevel 1 pause

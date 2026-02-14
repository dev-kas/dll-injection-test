@echo off
pushd
cd /d "%~dp0"
start "Game" cmd /k "GuessingGame\GuessingGame.exe"
start "Solver" cmd /k "Solver\Solver.exe"
popd

@echo off
echo ========================================
echo Build GoRecord - Discord Client
echo ========================================

REM Vérifier si CMake est installé
cmake --version >nul 2>&1
if errorlevel 1 (
    echo Erreur: CMake n'est pas installé ou pas dans le PATH
    echo Téléchargez CMake depuis: https://cmake.org/download/
    pause
    exit /b 1
)

REM Créer le répertoire de build
if not exist build mkdir build
cd build

echo Configuration du projet...
cmake .. -G "Visual Studio 17 2022" -A x64
if errorlevel 1 (
    echo Erreur lors de la configuration
    pause
    exit /b 1
)

echo Compilation du projet...
cmake --build . --config Release
if errorlevel 1 (
    echo Erreur lors de la compilation
    pause
    exit /b 1
)

echo ========================================
echo Build terminé avec succès !
echo ========================================
echo.
echo Exécutable créé: build\Release\gorecord.exe
echo.
echo Pour tester:
echo   cd build\Release
echo   gorecord.exe
echo.
pause

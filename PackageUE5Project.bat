@echo off
setlocal EnableDelayedExpansion

:: ============================================================
::  PackageUE5Project.bat
::  Packages an Unreal Engine 5 project via RunUAT
::
::  USAGE:
::    PackageUE5Project.bat [OPTIONS]
::
::  OPTIONS:
::    -project   <path>     Path to the .uproject file.
::                          If omitted, scans the script's own directory.
::    -config    <cfg>      Build configuration: DebugGame | Development | Shipping
::                          Default: Development
::    -platform  <plat>     Target platform: PC | PS5 | Xbox | Android | iOS
::                          Default: PC
::    -output    <path>     Directory to write packaged build.
::                          Default: <script_dir>\Build\<platform>\<config>
::
::  EXAMPLES:
::    PackageUE5Project.bat
::    PackageUE5Project.bat -project "C:\MyGame\MyGame.uproject" -config Shipping -platform PC -output "D:\Builds\MyGame"
::    PackageUE5Project.bat -config DebugGame -platform Android
:: ============================================================

:: ---------------------------------------------------------------
:: 0. Parse arguments
:: ---------------------------------------------------------------
set "ARG_PROJECT="
set "ARG_CONFIG=Development"
set "ARG_PLATFORM=PC"
set "ARG_OUTPUT="

:parse_args
if "%~1"=="" goto args_done
if /i "%~1"=="-project"  ( set "ARG_PROJECT=%~2"  & shift & shift & goto parse_args )
if /i "%~1"=="-config"   ( set "ARG_CONFIG=%~2"   & shift & shift & goto parse_args )
if /i "%~1"=="-platform" ( set "ARG_PLATFORM=%~2" & shift & shift & goto parse_args )
if /i "%~1"=="-output"   ( set "ARG_OUTPUT=%~2"   & shift & shift & goto parse_args )
echo [WARN] Unknown argument: %~1
shift & goto parse_args
:args_done

:: ---------------------------------------------------------------
:: 1. Locate .uproject
:: ---------------------------------------------------------------
set "SCRIPT_DIR=%~dp0"
:: Strip trailing backslash
if "%SCRIPT_DIR:~-1%"=="\" set "SCRIPT_DIR=%SCRIPT_DIR:~0,-1%"

if not "%ARG_PROJECT%"=="" (
    set "UPROJECT_PATH=%ARG_PROJECT%"
) else (
    echo [INFO] -project not specified. Scanning "%SCRIPT_DIR%" for a .uproject file...
    for %%F in ("%SCRIPT_DIR%\*.uproject") do (
        set "UPROJECT_PATH=%%~fF"
        goto found_uproject
    )
    echo [ERROR] No .uproject file found in "%SCRIPT_DIR%".
    echo         Please pass -project ^<path^> explicitly.
    goto :error_exit
)

:found_uproject
if not exist "%UPROJECT_PATH%" (
    echo [ERROR] .uproject not found: "%UPROJECT_PATH%"
    goto :error_exit
)
echo [INFO] Project : "%UPROJECT_PATH%"

:: ---------------------------------------------------------------
:: 2. Validate / map build configuration
:: ---------------------------------------------------------------
set "UE_CONFIG="
if /i "%ARG_CONFIG%"=="DebugGame"   set "UE_CONFIG=DebugGame"
if /i "%ARG_CONFIG%"=="Development" set "UE_CONFIG=Development"
if /i "%ARG_CONFIG%"=="Shipping"    set "UE_CONFIG=Shipping"

if "%UE_CONFIG%"=="" (
    echo [ERROR] Unknown config "%ARG_CONFIG%". Use: DebugGame, Development, Shipping
    goto :error_exit
)
echo [INFO] Config  : %UE_CONFIG%

:: ---------------------------------------------------------------
:: 3. Validate / map platform to UE internal name
:: ---------------------------------------------------------------
set "UE_PLATFORM="
if /i "%ARG_PLATFORM%"=="PC"      set "UE_PLATFORM=Win64"
if /i "%ARG_PLATFORM%"=="PS5"     set "UE_PLATFORM=PS5"
if /i "%ARG_PLATFORM%"=="Xbox"    set "UE_PLATFORM=XSX"
if /i "%ARG_PLATFORM%"=="Android" set "UE_PLATFORM=Android"
if /i "%ARG_PLATFORM%"=="iOS"     set "UE_PLATFORM=IOS"

if "%UE_PLATFORM%"=="" (
    echo [ERROR] Unknown platform "%ARG_PLATFORM%". Use: PC, PS5, Xbox, Android, iOS
    goto :error_exit
)
echo [INFO] Platform: %ARG_PLATFORM% ^(UE: %UE_PLATFORM%^)

:: ---------------------------------------------------------------
:: 4. Resolve output directory
:: ---------------------------------------------------------------
if not "%ARG_OUTPUT%"=="" (
    set "OUTPUT_DIR=%ARG_OUTPUT%"
) else (
    set "OUTPUT_DIR=%SCRIPT_DIR%\Build\%ARG_PLATFORM%\%UE_CONFIG%"
)
echo [INFO] Output  : "%OUTPUT_DIR%"

:: ---------------------------------------------------------------
:: 5. Locate Unreal Engine installation via registry
::    Tries HKCU first, then HKLM. Supports UE 5.0 – 5.9.
:: ---------------------------------------------------------------
set "UAT_PATH="

for %%V in (5.5 5.4 5.3 5.2 5.1 5.0 5.6 5.7 5.8 5.9) do (
    if "!UAT_PATH!"=="" (
        for %%H in (HKCU HKLM) do (
            if "!UAT_PATH!"=="" (
                for /f "usebackq tokens=2*" %%A in (
                    `reg query "%%H\SOFTWARE\EpicGames\Unreal Engine\%%V" /v InstalledDirectory 2^>nul`
                ) do (
                    set "UE_ROOT=%%B"
                    if exist "!UE_ROOT!\Engine\Build\BatchFiles\RunUAT.bat" (
                        set "UAT_PATH=!UE_ROOT!\Engine\Build\BatchFiles\RunUAT.bat"
                        set "UE_VERSION=%%V"
                    )
                )
            )
        )
    )
)

:: Fallback: check common install locations
if "%UAT_PATH%"=="" (
    for %%D in (
        "C:\Program Files\Epic Games\UE_5.5"
        "C:\Program Files\Epic Games\UE_5.4"
        "C:\Program Files\Epic Games\UE_5.3"
        "C:\Program Files\Epic Games\UE_5.2"
        "C:\Program Files\Epic Games\UE_5.1"
        "C:\Program Files\Epic Games\UE_5.0"
    ) do (
        if "!UAT_PATH!"=="" (
            if exist "%%~D\Engine\Build\BatchFiles\RunUAT.bat" (
                set "UAT_PATH=%%~D\Engine\Build\BatchFiles\RunUAT.bat"
                set "UE_VERSION=%%~nxD"
            )
        )
    )
)

if "%UAT_PATH%"=="" (
    echo [ERROR] Could not locate Unreal Engine installation.
    echo         Please set the UAT_PATH variable manually at the top of this script.
    echo         Example: set "UAT_PATH=C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\RunUAT.bat"
    goto :error_exit
)
echo [INFO] Engine  : UE %UE_VERSION%
echo [INFO] UAT     : "%UAT_PATH%"

:: ---------------------------------------------------------------
:: 6. Build the RunUAT command
:: ---------------------------------------------------------------
set "UAT_ARGS=BuildCookRun"
set "UAT_ARGS=%UAT_ARGS% -project="%UPROJECT_PATH%""
set "UAT_ARGS=%UAT_ARGS% -platform=%UE_PLATFORM%"
set "UAT_ARGS=%UAT_ARGS% -clientconfig=%UE_CONFIG%"
set "UAT_ARGS=%UAT_ARGS% -serverconfig=%UE_CONFIG%"
set "UAT_ARGS=%UAT_ARGS% -archivedir="%OUTPUT_DIR%""
set "UAT_ARGS=%UAT_ARGS% -noP4"
set "UAT_ARGS=%UAT_ARGS% -build"
set "UAT_ARGS=%UAT_ARGS% -cook"
set "UAT_ARGS=%UAT_ARGS% -stage"
set "UAT_ARGS=%UAT_ARGS% -package"
set "UAT_ARGS=%UAT_ARGS% -archive"

:: Platform-specific additions
if /i "%UE_PLATFORM%"=="Android" (
    set "UAT_ARGS=%UAT_ARGS% -cookflavor=Multi"
)
if /i "%UE_PLATFORM%"=="IOS" (
    set "UAT_ARGS=%UAT_ARGS% -distribution"
)

:: ---------------------------------------------------------------
:: 7. Run it
:: ---------------------------------------------------------------
echo.
echo ============================================================
echo  Starting package...
echo ============================================================
echo.

call "%UAT_PATH%" %UAT_ARGS%
set "UAT_EXIT=%ERRORLEVEL%"

echo.
if %UAT_EXIT%==0 (
    echo ============================================================
    echo  [SUCCESS] Package complete.
    echo  Output: "%OUTPUT_DIR%"
    echo ============================================================
) else (
    echo ============================================================
    echo  [FAILED] RunUAT exited with code %UAT_EXIT%
    echo  Check the log above for details.
    echo ============================================================
    goto :error_exit
)

endlocal
exit /b 0

:error_exit
endlocal
exit /b 1

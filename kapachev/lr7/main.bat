::сделать bat для формирования html файла
::main.bat dir
::echo ^<html^> > result.html
::echo ^<head^> >> result.html
::for%%f in (...)
::	call process.bat
::закрываем теги и файла
::process.bat name pathName
::заполняет список файлов
::name не содержит расширения
::формирует строку для конкретного файла
::в html должен быть список файлов при нажатии на который файл или открывается или скачивается
@echo off
chcp 65001 >nul

set "OUT=%~1\result.html"

echo ^<!DOCTYPE html^> > "%OUT%"
echo ^<html lang="ru"^> >> "%OUT%"
echo ^<head^>>> "%OUT%"
echo   ^<meta charset="UTF-8"^>>> "%OUT%"
echo   ^<title^>Список файлов^</title^>>> "%OUT%"
echo ^</head^>>> "%OUT%"
echo ^<body^>>> "%OUT%"
echo ^<ul^> >> "%OUT%"
for %%F in ("%~1\*.*") do (
	call "%~dp0process.bat" "%%~fF" "%%~nF" "%OUT%"
)
echo ^</ul^>>> "%OUT%"
echo ^</body^> >> "%OUT%"
echo ^</html^> >> "%OUT%"

start "" "%OUT%"
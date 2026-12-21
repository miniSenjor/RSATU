@echo off
:: Меняем обратные слэши на прямые для file://
::set "URL_PATH=%FULL_PATH:\=/%"

echo ^<li^>^<a href="file:///%~1"^>%~2^</a^>^</li^>>> "%~3"

#include <iostream>
#include <windows.h>
#include <string>

using namespace std;

int main()
{
	SetConsoleOutputCP(1251);
    const DWORD BUF_SIZE = 16384;
    HANDLE file = CreateFileMapping(
        INVALID_HANDLE_VALUE,
        NULL,
        PAGE_READWRITE,
        0,
        BUF_SIZE,
        L"MY_SHARE_PAGE");
    if (file == NULL)
    {
        cerr << "Ошибка CreateFileMapping" << GetLastError() << endl;
        return 1;
    }
    LPVOID pData = MapViewOfFile(file, FILE_MAP_ALL_ACCESS, 0, 0, BUF_SIZE);
    if (pData == NULL) {
        std::cerr << "Ошибка MapViewOfFile: " << GetLastError() << std::endl;
        CloseHandle(file);
        return 1;
    }

    //2
    HANDLE hEvent = CreateEvent(NULL, true, false, L"syncEvent");

    if (hEvent == NULL) {
        std::cerr << "Ошибка CreateEvent: " << GetLastError() << std::endl;
        UnmapViewOfFile(pData);
        CloseHandle(hEvent);
        return 1;
    }

    cout << "Введите данные для передачи" << endl;
    string data;
    getline(cin, data);

    size_t copySize = (data.size() < BUF_SIZE - 1) ? data.size() : (BUF_SIZE - 1);
    memcpy(pData, data.c_str(), copySize);
    static_cast<char*>(pData)[copySize] = '\0'; // Гарантируем конец строки

    if (!SetEvent(hEvent)) {
        std::cerr << "Ошибка SetEvent: " << GetLastError() << std::endl;
    }
    else {
        std::cout << "[Передатчик] Данные записаны, сигнал отправлен." << std::endl;
    }


    UnmapViewOfFile(pData);
    CloseHandle(file);
    return 0;
}

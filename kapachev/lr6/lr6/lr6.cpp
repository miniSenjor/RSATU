#include <iostream>
#include <windows.h>

using namespace std;

int main()
{
    SetConsoleOutputCP(1251);
    //1
    //const wchar_t* SHM_NAME = L"Local\\MyUniqueSharedMemory";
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

    //3
    cout << "[Приемник] Ожидание данных..." << endl;
    DWORD dwWaitResult = WaitForSingleObject(hEvent, INFINITE);

    if (dwWaitResult == WAIT_OBJECT_0) {
        std::cout << "[Приемник] Получено сообщение: " << static_cast<char*>(pData) << std::endl;
    }
    else {
        std::cerr << "[Приемник] Ошибка ожидания: " << GetLastError() << std::endl;
    }


    CloseHandle(hEvent);
    UnmapViewOfFile(pData);
    CloseHandle(file);
    return 0;
}

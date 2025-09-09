#include <iostream>
#include <Windows.h>
#include <tchar.h>

#define TEXT(x) _TEXT(x)

#define PIPE_BUFFER_SIZE 1024
#define PIPE_BUFFER_NAME TEXT("\\\\.\\pipe\\n0xPipe")

#ifdef UNICODE
#define _tcout std::wcout
#define _tcerr std::wcerr
#else
#define _tcout std::cout
#define _tcerr std::cerr
#endif

int main()
{
    TCHAR buffer[PIPE_BUFFER_SIZE]{};
    HANDLE pipe = CreateNamedPipe(
        PIPE_BUFFER_NAME,
        PIPE_ACCESS_DUPLEX,
        PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT,
        1,
        PIPE_BUFFER_SIZE,
        PIPE_BUFFER_SIZE,
        NMPWAIT_USE_DEFAULT_WAIT,
        NULL
    );

    if (pipe == INVALID_HANDLE_VALUE)
    {
        _tcerr << TEXT("CreateNamedPipe failed with: ") << GetLastError() << std::endl;
        return 1;
    }

    if (!ConnectNamedPipe(pipe, NULL) && GetLastError() != ERROR_PIPE_CONNECTED)
    {
        _tcerr << TEXT("ConnectNamedPipe failed with: ") << GetLastError() << std::endl;
        CloseHandle(pipe);
        return 1;
    }

    while (true)
    {
        DWORD bytesRead{};
        if (ReadFile(pipe, buffer, PIPE_BUFFER_SIZE - 1, &bytesRead, NULL))
        {
            buffer[bytesRead / sizeof(TCHAR)] = TEXT('\0');
            _tcout << buffer << std::endl;
        }
    }

    DisconnectNamedPipe(pipe);
    CloseHandle(pipe);

    return 0;
}

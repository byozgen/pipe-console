#include "console.hpp"
#include "constants.hpp"

Console::Console()
{
    while ((this->m_pipe = CreateFile(
        PIPE_BUFFER_NAME,
        GENERIC_WRITE | GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        NULL,
        OPEN_EXISTING,
        FILE_FLAG_WRITE_THROUGH,
        NULL
    )) == INVALID_HANDLE_VALUE);
}

void Console::SendPipeMessage(CMSTR msg)
{
    WriteFile(this->m_pipe, msg, (_tcslen(msg) + 1) * sizeof(TCHAR), NULL, NULL);
    FlushFileBuffers(this->m_pipe);
}

Console::~Console()
{
    CloseHandle(this->m_pipe);
}
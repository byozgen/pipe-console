#include <Windows.h>
#include <TlHelp32.h>
#include <iostream>
#include <string>

#include "console.hpp"

void n0x()
{
	Console n0x;
	for (size_t i = 0;; ++i)
		n0x.SendPipeMessage(_tto_string(i).c_str());
}

BOOL WINAPI DllMain(_In_ HMODULE hModuleHandle, _In_ DWORD dwReasonForCall, _In_ LPVOID lpvReserved)
{
	UNREFERENCED_PARAMETER(lpvReserved);

	if (dwReasonForCall == DLL_PROCESS_ATTACH)
	{
		CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)n0x, NULL, NULL, NULL);
		DisableThreadLibraryCalls(hModuleHandle);
	}

	return TRUE;
}
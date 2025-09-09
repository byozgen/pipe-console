#pragma once

#include "utils.hpp"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

class Console
{
public:
	Console();
	~Console();

	void SendPipeMessage(CMSTR msg);

private:
	HANDLE m_pipe{};
};
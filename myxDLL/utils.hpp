#pragma once

#include <tchar.h>

#define TEXT(x) _TEXT(x)

#ifdef UNICODE
#define _tto_string std::to_wstring
#else
#define _tto_string std::to_string
#endif

typedef const TCHAR* CMSTR;
typedef       TCHAR* MSTR;
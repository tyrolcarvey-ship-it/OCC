#pragma once

#include <string>
#include <fstream>
#include <sstream>

#ifdef UNICODE

#define String std::wstring
#define StringStream std::wstringstream
#define SScanf swscanf_s
#define VSnprintf _vsnwprintf_s
#define Stdout std::wcout
#define ATOI _wtoi
#define ATOL _wtol
#define ATO64 _wtoi64

#else

#define String std::string
#define StringStream std::stringstream
#define SScanf sscanf_s
#define VSnprintf _vsnprintf_s
#define Stdout std::cout
#define ATOI atoi
#define ATOL atol
#define ATO64 _atoi64

#endif

#define ARRAY_COUNT(X) (sizeof(X)/sizeof(X[0]))
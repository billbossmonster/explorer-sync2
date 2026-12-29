/* Test-only WinCE API shim. Never used in target build. */
#ifndef TEST_WINDOWS_H
#define TEST_WINDOWS_H
#include <wchar.h>
#include <stddef.h>
typedef void *HINSTANCE;
typedef wchar_t WCHAR;
typedef WCHAR *LPWSTR;
typedef struct { unsigned long dwOSVersionInfoSize, dwMajorVersion, dwMinorVersion, dwBuildNumber; } OSVERSIONINFO;
#define WINAPI
#define SM_CXSCREEN 0
#define SM_CYSCREEN 1
#define MB_OK 0
#define IDOK 1
int GetVersionEx(OSVERSIONINFO *v);
int GetSystemMetrics(int metric);
int wsprintf(WCHAR *buffer, const WCHAR *format, ...);
int MessageBox(void *parent, const WCHAR *text, const WCHAR *caption, unsigned flags);
#endif

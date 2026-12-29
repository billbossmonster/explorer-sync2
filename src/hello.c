/* Original Explorer SYNC 2 diagnostic. No registry, file, vehicle or audio writes. */
#include <windows.h>

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPWSTR command, int show)
{
    OSVERSIONINFO version;
    WCHAR message[256];
    int width, height, result;
    (void)instance;
    (void)previous;
    (void)command;
    (void)show;
    version.dwOSVersionInfoSize = sizeof(version);
    width = GetSystemMetrics(SM_CXSCREEN);
    height = GetSystemMetrics(SM_CYSCREEN);
    if (GetVersionEx(&version)) {
        wsprintf(message, L"Hello, Explorer!\r\nWindows CE %u.%u (build %u)\r\nScreen: %d x %d\r\n\r\nTap OK to return.",
                 (unsigned)version.dwMajorVersion, (unsigned)version.dwMinorVersion,
                 (unsigned)version.dwBuildNumber, width, height);
    } else {
        wsprintf(message, L"Hello, Explorer!\r\nOS version unavailable\r\nScreen: %d x %d\r\n\r\nTap OK to return.", width, height);
    }
    result = MessageBox(NULL, message, L"Explorer SYNC2 | P0", MB_OK);
    return result == IDOK ? 0 : 1;
}

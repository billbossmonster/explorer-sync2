#include "windows.h"
#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
static int version_success = 1, dialog_result = IDOK, call_count;
static WCHAR captured[256];
int GetVersionEx(OSVERSIONINFO *v) {
    assert(v->dwOSVersionInfoSize == sizeof(*v));
    if (!version_success) return 0;
    v->dwMajorVersion=6; v->dwMinorVersion=0; v->dwBuildNumber=1234; return 1;
}
int GetSystemMetrics(int metric) { assert(metric == SM_CXSCREEN || metric == SM_CYSCREEN); return metric == SM_CXSCREEN ? 800 : 480; }
int wsprintf(WCHAR *buffer, const WCHAR *format, ...) {
    int n; va_list args; va_start(args, format); n=vswprintf(buffer,256,format,args); va_end(args);
    assert(n >= 0 && n < 256); return n;
}
int MessageBox(void *parent, const WCHAR *text, const WCHAR *caption, unsigned flags) {
    assert(!parent && flags == MB_OK && wcscmp(caption,L"Explorer SYNC2 | P0")==0);
    assert(wcslen(text)<256); wcscpy(captured,text); call_count++; return dialog_result;
}
int WinMain(HINSTANCE,HINSTANCE,LPWSTR,int);
int main(void) {
    assert(WinMain(NULL,NULL,NULL,0)==0);
    assert(wcsstr(captured,L"Hello, Explorer!") && wcsstr(captured,L"Windows CE 6.0 (build 1234)") && wcsstr(captured,L"800 x 480"));
    version_success=0;
    assert(WinMain(NULL,NULL,NULL,0)==0 && wcsstr(captured,L"OS version unavailable"));
    dialog_result=0;
    assert(WinMain(NULL,NULL,NULL,0)==1 && call_count==3);
    puts("PASS: normal version, unavailable version, dialog failure; mock APIs only");
    return 0;
}

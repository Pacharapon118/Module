#include <windows.h>
#include <stdio.h>
int main()
{
    STARTUPINFO si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));
    char commandLine[] = "calc.exe";
    printf("Parent PID: %lu\n", GetCurrentProcessId());
    BOOL ok = CreateProcessA(
        NULL,        
        commandLine,
        NULL, NULL,  
        FALSE,       
        0,          
        NULL,        
        NULL,        
        &si, &pi);
    if (!ok)
    {
        DWORD e = GetLastError();
        printf("CreateProcess failed (error %lu)\n", e);
        return 1;
    }
    printf("Child PID: %lu\n", pi.dwProcessId);
    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    return 0;
}
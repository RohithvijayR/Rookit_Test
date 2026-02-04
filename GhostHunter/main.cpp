#include <windows.h>
#include <tlhelp32.h>
#include <iostream>
#include <vector>
#include <set>
#include <string>

// Retrieve list of processes using the standard API (what Task Manager uses)
std::set<DWORD> GetStandardProcessList() {
    std::set<DWORD> pids;
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE) return pids;

    PROCESSENTRY32 pe;
    pe.dwSize = sizeof(PROCESSENTRY32);

    if (Process32First(hSnapshot, &pe)) {
        do {
            pids.insert(pe.th32ProcessID);
        } while (Process32Next(hSnapshot, &pe));
    }
    CloseHandle(hSnapshot);
    return pids;
}

// Check if a PID exists by attempting to open it
bool DoesProcessExist(DWORD pid) {
    // Attempt to open with limited rights just to check existence
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (hProcess) {
        CloseHandle(hProcess);
        return true;
    }
    // If access is denied, the process exists!
    if (GetLastError() == ERROR_ACCESS_DENIED) {
        return true;
    }
    return false;
}

int main() {
    printf("==========================================\n");
    printf("        GhostHunter - Anomaly Detector    \n");
    printf("==========================================\n");
    printf("[*] Scanning standard process list...\n");

    std::set<DWORD> standardPids = GetStandardProcessList();
    printf("[*] Found %llu visible processes.\n", standardPids.size());

    printf("[*] Starting Deep Scan (Brute-force PID check)...\n");
    
    int hiddenCount = 0;
    // PIDs are usually multiples of 4
    for (DWORD pid = 0; pid < 0x4E20; pid += 4) {
        if (pid == 0) continue; // Skip System Idle Process for noise

        bool exists = DoesProcessExist(pid);
        bool visible = standardPids.count(pid);

        if (exists && !visible) {
            printf("\n[ALERT] HIDDEN PROCESS DETECTED!\n");
            printf("   PID: %d\n", pid);
            printf("   Status: Exists in Kernel, but missing from Snapshot.\n");
            hiddenCount++;
        }
    }

    if (hiddenCount == 0) {
        printf("\n[+] No hidden processes detected. System appears clean.\n");
    } else {
        printf("\n[!] Scan complete. %d hidden process(es) found.\n", hiddenCount);
    }

    printf("\nPress Enter to exit...");
    getchar();
    return 0;
}

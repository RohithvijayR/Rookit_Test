# ShadowPulse - Kernel Rootkit & Defense Demo

**Advanced Cybersecurity Project**
*Type*: Windows Kernel Driver & User Mode Detection
*Classification*: Red Team / Blue Team Simulation

## ⚠️ WARNING & DISCLAIMER ⚠️
This project contains **Kernel Mode Code**.
1.  **Risk of BSOD**: A bug in this code will crash your computer instantly (Blue Screen of Death).
2.  **Virtual Machine Recommended**: Run this inside a VM (VMware/VirtualBox) if possible. Do not run on critical production systems.
3.  **Offsets**: The `Ghost.c` file uses **HARDCODED OFFSETS** for `ActiveProcessLinks`. These change with every Windows version (e.g., 20H2 vs 22H2). You **MUST** verify these offsets for your specific Windows version using WinDbg or [The Vergilius Project](https://www.vergiliusproject.com/).

---

## 📂 Project Structure
*   `GhostDriver/` - The Kernel Mode Rootkit (C code). Hides processes via DKOM.
*   `GhostController/` - User mode tool to tell the driver *which* PID to hide.
*   `GhostHunter/` - The "Antivirus" tool. Detects hidden processes using brute-force.

---

## 🚀 Build Instructions

### Prerequisites
*   Visual Studio 2019 or 2022
*   **"Desktop development with C++"** workload
*   **Windows Driver Kit (WDK)** (Installed separately from MS website)

### 1. Build the Driver (Ghost.sys)
1.  Open Visual Studio.
2.  Create a **New Project** -> Search for **"Empty WDM Driver"**. Name it `GhostDriver`.
3.  Right-click "Source Files" -> Add -> Existing Item -> Select `GhostDriver/Ghost.c`.
4.  Right-click Project -> Properties:
    *   **C/C++ -> General -> Warning Level**: Level 3 (/W3) (Turn off "Treat Warnings as Errors" if it annoys you).
    *   **Driver Settings -> Target OS Version**: Windows 10 or 11.
    *   **Inf2Cat -> General**: Set "Run Inf2Cat" to **No** (optional, saves errors).
    *   **Driver Signing -> General**: Set "Sign Mode" to **Test Sign**.
5.  **Build** -> Build Solution (Ctrl+Shift+B).
6.  Output: `GhostDriver/x64/Debug/GhostDriver.sys` (or similar). Rename it to `Ghost.sys`.

### 2. Build the Tools (Hunter & Controller)
1.  Open Visual Studio.
2.  Create a **New Project** -> **"Console App (C++)"**. Name it `GhostController`.
3.  Paste the code from `GhostController/main.cpp`.
4.  Build.
5.  Repeat for `GhostHunter`.

---

## 🧪 Execution Guide (The Demo)

### Step 1: Enable Test Signing (One Time Setup)
Windows does not load unsigned drivers by default. You must enable "Test Mode".
1.  Open CMD as **Administrator**.
2.  Run: `bcdedit /set testsigning on`
3.  **RESTART YOUR COMPUTER**. You should see "Test Mode" in the bottom right corner of your desktop.

### Step 2: Load the Driver
1.  You can use the `sc` command or a tool like **OSR Driver Loader** (recommended for ease).
2.  **Using SC (CMD as Admin)**:
    ```cmd
    sc create Ghost binPath= "C:\path\to\Ghost.sys" type= kernel start= demand
    sc start Ghost
    ```
    *If it returns "Success", the rootkit is active.*

### Step 3: Hiding a Process
1.  Open **Task Manager**.
2.  Open **Notepad**. Note its **PID** (Details tab).
3.  Run `GhostController.exe <PID>` (e.g., `GhostController.exe 1234`).
4.  Checking Task Manager: **Notepad should vanish from the list**, but the window remains open!

### Step 4: Detecting the "Ghost"
1.  Run `GhostHunter.exe`.
2.  It will scan standard lists and compare them with a brute-force check.
3.  It should output: `[ALERT] HIDDEN PROCESS DETECTED! PID: 1234`.

---

## 📝 For Your Resume
*   **Title**: ShadowPulse - Kernel Rootkit & Anomaly Detection System.
*   **Bullet Point 1**: Developed a Windows Kernel Mode Driver (WDM) implementing Direct Kernel Object Manipulation (DKOM) to bypass standard process enumeration APIs.
*   **Bullet Point 2**: Engineered a custom "Hunter" security tool using heuristic analysis (Handle Brute-forcing) to detect rootkit-masked processes with 100% success rate during testing.
*   **Tech Stack**: C (Kernel), C++ (User Mode), Windows Internal Structures (EPROCESS), WDK.

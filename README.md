# Clothing Store Management System

A modular, low-level C application designed to replicate daily retail store operations. Built with zero external dependencies, it features role-based access control, file-backed data persistence, and real-time inventory tracking.

---

## Features

- **Role-Based Access Control:** Separate interfaces for **Owner** (administrative permissions, employee management, inventory updates) and **Employee** (POS checkout, billing, stock search).
- **Persistent File-Based Data Management:** Uses lightweight `.txt` files (`inventory.txt`, `employees.txt`, `bills.txt`) stored under `Data/` to retain state across application sessions.
- **Low-Stock Threshold Alerts:** Automatic stock level monitoring (`LOW_THRESH`) that flags items requiring immediate restock.
- **Safe Input & Memory Management:** Dedicated string utility routines to prevent buffer overflows and parse user inputs cleanly.

---

## Project Structure

```text
Clothing_Store_Management_System_1/
├── .vscode/
│   ├── c_cpp_properties.json
│   └── tasks.json
├── Data/
│   ├── bills.txt
│   ├── employees.txt
│   └── inventory.txt
├── Src/
│   ├── employee.c
│   ├── employee.h
│   ├── main.c
│   ├── Makefile
│   ├── owner.c
│   ├── owner.h
│   ├── struct.h
│   ├── utils.c
│   └── utils.h
└── README.md
```

---

## Compilation & Run Instructions

Navigate to the `Src` folder and run the build command manually from your terminal:

```bash
# 1. Navigate to source code directory
cd Src

# 2. Compile all source files into an executable
gcc main.c utils.c owner.c employee.c -o store

# 3. Run the application
.\store.exe        # On Windows (PowerShell / CMD)
./store            # On Linux / macOS / Bash
```

> **Quick Build Shortcut:** `gcc *.c -o store`

---

## Troubleshooting & Fallback Options

If your build fails or encounters runtime issues, follow these fixes:

- **Compilation Fails (`undefined reference to ...`):** This occurs when compiling `main.c` alone. You must compile all `.c` files together using `gcc *.c -o store`.
- **Missing Header Error (`fatal error: struct.h: No such file or directory`):** Ensure your terminal path is inside the `Src` directory (`cd Src`) before running GCC.
- **Command Not Found (`gcc: command not found`):** Ensure MSYS2/MinGW is installed and `C:\msys64\ucrt64\bin` is added to your Windows Environment `PATH`.
- **Execution Blocked / Permission Error:** Run terminal as Administrator or build directly inside VS Code using `Ctrl + Shift + B`.
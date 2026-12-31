# 🔐 Byte Bloom Password Security Toolkit

A Windows desktop application built in C++ with the Win32 API. This project demonstrates core programming concepts such as structures, functions, Data Structures (Vectors, Sets, Arrays), exception handling and a graphical user interface.

## ✨ Features

* **🔍 Strength Checker:** Scores a sample password out of 100, detects common patterns and gives suggestions.
* **🎲 Password, Passphrase and PIN Generators:** Random generation using the Windows `BCryptGenRandom` function.
* **⚖️ Compare Passwords:** Shows the strength scores of two samples side by side.
* **📋 Policy Checker:** Checks a custom minimum length with optional number and symbol rules.
* **🧠 Cybersecurity Quiz:** Five questions with instant feedback and a session best score.
* **🛡️ Security Guide:** Simple habits for protecting accounts.

## 🛠️ Technologies Used

* **Language:** C++
* **Standard Template Library (STL):** `std::vector`, `std::set`, `std::array`, `std::string`
* **String Streams:** `<sstream>` for input validation and formatting
* **Error Handling:** `<stdexcept>` exceptions
* **System Libraries:** `<windows.h>` for the interface and `<bcrypt.h>` for random numbers

The application does not save passwords to any file. Use sample passwords only.

## 🚀 How to Run

### Prerequisites
* A C++17 compiler installed on your system (e.g., MinGW/GCC).
* Windows Operating System.

### Installation & Execution
1. Clone this repository or download the source code.
2. Open your terminal or command prompt and navigate to the project directory.
3. Compile the C++ file using the following command:
   ```bash
   g++ -std=c++17 project.cpp -o password_toolkit.exe -lgdi32 -luser32
   ```
4. Run the program:
   ```bash
   password_toolkit.exe
   ```

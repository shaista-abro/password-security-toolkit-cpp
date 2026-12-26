# Password Security Toolkit — C++ GUI

A Windows desktop application that demonstrates password security concepts through an interactive, dark-themed graphical interface. Developed as a C++ learning project for **Byte Bloom** by Shaista.

## Features

| Module | Description |
| --- | --- |
| Password strength checker | Educational strength score, character analysis, basic pattern detection and improvement suggestions |
| Random password generator | Custom length, selectable character groups, batch generation and entropy estimates |
| Passphrase generator | Random word selection from a 128-word demonstration dictionary |
| PIN generator | Random numeric PIN samples |
| Password comparison | Side-by-side estimated strength meters |
| Custom policy checker | Check a sample against configurable length, number and symbol rules |
| Cybersecurity quiz | Five interactive questions with immediate feedback and a final score |
| Security guide | Practical password security learning tips |

The application also provides masked password input with a show/hide control and in-memory session statistics.

## Screenshots

Application screenshots can be added to a screenshots/ folder after capturing the running Windows application. Use only fictional sample inputs; never include real credentials.

## Getting started

### Requirements

- Windows with a C++17-compatible compiler (for example, MinGW-w64 g++)
- VS Code or another C++ editor (optional)

### Build and run

From a terminal in the repository folder:

```powershell
g++ -std=c++17 password.cpp -o password.exe -mwindows -luser32 -lgdi32
.\password.exe
```

The program opens a separate Windows desktop window. No third-party GUI framework is required.

### Core logic tests on Linux

The non-Windows build runs the portable core smoke tests rather than opening the GUI:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic password.cpp -o toolkit-tests
./toolkit-tests
```

## Project structure

```text
password-security-toolkit-cpp/
├── password.cpp
├── README.md
├── .gitignore
└── AI_DISCLOSURE.md
```

## Concepts used

- C++ functions, structures, strings, vectors, sets and loops
- Conditional statements, input validation and exception handling
- Event-driven Windows GUI programming and custom drawing
- Operating-system random number generation and unbiased character selection
- Entropy calculations for randomly generated samples

## Security and limitations

This is an educational demonstration, not a production password manager or a comprehensive password-strength assessment. The strength score is a heuristic based on length, character categories and a small list of obvious patterns; it does not check a breach database or accurately measure the entropy of user-chosen passwords. The checker counts bytes rather than Unicode code points.

Generated sample passwords, passphrases and PINs use operating-system randomness. Entropy estimates apply to the random selection process, and selecting a character group does not guarantee that it appears in every generated password. The built-in word list is intentionally small for learning. Custom policy results indicate whether specific rules were met, not whether a password is secure.

The application does not intentionally save passwords to disk. Session statistics reset on exit. Revealed inputs and generated outputs are visible, so use sample data only, especially when recording or taking screenshots. For real accounts, use a trusted password manager and multi-factor authentication.

## References

- [NIST SP 800-63B-4 — Authentication and Authenticator Management](https://pages.nist.gov/800-63-4/sp800-63b.html)
- [Microsoft Learn — BCryptGenRandom](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptgenrandom)

## About Byte Bloom

**Shaista** | CSE student | Learning through practical programming projects

YouTube: [Byte Bloom](https://www.youtube.com/@byteBloomwithShaista-74)

*Keep Learning. Keep Building. Keep Blooming!*

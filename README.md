\# Terminal Snake Game in C



A classic arcade Snake game developed entirely in \*\*C\*\* for Windows, playable directly inside the terminal. This project features a complete Game Loop architecture, non-blocking input handling, dynamic tail movement tracking via array manipulation, and progressive difficulty scaling.



\## ✨ Features

\- \*\*Fluid Movement:\*\* Real-time input handling using `W`, `A`, `S`, `D` keys without requiring the Enter key.

\- \*\*Dynamic Difficulty:\*\* The game speed increases progressively each time a specific score threshold is reached.

\- \*\*Anti-Suicide Algorithm:\*\* The system rejects sudden 180° direction changes that would cause accidental self-collisions.

\- \*\*Safe Food Generation:\*\* Food is randomly generated with a collision check system to prevent it from spawning on top of the snake's body.



\## 🛠️ Technologies Used

\- C Programming Language (ISO C99 standard or later)

\- Windows-specific libraries (`<windows.h>`, `<conio.h>`) for time delays and non-blocking keyboard input handling.



\## 🚀 How to Run the Game

1\. Clone the repository or download the source code file.

2\. Open the project in an IDE (CLion is recommended) or compile it via Windows terminal using GCC:

```bash

&#x20;  gcc main.c -o snake.exe

3\. Run the generated snake.exe file inside your command prompt.



\## Credits \& Collaboration

This project was developed as a hands-on learning experience in C programming and logic design, optimized through a collaborative code review and refactoring process with the AI Gemini.


#include <iostream>
#include <conio.h>
#include <windows.h>
#include <string>
#include <vector>

using namespace std;

void setCursorPosition(int x, int y) {
    static const HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coord = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(hOut, coord);
}

void hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

int main() {
    int score = 0;
    int delay = 50;
    int height = 10;
    int width = 40;
    int dinoY = height - 1;
    int cactusX = width - 1;
    bool gameover = false;
    int jumpStage = 0;

    hideCursor();
    system("cls");

    while (!gameover) {
        if (_kbhit()) {
            char key = _getch();
            if (key == ' ' && dinoY == height - 1) {
                jumpStage = 1;
            }
        }

        if (jumpStage > 0) {
            if (jumpStage <= 4) dinoY = height - 2;
            else if (jumpStage <= 8) dinoY = height - 3;
            else if (jumpStage <= 12) dinoY = height - 2;
            else {
                dinoY = height - 1;
                jumpStage = 0;
            }
            if (jumpStage != 0) jumpStage++;
        } else {
            dinoY = height - 1;
        }

        cactusX--;
        if (cactusX < 0) {
            cactusX = width - 1;
            score++;
        }

        if (cactusX == 0 && dinoY == height - 1) {
            gameover = true;
        }

        string output = "";
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (i == dinoY && j == 0) {
                    output += "O";
                }
                else if (i == height - 1 && j == cactusX) {
                    output += "X";
                }
                else if (i == height - 1) {
                    output += "-";
                }
                else {
                    output += " ";
                }
            }
            output += "\n";
        }
        output += "Score: " + to_string(score) + "\n";
        
        setCursorPosition(0, 0);
        cout << output;
        Sleep(delay);
    }

    setCursorPosition(0, height + 1);
    cout << "Game over! Your score is " << score << "." << endl;

    return 0;
}

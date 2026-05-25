#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <ctime>

using namespace std;

const int WIDTH = 30;
const int HEIGHT = 20;

int headX, headY, foodX, foodY, score, level;
bool gameOver;

enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };
Direction dir;
vector<pair<int, int>> snake;

void HideCursor() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hOut, &cursorInfo);
}

void SetCursorPosition(int x, int y) {
    COORD coord = { (short)x, (short)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void GenerateFood() {
    while (true) {
        foodX = rand() % WIDTH;
        foodY = rand() % HEIGHT;
        bool onSnake = false;

        for (auto segment : snake) {
            if (segment.first == foodX && segment.second == foodY) {
                onSnake = true;
                break;
            }
        }
        if (!onSnake) break;
    }
}

void Setup() {
    srand((unsigned)time(0));
    SetConsoleOutputCP(CP_UTF8);
    gameOver = false;
    dir = RIGHT;
    headX = WIDTH / 2;
    headY = HEIGHT / 2;
    score = 0;
    level = 1;
    snake.clear();
    snake.push_back({ headX, headY });
    GenerateFood();
    HideCursor();
}

void Draw() {
    SetCursorPosition(0, 0);
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    // Top Border (Red)
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);
    for (int i = 0; i < WIDTH + 2; i++) cout << "##";
    cout << "\n";

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0) {
                SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);
                cout << "##";
            }

            SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);

            if (i == headY && j == headX)
                cout << "🟢";
            else if (i == foodY && j == foodX)
                cout << "🍎";
            else {
                bool print = false;
                for (int k = 1; k < snake.size(); k++) {
                    if (snake[k].first == j && snake[k].second == i) {
                        cout << "🟩";
                        print = true;
                        break;
                    }
                }
                if (!print) cout << "  ";
            }

            if (j == WIDTH - 1) {
                SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);
                cout << "##";
            }
        }
        cout << "\n";
    }

    // Bottom Border (Red)
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);
    for (int i = 0; i < WIDTH + 2; i++) cout << "##";
    cout << "\n";

    // Game Info
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    cout << "🎮 Score: " << score << "   🔥 Level: " << level << "\n";
    cout << "Controls: [W] Up  [A] Left  [S] Down  [D] Right  [X] Exit\n";
}

void Input() {
    if (_kbhit()) {
        char key = _getch();
        switch (key) {
            case 'a': if (dir != RIGHT) dir = LEFT; break;
            case 'd': if (dir != LEFT)  dir = RIGHT; break;
            case 'w': if (dir != DOWN)  dir = UP; break;
            case 's': if (dir != UP)    dir = DOWN; break;
            case 'x': gameOver = true; break;
        }
    }
}

void Logic() {
    for (int i = snake.size() - 1; i > 0; i--) {
        snake[i] = snake[i - 1];
    }

    switch (dir) {
        case LEFT:  headX--; break;
        case RIGHT: headX++; break;
        case UP:    headY--; break;
        case DOWN:  headY++; break;
        default: break;
    }

    snake[0] = { headX, headY };

    // Wall collision
    if (headX < 0 || headX >= WIDTH || headY < 0 || headY >= HEIGHT) {
        gameOver = true;
        return;
    }

    // Self collision
    for (int i = 1; i < snake.size(); i++) {
        if (snake[i].first == headX && snake[i].second == headY) {
            gameOver = true;
            return;
        }
    }

    // Food collision
    if (headX == foodX && headY == foodY) {
        score += 10;
        snake.push_back({ -1, -1 });
        GenerateFood();

        if (score % 50 == 0) level++;
    }
}

int GetSpeed() {
    int speed = 150 - (level - 1) * 20;
    return (speed < 50) ? 50 : speed;
}

void GameOverScreen() {
    SetCursorPosition(0, HEIGHT + 5);
    cout << "\n============================\n";
    cout << "        💀 GAME OVER 💀     \n";
    cout << "============================\n";
    cout << "  Final Score   : " << score << "\n";
    cout << "  Level Reached : " << level << "\n";
    cout << "============================\n";
    cout << "Press '#' to continue or any other key to exit...\n";

    while (true) {
        char key = _getch();
        if (key == '#') {
            Setup();
            break;
        } else {
            exit(0);
        }
    }
}

int main() {
    Setup();

    while (true) {
        while (!gameOver) {
            Draw();
            Input();
            Logic();
            Sleep(GetSpeed());
        }

        GameOverScreen();
    }

    return 0;
}



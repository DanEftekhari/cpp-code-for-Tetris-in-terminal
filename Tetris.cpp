// terminal tetris - first full c++ game
// minimal dependencies, just iostream and some system stuff
// compile: g++ -std=c++11 tetris.cpp -o tetris
// run: ./tetris

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#endif

using namespace std;

const int WIDTH = 10;
const int HEIGHT = 20;
const int PREVIEW_SIZE = 4;

// tetromino shapes - 7 pieces
// using 4x4 grids for simplicity
int shapes[7][4][4] = {
    // I piece
    {{0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0}},
    // O piece
    {{0,0,0,0}, {0,1,1,0}, {0,1,1,0}, {0,0,0,0}},
    // T piece
    {{0,0,0,0}, {0,1,0,0}, {1,1,1,0}, {0,0,0,0}},
    // S piece
    {{0,0,0,0}, {0,1,1,0}, {1,1,0,0}, {0,0,0,0}},
    // Z piece
    {{0,0,0,0}, {1,1,0,0}, {0,1,1,0}, {0,0,0,0}},
    // J piece
    {{0,0,0,0}, {1,0,0,0}, {1,1,1,0}, {0,0,0,0}},
    // L piece
    {{0,0,0,0}, {0,0,1,0}, {1,1,1,0}, {0,0,0,0}}
};

// game board
int board[HEIGHT][WIDTH] = {0};

// current piece state
int currentShape[4][4];
int currentX = 3, currentY = 0;
int currentType = 0;
int score = 0;
bool gameOver = false;

// forward declarations
bool canPlace(int x, int y);
void newPiece();
void placePiece();
void rotate();
void clearLines();
void draw();

// non-blocking keyboard input for unix
#ifndef _WIN32
int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    ch = getchar();
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
#endif

// clear screen - cross platform
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// copy shape to current piece
void newPiece() {
    currentType = rand() % 7;
    for(int i = 0; i < 4; i++)
        for(int j = 0; j < 4; j++)
            currentShape[i][j] = shapes[currentType][i][j];
    currentX = 3;
    currentY = 0;
    
    // check if game over
    if(!canPlace(currentX, currentY)) {
        gameOver = true;
    }
}

// check if piece can be placed at position
bool canPlace(int x, int y) {
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            if(currentShape[i][j]) {
                int newX = x + j;
                int newY = y + i;
                
                if(newX < 0 || newX >= WIDTH || newY >= HEIGHT)
                    return false;
                if(newY >= 0 && board[newY][newX])
                    return false;
            }
        }
    }
    return true;
}

// place piece on board
void placePiece() {
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            if(currentShape[i][j] && currentY + i >= 0) {
                board[currentY + i][currentX + j] = currentType + 1;
            }
        }
    }
}

// rotate piece clockwise
void rotate() {
    int temp[4][4];
    for(int i = 0; i < 4; i++)
        for(int j = 0; j < 4; j++)
            temp[i][j] = currentShape[3-j][i];
    
    // check if rotation is valid
    int oldShape[4][4];
    for(int i = 0; i < 4; i++)
        for(int j = 0; j < 4; j++)
            oldShape[i][j] = currentShape[i][j];
    
    for(int i = 0; i < 4; i++)
        for(int j = 0; j < 4; j++)
            currentShape[i][j] = temp[i][j];
    
    if(!canPlace(currentX, currentY)) {
        for(int i = 0; i < 4; i++)
            for(int j = 0; j < 4; j++)
                currentShape[i][j] = oldShape[i][j];
    }
}

// check and clear full lines
void clearLines() {
    for(int i = HEIGHT - 1; i >= 0; i--) {
        bool full = true;
        for(int j = 0; j < WIDTH; j++) {
            if(board[i][j] == 0) {
                full = false;
                break;
            }
        }
        
        if(full) {
            // move everything down
            for(int k = i; k > 0; k--) {
                for(int j = 0; j < WIDTH; j++) {
                    board[k][j] = board[k-1][j];
                }
            }
            for(int j = 0; j < WIDTH; j++)
                board[0][j] = 0;
            
            score += 100;
            i++; // check same line again
        }
    }
}

// draw the game
void draw() {
    clearScreen();
    
    cout << "TETRIS - Score: " << score << "\n";
    cout << "Controls: A/D = left/right, W = rotate, S = drop\n";
    cout << "+";
    for(int i = 0; i < WIDTH; i++) cout << "-";
    cout << "+\n";
    
    for(int i = 0; i < HEIGHT; i++) {
        cout << "|";
        for(int j = 0; j < WIDTH; j++) {
            bool isPiece = false;
            
            // check if current piece is here
            for(int pi = 0; pi < 4; pi++) {
                for(int pj = 0; pj < 4; pj++) {
                    if(currentShape[pi][pj]) {
                        if(currentX + pj == j && currentY + pi == i) {
                            isPiece = true;
                        }
                    }
                }
            }
            
            if(isPiece)
                cout << "#";
            else if(board[i][j])
                cout << "#";
            else
                cout << " ";
        }
        cout << "|\n";
    }
    
    cout << "+";
    for(int i = 0; i < WIDTH; i++) cout << "-";
    cout << "+\n";
}

int main() {
    srand(time(0));
    
    cout << "Welcome to Terminal Tetris!\n";
    cout << "Press any key to start...\n";
    getch();
    
    newPiece();
    
    auto lastUpdate = chrono::steady_clock::now();
    int dropDelay = 500; // milliseconds
    bool needsRedraw = true;
    
    while(!gameOver) {
        bool moved = false;
        
        // handle input
        if(kbhit()) {
            char ch = getch();
            
            if(ch == 'a' || ch == 'A') {
                if(canPlace(currentX - 1, currentY)) {
                    currentX--;
                    moved = true;
                }
            }
            else if(ch == 'd' || ch == 'D') {
                if(canPlace(currentX + 1, currentY)) {
                    currentX++;
                    moved = true;
                }
            }
            else if(ch == 'w' || ch == 'W') {
                rotate();
                moved = true;
            }
            else if(ch == 's' || ch == 'S') {
                while(canPlace(currentX, currentY + 1))
                    currentY++;
                moved = true;
            }
            else if(ch == 'q' || ch == 'Q') {
                break;
            }
        }
        
        // auto drop
        auto now = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::milliseconds>(now - lastUpdate).count();
        
        if(elapsed >= dropDelay) {
            if(canPlace(currentX, currentY + 1)) {
                currentY++;
                moved = true;
            } else {
                placePiece();
                clearLines();
                newPiece();
                moved = true;
            }
            lastUpdate = now;
        }
        
        // only redraw if something changed
        if(moved || needsRedraw) {
            draw();
            needsRedraw = false;
        }
        
        this_thread::sleep_for(chrono::milliseconds(50));
    }
    
    clearScreen();
    cout << "\n=== GAME OVER ===\n";
    cout << "Final Score: " << score << "\n\n";
    
    return 0;
}
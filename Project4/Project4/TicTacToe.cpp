#include <iostream>
#include <cstdlib>  
#include <ctime>    
#include "TicTacToe.h"
using namespace std;

MyList<MyList<char>> buildBoard() {
    MyList<MyList<char>> board;

    for (int i = 0; i < 3; i++) {
        MyList<char> row;
        for (int j = 0; j < 3; j++) {
            row.push_back(' ');
        }
        board.push_back(row);
    }
    return board;
}

// ---------- Get cell ----------
Node<char>* getCell(MyList<MyList<char>>& board, int row, int col) {
    Node<MyList<char>>* rowIt = board.begin();
    for (int i = 0; i < row; i++) {
        if (rowIt) 
            rowIt = rowIt->next;
    }

    if (!rowIt || !rowIt->data.begin()) 
        return nullptr;

    Node<char>* colIt = rowIt->data.begin();
    for (int j = 0; j < col; j++) {
        if (colIt) 
            colIt = colIt->next;
    }

    return colIt;
}

 //---------- Display board ----------
void displayBoard(MyList<MyList<char>>& board) {
    for (Node<MyList<char>>* rowIt = board.begin(); rowIt != nullptr; rowIt = rowIt->next)
    {
        for (Node<char>* colIt = rowIt->data.begin(); colIt != nullptr; colIt = colIt->next)
        {
            cout << colIt->data;
            if (colIt->next) cout << " | ";
        }
        cout << endl;
        if (rowIt->next) cout << "--+---+--\n";
    }
    cout << endl;
}

// ---------- Make move ----------
bool makeMove(MyList<MyList<char>>& board, int row, int col, char player) {
    if (row < 0 || row >= 3 || col < 0 || col >= 3)
        return false;

    Node<char>* cell = getCell(board, row, col);
    if (!cell || cell->data != ' ')
        return false;
    cell->data = player;
    return true;
}

// ---------- Check win ----------
bool checkWin(MyList<MyList<char>>& b, char p) {
    return
        (getCell(b, 0, 0)->data == p && getCell(b, 0, 1)->data == p && getCell(b, 0, 2)->data == p) ||
        (getCell(b, 1, 0)->data == p && getCell(b, 1, 1)->data == p && getCell(b, 1, 2)->data == p) ||
        (getCell(b, 2, 0)->data == p && getCell(b, 2, 1)->data == p && getCell(b, 2, 2)->data == p) ||
        (getCell(b, 0, 0)->data == p && getCell(b, 1, 0)->data == p && getCell(b, 2, 0)->data == p) ||
        (getCell(b, 0, 1)->data == p && getCell(b, 1, 1)->data == p && getCell(b, 2, 1)->data == p) ||
        (getCell(b, 0, 2)->data == p && getCell(b, 1, 2)->data == p && getCell(b, 2, 2)->data == p) ||
        (getCell(b, 0, 0)->data == p && getCell(b, 1, 1)->data == p && getCell(b, 2, 2)->data == p) ||
        (getCell(b, 0, 2)->data == p && getCell(b, 1, 1)->data == p && getCell(b, 2, 0)->data == p);
}

// ---------- Check draw ----------
bool checkDraw(MyList<MyList<char>>& b) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (getCell(b, i, j)->data == ' ')
                return false;
    return true;
}

// player vs computer 
bool isValidMove(MyList<MyList<char>>& board, int row, int col) {
    if (row < 0 || row >= 3 || col < 0 || col >= 3)
        return false;

    Node<char>* cell = getCell(board, row, col);
    return (cell && cell->data == ' ');
}

// Smart computer move 
void makeComputerMove(MyList<MyList<char>>& board) {
    // Initialize random seed once
    static bool seeded = false;
    if (!seeded) {
        srand(time(0));
        seeded = true;
    }

    int size = 3;
    int row = -1, col = -1;

    // 1. First, check if computer can win (check for two O's in a row)
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (isValidMove(board, i, j)) {
                // Temporarily place O
                Node<char>* cell = getCell(board, i, j);
                char original = cell->data;
                cell->data = 'O';

                if (checkWin(board, 'O')) {
                    // Found winning move, keep it
                    row = i;
                    col = j;
                    return;
                }

                // Remove the temporary move
                cell->data = original;
            }
        }
    }

    // 2. If no winning move, check if human can win and block (check for two X's in a row)
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (isValidMove(board, i, j)) {
                // Temporarily place X to see if human would win
                Node<char>* cell = getCell(board, i, j);
                char original = cell->data;
                cell->data = 'X';

                if (checkWin(board, 'X')) {
                    // Human would win here, so block it
                    row = i;
                    col = j;
                    cell->data = 'O'; // Place O to block
                    return;
                }

                // Remove the temporary move
                cell->data = original;
            }
        }
    }

    // 3. If no winning or blocking move, try to take center if available
    if (isValidMove(board, 1, 1)) {
        Node<char>* cell = getCell(board, 1, 1);
        cell->data = 'O';
        return;
    }

    // 4. Try to take corners if available
    int corners[4][2] = { {0, 0}, {0, 2}, {2, 0}, {2, 2} };
    for (int i = 0; i < 4; i++) {
        int r = corners[i][0];
        int c = corners[i][1];
        if (isValidMove(board, r, c)) {
            Node<char>* cell = getCell(board, r, c);
            cell->data = 'O';
            return;
        }
    }

    // 5. Otherwise, make a random move
    bool moveMade = false;

    // Try up to 100 times to find an empty cell
    for (int attempts = 0; attempts < 100 && !moveMade; attempts++) {
        row = rand() % size;
        col = rand() % size;

        if (isValidMove(board, row, col)) {
            Node<char>* cell = getCell(board, row, col);
            cell->data = 'O';
            moveMade = true;
        }
    }

    // 6. If random didn't work, find first available spot
    if (!moveMade) {
        for (row = 0; row < size && !moveMade; row++) {
            for (col = 0; col < size && !moveMade; col++) {
                if (isValidMove(board, row, col)) {
                    Node<char>* cell = getCell(board, row, col);
                    cell->data = 'O';
                    moveMade = true;
                }
            }
        }
    }
}
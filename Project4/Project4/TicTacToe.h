#ifndef TICTACTOE_H
#define TICTACTOE_H
#include "MyList.h"

MyList<MyList<char>> buildBoard();

Node<char>* getCell(MyList<MyList<char>>& board, int row, int col);

void displayBoard(MyList<MyList<char>>& board);
bool makeMove(MyList<MyList<char>>& board, int row, int col, char player);
bool checkWin(MyList<MyList<char>>& board, char player);
bool checkDraw(MyList<MyList<char>>& board);
bool isValidMove(MyList<MyList<char>>& board, int row, int col);
void makeComputerMove(MyList<MyList<char>>& board);

#endif
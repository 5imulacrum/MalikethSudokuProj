//
// Created by Keshav Bhandari on 2/7/24.
//
/*
This file holds functions that interact with sudoku boards as 9x9 arrays. 
These functions are the ones covered in Keshav Bhandari's CS2308 summer 2024 class.
*/
#include "../include/sudoku.h"
#include <iostream>
using namespace std;

void printBoard(int** BOARD, int r, int c, int k)
{
/*
Takes a sudoku Board, and a row, column, and key of a specific spot.
Outputs to console a stylized sudoku board with the location of r, c 
coloured based on the validity of the key.

Loops through the board and outputs to console each piece. Between each 
3x3 box, a vertical bar or line of periods are inputed between the numbers.
isValid is used to check the validity of the key to change the color.
*/
    if(BOARD[r][c]>0) k = 0;
    
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            string board_piece;
            if (BOARD[i][j] == 0) board_piece = "\x1B[93m-\x1B[0m"; // Yellow
            else board_piece = to_string(BOARD[i][j]); // White
            if ((i == r && j == c) && k != 0)
            {
                if (isValid(BOARD, r, c, k))
                    board_piece = "\x1B[32m" + to_string(k) + "\x1B[0m"; // Green
                else
                    board_piece = "\x1B[31m" + to_string(k) + "\x1B[0m"; // Red
            }
            cout << board_piece;
            if (j == 2 || j == 5) cout << " | ";
            else cout << " ";
        }
        if (i == 2 || i == 5)
        {
            cout << endl;
            for (int l = 0; l < 21; l++) cout << ".";
        }
        cout << endl;
    }
}

bool isValid(int** BOARD, int r, int c, int k)
{
/*
Takes a sudoku board, row, column, and key. Returns a bool based on the validity of
the key at the row & coloumn.

Checks each row, coloumn, and 3x3 box for a copy of key. Returns false if a copy is found
Returns true if the key is unique.
*/
    for (int i = 0; i < 9; i++)
    {
        if (k == BOARD[r][i] || k == BOARD[i][c])
            return false;
    }

    for (int i = 3 * (r / 3); i < 3 * (r / 3) + 3; i++)
    {
        for (int j = 3 * (c / 3); j < 3 * (c / 3) + 3; j++)
        {
            if (k == BOARD[i][j])
                return false;
        }
    }
    return true;
}

bool solveBoard(int** BOARD, int r, int c){
/*
Takes a sudoku board, and a row and coloumn to start at. Attempts to solve
the sudoku board. Returns a bool based on if the board is solved. If solved, 
the board will be completed with the correct numbers.

The function is used recursivly by starting at r, c and checking every value 1-9
using isValid, then once a unique value is found, calls itself to check the next
spot on the board. If no possible unique value exsists at a location, the 
function returns false.

This function can create biased solved boards since it always checks the numbers 
incrementally starting at 1.
*/
    if(r == 9)
        return true;
    else if(c == 9)
        return solveBoard(BOARD, r+1, 0);
    else if(BOARD[r][c] != 0)
        return solveBoard(BOARD, r, c+1);
    else{
        for(int k=1; k<10; k++){
            if(isValid(BOARD, r, c, k)){
                BOARD[r][c] = k;
                if(solveBoard(BOARD, r, c+1))
                    return true;
                else
                    BOARD[r][c] = 0;
            }
        }
        return false;
    }
}
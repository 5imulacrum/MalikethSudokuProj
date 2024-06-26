//
// Created by Keshav Bhandari on 2/7/24.
//
/*Header file contains functions in sudoku.cpp. Functions interact with sudoku arrays*/

#ifndef SUDOKUPROJECT_SUDOKU_H
#define SUDOKUPROJECT_SUDOKU_H

/*
Outputs the BOARD to console. Visually changes BOARD at r,c to k

@param BOARD 9x9 Array of a Sudoku Board 
@param r The row of k
@param c The column of k
@param k A number 1-9 key to check at r,c
*/
void printBoard(int**, int, int, int);

/*
Returns true/false based on if the key at the row and column is valid.
Checks using sudoku rules.

@param BOARD 9x9 Array of a Sudoku Board 
@param r The row of k
@param c The column of k
@param k A number 1-9 key to check at r,c
*/
bool isValid(int**, int, int, int);

/*
Returns true/false based on if the BOARD can be solved. If solvable, the 
board will be filled. If not solvable, the board will stay unfilled.

@param BOARD 9x9 Array of a Sudoku Board 
@param r Row to start at
@param c Column to start at
*/
bool solveBoard(int**, int, int);

/*Not included in sudoku.cpp ?*/
int** generateBoard();


#endif //SUDOKUPROJECT_SUDOKU_H

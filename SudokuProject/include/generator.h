/*Summary:
 * This file includes function prototypes for functions used in generator.cpp
 * 
 * These functions assist in generating a new sudoku puzzle in generateBoard()
 */
//
// Created by Keshav Bhandari on 2/8/24.
//

#ifndef SUDOKUPROJECT_GENERATOR_H
#define SUDOKUPROJECT_GENERATOR_H
void swapVals(int vals[], int index0, int index1);

void shuffle(int vals[], const int size);

void randomizeArr(int vals[], const int size);

int** makeEmptyBoard();

int** getCopy(int** board);

int** hiddenBoard(int** board, int remove = 55);

int** getRandBoard();

int** getDiagonals();

int** generateBoard();
#endif //SUDOKUPROJECT_GENERATOR_H

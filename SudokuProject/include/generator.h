//
// Created by Keshav Bhandari on 2/8/24.
//
#ifndef SUDOKUPROJECT_GENERATOR_H
#define SUDOKUPROJECT_GENERATOR_H

int randomInt(int, int); //Takes 2 ints. Returns an int between those 2 inclusivly

bool randomSolveBoard(int**, int, int); //Takes sudoku board, row, and column. Solves board starting there and returns bool of success

int** generateBoard();  //Returns a 9x9 solvable sudoku board with ~50% spots missing

#endif //SUDOKUPROJECT_GENERATOR_H

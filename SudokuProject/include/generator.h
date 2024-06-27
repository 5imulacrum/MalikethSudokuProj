/*Summary:
 * Header file declaration fo rsource generator.cpp
 * Available functions:
 * generateBoard() : Generates random sudoku board, as of now it is generating static board
 */
//
// Created by Keshav Bhandari on 2/8/24.
//
/*
This file contains function prototypes for functions in generator.cpp.
These functions are used to generate a sudoku board.
*/
#ifndef SUDOKUPROJECT_GENERATOR_H
#define SUDOKUPROJECT_GENERATOR_H

int randomInt(int, int); //Takes 2 ints. Returns an int between those 2 inclusivly

int** generateBoard();  //Returns a 9x9 solvable sudoku board with ~50% spots missing

#endif //SUDOKUPROJECT_GENERATOR_H

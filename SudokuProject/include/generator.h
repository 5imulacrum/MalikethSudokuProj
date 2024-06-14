//
// Created by Keshav Bhandari on 2/8/24.
//
#ifndef SUDOKUPROJECT_GENERATOR_H
#define SUDOKUPROJECT_GENERATOR_H

int randomInt(int, int); //Takes 2 ints. Returns an int between those 2 inclusivly

int** generateBoard();  //Returns a 9x9 solvable sudoku board with ~50% spots missing

#endif //SUDOKUPROJECT_GENERATOR_H

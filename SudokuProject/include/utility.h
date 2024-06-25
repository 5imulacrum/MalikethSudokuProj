//
// Created by Keshav Bhandari on 2/8/24.
//
/*
The function prototypes in this file are for functions in utility.cpp.
These functions are used in main to execute the sudoku program.
*/
#ifndef SUDOKUPROJECT_UTILITY_H
#define SUDOKUPROJECT_UTILITY_H
#include <iostream>
using namespace std;
/*
Generates a file name based on parameters: [destination][index][prefix]

@param index The number to be added in front of the prefix. Highest allowed: 9,999
@param destination A string that precedes the index and prefix.
@param prefix The name added after the index.
*/
string getFileName(int, const string &, const string &);

/*
Creates num_puzzles amount of sudoku boards using generateBoard(). Saves them all
to destination folder with a number and prefix as their name.

@param num_puzzles The amount of puzzles to create. Max amount: 10,000
@param destination Name of the destination folder to be filled with incomplete sudokus.
@param prefix String used for the file names of all saved puzzles
*/
void createAndSaveNPuzzles(const int&, const string&, const string&);

/*
Function attempts to solve all sudokus in source folder. Saves all completed sudokus to
destination folder. Information about number of puzzles is output to console.

@param num_puzzles The expected amount of puzzles. Max amount: 10,000
@param source Name of the source folder filled with incomplete sudokus.
@param destination Name of the destination folder to be filled with complete sudokus.
@param prefix String used for the file names of all saved puzzles
*/
void solveAndSaveNPuzzles(const int &, const string&, const string&, const string&);

#endif //SUDOKUPROJECT_UTILITY_H

//
// Created by Keshav Bhandari on 2/7/24.
//
/*
This file contains functions prototypes for functions in sudokuio.cpp.
Most functions here deal with files and file I/O of sudokus.
*/
#ifndef SUDOKUPROJECT_SUDOKUIO_H
#define SUDOKUPROJECT_SUDOKUIO_H
#include<vector>
using namespace std;

void createFolder(const std::string&); //Creates folder based on the input string.

void initDataFolder(); //Creates folders for storing sudoku puzzles.

void boardToString(int**, string&); //Takes a board and a string. Writes the board to the string.

bool writeSudokuToFile(int**, const string&); //Takes a board and a file name. Writes the board to the file. Returns true/false based on success

void replaceCharacter(string&, char, char); //Replaces instances of oldChar with newChar in string.

void extractNumbers(const string&, vector<int>&); //Takes string and vector of ints. Extacts numbers 0-9 from string and appends them to vector.

void fillBoard(const vector<int>&, int**); //Takes vector of ints and sudoku board. Assigns numbers in vector to board row by row.

int** readSudokuFromFile(const string&); //Takes a file name. Returns a sudoku board read in from the file.

bool checkIfSolutionIsValid(int**); //Takes a sudoku board. Checks all positions and returns true/false based on sudoku validity.

vector<string> getAllSudokuInFolder(const string&); //Takes a folder path. Returns vector of strings of all files in folder.

#endif //SUDOKUPROJECT_SUDOKUIO_H

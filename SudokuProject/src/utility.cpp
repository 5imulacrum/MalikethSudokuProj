//
// Created by Keshav Bhandari on 2/8/24.
//
/*
This file includes functions used in main to execute the sudoku program. They generate 
and save, and solve and save sudoku puzzles.
*/
#include <iostream>
#include <string>
#include <vector>
#include "../include/generator.h"
#include "../include/sudokuio.h"
#include "../include/sudoku.h"
#include "../include/utility.h"
using namespace std;


string getFileName(int index, const string &destination, const string &prefix){
/* 
Returns a file name using the parameters.
Example: "data/solutions/0001PUZZLE" using parameters: 
"destination:[data/solutions/] index:[0001] prefix:[PUZZLE]"

The index can not be larger than 4 digits. Will create an error if index is >=10,000.
*/
    string index_str = to_string(index);
    string index_fill = string(4 - index_str.length(), '0');
    string filename = destination + index_fill + index_str + prefix + ".txt";
    return filename;
}

void createAndSaveNPuzzles(const int& num_puzzles, const string& destination, const string& prefix){
/*
Generates num_puzzles amount of puzzles using generateBoard(). Saves each one to the destination folder
using the number of the individual puzzle added to prefix. For example "0001PUZZLE, 0002PUZZLE"

Relies on generateBoard() to generate solvable puzzles. Outputs to console whether each file was successful 
or not, and at the end, outputs the total number of files written out of the total expected.

num_puzzles can not be larger than 10,000 due to code in getFileName().
*/
    int total_success = 0;
    for(int i=0; i < num_puzzles; i++){
        int** BOARD = generateBoard();
        string filename = getFileName(i, destination, prefix);
        if(writeSudokuToFile(BOARD, filename)){
            total_success++;
            cout << "Successfully written(" << filename << ") "<< total_success << "of " << num_puzzles << endl;
        }else{
            cout << "!! Failed to write(" << filename << ") "<< total_success << "of " << num_puzzles << endl;
        }
    }
    cout << total_success << " files written out of " << num_puzzles <<endl;
}

void solveAndSaveNPuzzles(const int &num_puzzles, const string& source, const string& destination, const string& prefix){
/*
Finds and saves all the sudoku txt files in the source folder. Each puzzle is solved using solveBoard, and if a solution is 
found, the solved puzzle is saved to the destination folder using the prefix and index as the file name.
The expected amount of puzzles found: num_puzzles, is compared to what is actually found. This information is output to console.

num_puzzles can not be larger than 10,000 due to code in getFileName().
*/
    int total_success_solve = 0;
    int total_success_write = 0;
    vector<string> path_to_sudokus = getAllSudokuInFolder(source);

    cout << "Number of loaded puzzles:" << path_to_sudokus.size() << "/" << num_puzzles << endl;
    for(int i = 0; i < path_to_sudokus.size(); i++){
        int** sudoku = readSudokuFromFile(path_to_sudokus[i]);
        if(solveBoard(sudoku, 0, 0)){
            if(checkIfSolutionIsValid(sudoku)){
                total_success_solve++;
                string filename = getFileName(i, destination, prefix);
                cout << "Puzzle Solved(over available): " << total_success_solve << "/" << path_to_sudokus.size() << " | ";
                cout << "Puzzle Solved(over total): " << total_success_solve << "/" << num_puzzles << endl;
                if(writeSudokuToFile(sudoku, filename)){
                    total_success_write++;
                }
                cout << "Puzzle Solved Written(over available): " << total_success_write << "/" << path_to_sudokus.size() << " | ";
                cout << "Puzzle Solved Written(over total): " << total_success_write << "/" << num_puzzles << endl;
            }
        }
    }
}

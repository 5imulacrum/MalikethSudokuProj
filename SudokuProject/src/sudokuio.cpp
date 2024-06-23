//
// Created by Keshav Bhandari on 2/7/24.
//
/*
This file contains functions definitions used to transfer and stylize sudokus 
to /data/ from a sudoku board variable (9x9 array), and to transfer and 
destylize sudokus stored in /data/ to a sudoku board variable (9x9 array).
*/
#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <regex>
#include "../include/sudokuio.h"
#include "../include/sudoku.h"

using namespace std;
void createFolder(const std::string& folderPath) {
/*
Takes a folder path and generates a folder with that name/location.

Outputs to console whether the folder was created, failed to create, or
already exsisted.
*/
    if (!filesystem::exists(folderPath)) {
        if (filesystem::create_directory(folderPath)) {
            std::cout << "Folder created successfully: " << folderPath << std::endl;
        } else {
            std::cerr << "Failed to create folder: " << folderPath << std::endl;
        }
    } else {
        std::cout << "Folder already exists: " << folderPath << std::endl;
    }
}

void initDataFolder(){
/*
Creates folders for sudoku puzzles to be stored in
*/
    createFolder("data/");
    createFolder("data/puzzles/");
    createFolder("data/solutions/");
}

void boardToString(int** BOARD, string &content){
/*
Takes a sudoku board (9x9 array) and a string of content. Appends the 
stylized board to the content string.

The board is stringified and stylized similar to printBoard. Stylized for
easier human reading. Used in writeSudokuToFile() to write a board to txt file.
*/
    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            string board_piece;

            if (BOARD[i][j] == 0) content += "-";
            else content += to_string(BOARD[i][j]);

            if (j == 2 || j == 5)  content += " | ";
            else content += " ";
        }
        if (i == 2 || i == 5)
        {
            content += "\n";
            for (int l = 0; l < 21; l++) content += ".";
        }
        content += "\n";
    }
}
bool writeSudokuToFile(int** BOARD, const string& filename) {
/*
Takes a sudoku board (9x9 array) and a file to write the board to. Returns
a true/false based on the success of writing the board to the file.
*/
    string content;
    boardToString(BOARD, content);
    ofstream outFile(filename); // Open file for writing
    if (outFile.is_open()) {
        outFile << content; // Write content to file
        outFile.close(); // Close the file
        cout << "Content has been written to the file: " << filename << endl;
        return true;
    } else {
        cerr << "Unable to open file: " << filename << endl;
        return false;
    }
}

void replaceCharacter(std::string& str, char oldChar, char newChar) {
/*
Takes a string, a char character to be replaced: oldChar, and a char character
to do the replacing: newChar. Changes all oldChar to newChar in the string.

Used in readSudokuFromFile() to destylize the board by changing the '-' back to 0
*/
    for (char &ch: str) {
        if (ch == oldChar) {
            ch = newChar;
        }
    }
}

void extractNumbers(const string& input, vector<int>& numbers) {
/*
Takes a string and vector of ints. Takes all numbers 0-9 from the string
and appends them to the vector of ints.

Used in readSudokuFromFile() to take the string of a sudoku board and generate
a list of all the numbers in the board in order (row 0 + row 1 + etc).
*/
    regex regex("\\d+");

    auto iterator = sregex_iterator(input.begin(), input.end(), regex);
    auto end = sregex_iterator();

    for (; iterator != end; ++iterator) {
        numbers.push_back(stoi(iterator->str()));
    }
}

void fillBoard(const vector<int>& numbers, int **BOARD){
/*
Takes a vector of ints, and a sudoku board (9x9 array). Fills in the board with the
numbers in the vector.

Used in readSudokuFromFile() to recreate a sudoku board from a sudoku in file.
*/
    for(int i = 0; i < 9; i++) {
        BOARD[i] = new int[9];
        for(int j = 0; j < 9; j++){
            BOARD[i][j] = numbers[i * 9 + j];
        }
    }
}

int** readSudokuFromFile(const string& filename){
/*
Takes a filename that contains a sudoku. Returns the sudoku board (9x9 array) in that file.

Reads in all the information in the file. Then uses 3 functions to destylize and recreate 
the sudoku board using the files information.
*/
    int** BOARD = new int*[9];
    vector<int> numbers;
    string sudoku;

    ifstream file(filename);
    sudoku = string(istreambuf_iterator<char>(file), istreambuf_iterator<char>());

    replaceCharacter(sudoku, '-', '0');
    extractNumbers(sudoku, numbers);
    fillBoard(numbers, BOARD);
    return BOARD;
}

bool checkIfSolutionIsValid(int** BOARD){
/*
Takes in a filled sudoku board (9x9 array). Returns a bool based on the validity of all 
the positions.

Uses isValid to check the validity of each position. Prints to console whether the test
failed or passed, then returns the true/false.
*/
    for(int r = 0; r < 9; r++) {
        for(int c = 0; c < 9; c++) {
            int k = BOARD[r][c];
            BOARD[r][c] = 0;
            if(!isValid(BOARD, r, c, k)){
                BOARD[r][c] = k;
                cout << "!!!!!!!!!!!!!!!! TEST FAILED !!!!!!!!!!!!!!!!" << endl;
                return false;
            }
            BOARD[r][c] = k;
        }
    }
    cout << "--------------- TEST PASSED ---------------" << endl;
    return true;
}

vector<string> getAllSudokuInFolder(const string& folderPath){
/*
Takes a folder path. Returns a vector of strings of all the file names in the folder.

Only looks for regular files. Prints to console the name and index of each
file name in the final vector of strings.
*/
    vector<std::string> sudokus;
    for (const auto& entry : filesystem::directory_iterator(folderPath)) {
        if (filesystem::is_regular_file(entry)) {
            sudokus.push_back(entry.path().string());
        }
    }
    cout << sudokus.size() << " Sudoku Puzzle found @ " << folderPath << endl;
    cout << setfill('-') << setw(55)<< "" << setfill(' ') <<endl;
    cout << setw(5) << "Index" << setw(50) << "File Name" << endl;
    cout << setfill('-') << setw(55)<< "" << setfill(' ') <<endl;
    for(int i = 0; i < sudokus.size(); i++)
        cout << setw(5) << i << setw(50) << sudokus[i] << endl;
    cout << setfill('-') << setw(55)<< "" << setfill(' ') <<endl;
    return sudokus;
}

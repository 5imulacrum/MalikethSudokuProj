//
// Created by Keshav Bhandari on 2/8/24.
//
/*
This file focuses on functions that generate or assist in generating a 
new unsolved sudoku board (a 9x9 array with ~50% of spots empty). 
*/
#include "../include/sudoku.h"
#include "../include/generator.h"
#include <random>
#include <algorithm>

using namespace std;

int randomInt(int min, int max) {
/*
Returns a random uniformly distributed int between [min and max] inclusive. 

Random numbers are generated using Marsenne Twister prng seeding with random device.

Multithreading might cause duplication. Depends on how the machine gets random_device.
*/
    static random_device rd;
    static mt19937 mt(rd());

    uniform_int_distribution<int> uid(min, max);
    return uid(mt);
}

int** generateBoard(){
/*
Returns a 9x9 sudoku board (a 9x9 array).

Generates empty board, then 'seeds' it by randomly filling 3 diagonal 3x3 squares. Then fully solves it
with solveBoard. After it is fully solved, every space on the board has a 50% chance to be set to empty.

Should generate a unique board (at least 17 spots filled) nearly all the time. <17 spots will happen
roughly 1 in 100,000,000 times.
*/
    // Following initialization is important
    int** BOARD = new int*[9];
    for(int i = 0; i < 9; i++){
        BOARD[i] = new int[9] {0, 0, 0, 0, 0, 0, 0, 0, 0};
    }//Initialization ends here

    //Seeds board diagonally
    for(int k = 0; k < 3; k++){
        vector<int> vec = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        random_shuffle(vec.begin(), vec.end());
        int index = 0;
        for(int i = k*3; i < (k*3 + 3); i++){
            for(int j = k*3; j < (k*3 + 3); j++){
                BOARD[i][j] = vec[index];
                index++;
            }
        }
    }

    //Fills entire board
    solveBoard(BOARD, 0, 0);

    //Loops through all positions and set a position to 0 with 50% chance
    for(int r = 0; r < 9; r++){
        for(int c = 0; c < 9; c++){
            if(randomInt(0, 1) == 0) BOARD[r][c] = 0;
        }
    }
    return BOARD;
}
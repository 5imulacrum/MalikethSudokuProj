//
// Created by Keshav Bhandari on 2/8/24.
//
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

bool randomSolveBoard(int** BOARD, int r = 0, int c = 0){
/*
Modifies the BOARD input with correct sudoku answers starting at row = r and column = c.
Returns true if board is solved. Returns false if board isn't possible to be solved.

Similar to sudoku.cpp solveBoard. Takes a 2d sudoku board and finds valid numbers for 
all spaces starting at r,c. Uses random arraingment of 1-9 to solve each spot to minimize bias.
*/
    if(r == 9)
        return true;
    else if(c == 9)
        return randomSolveBoard(BOARD, r+1, 0);
    else if(BOARD[r][c] != 0)
        return randomSolveBoard(BOARD, r, c+1);
    else{
        vector<int> k = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        random_shuffle(k.begin(), k.end());
        for(int i = 0; i < 9; i++){
            if(isValid(BOARD, r, c, k[i])){
                BOARD[r][c] = k[i];
                if(randomSolveBoard(BOARD, r, c+1))
                    return true;
                else
                    BOARD[r][c] = 0;
            }
        }
        return false;
    }
}

int** generateBoard(){
/*
Returns a 9x9 sudoku board (a 9x9 array).

Generates empty board, then fills it in randomly using randomSolveBoard. After it is fully solved,
every space on the board has a 50% chance to be set to empty.

Should generate a unique board (at least 17 spots filled) nearly all the time. <17 spots will happen
roughly 1 in 100,000,000 times.
*/
    // Following initialization is important
    int** BOARD = new int*[9];
    for(int i = 0; i < 9; i++){
        BOARD[i] = new int[9] {0, 0, 0, 0, 0, 0, 0, 0, 0};
    }//Initialization ends here

    //Fill in the board and if (somehow!?) the board is unsolvable, generate another
    if(!randomSolveBoard(BOARD)) {
        return generateBoard();
    }

    //Loops through all positions and destory a position with 50% chance
    for(int r = 0; r < 9; r++){
        for(int c = 0; c < 9; c++){
            if(randomInt(0, 1) == 0) BOARD[r][c] = 0;
        }
    }
    return BOARD;
}
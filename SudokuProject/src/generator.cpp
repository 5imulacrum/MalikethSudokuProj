/*This file includes functions involved in generating a new sudoku puzzle.*/
#include <random>
#include "../include/sudoku.h"

/* This function is used to swap values in the vals[] array using the
 * two given indices.
 */
void swapVals(int vals[], int index0, int index1)
{
    int temp = vals[index0];
    vals[index0] = vals[index1];
    vals[index1] = temp;
}

/* The shuffle(int[], const int) function swaps the values at indices at random.
 * (For each index that exists).
 */
void shuffle(int vals[], const int size)
{
    for (int i = 0; i < size; i++)
    {
        swapVals(vals, (rand() % size), (rand() % size));
    }
}

/* This function sets the vals[] array to a random set of numbers i through
 * size.
 * The shuffle(int[], int) function is what makes the randomization.
 */
void randomizeArr(int vals[], const int size)
{
    for (int i = 1; i <= size; i++)
    {
        vals[i - 1] = i;
    }
    shuffle(vals, size);
}

/* The makeEmptyBoard() function creates a new board filled with zeros.
 * (An empty board);
 */
int** makeEmptyBoard()
{
    int** board = new int*[9];
    for (int i = 0; i < 9; i++)
    {
        board[i] = new int[9] {0, 0, 0, 0, 0, 0, 0, 0, 0};
    }

    return board;
}

/* The getCopy(int** board) function creates a copy of the board that is
 * passed into it.
 *
 * @return - Returns a copied board.
 */
int** getCopy(int** board)
{
    int** newBoard = makeEmptyBoard();
    for (int rows = 0; rows < 9; rows++)
    {
        for (int cols = 0; cols < 9; cols++)
        {
            newBoard[rows][cols] = board[rows][cols];
        }
    }
    return newBoard;
}

/* The hiddenBoard() function hides values on a copy of the board.
 * The copied board is returned with some values hidden.
 *
 * @return - Returns a playable board.
 */
int** hiddenBoard(int** board, int remove = 55)
{
    const int NUM_OF_BOXES_IN_BOARD = 81;
    int numIndex[NUM_OF_BOXES_IN_BOARD];
    randomizeArr(numIndex, NUM_OF_BOXES_IN_BOARD);

    int rows, cols;

    int** playableBoard = getCopy(board);

    for (int i = 0; i < NUM_OF_BOXES_IN_BOARD && i < remove; i++)
    {
        int index = numIndex[i] - 1;
        //(This determines which row and column to remove from).
        rows = index / 9;
        cols = index % 9;

        playableBoard[rows][cols] = 0;
    }
    return playableBoard;
}

/* The getRandBoard() function returns a full Sudoku board that
 * has been filled with random values.
 */
int** getRandBoard()
{
    int** board = makeEmptyBoard();
    int values[9];

    for (int rows = 0; rows < 9; rows++)
    {
        randomizeArr(values, 9);
        for (int i = 0; i < 9; i++)
        {
            if (isValid(board, rows, rows, values[i]))
            {
                board[rows][rows] = values[i];
                break;
            }
        }
    }

    for(int rows = 0; rows < 9; rows++)
    {
        randomizeArr(values, 9);
        for (int i = 0; i < 9; i++)
        {
            if (isValid(board, rows, 8 - rows, values[i]))
            {
                board[rows][8 - rows] = values[i];
                break;
            }
        }
    }
    solveBoard(board, 0, 0);

    return board;
}

/* The getDiagonals function fills in the diagonal boxes with
 * random values and sets them on the board.
 */
int** getDiagonals()
{
    int** board = makeEmptyBoard();
    int values[9];

    //One.
    randomizeArr(values, 9);
    for(int i = 0; i < 9; i++)
    {
        int rows = i / 3;
        int cols = i % 3;

        board[rows][cols] = values[i];
    }

    //Two.
    randomizeArr(values, 9);
    for(int i = 0; i < 9; i++)
    {
        int rows = i / 3 + 3;
        int cols = i % 3 + 3;

        board[rows][cols] = values[i];
    }

    //Three.
    randomizeArr(values, 9);
    for(int i = 0; i < 9; i++)
    {
        int rows = (i / 3) + 6;
        int cols = (i % 3) + 6;

        board[rows][cols] = values[i];
    }
    solveBoard(board, 0, 0);

    return board;
}

/*
 * Revised generateBoard() function.
 * This function creates a random Sudoku board, and then erases multiple values
 * to make a board that can be played.
 *
 * @return - int** playableBoard[9][9].
 */
int** generateBoard()
{
    int** board = getDiagonals();
    int** playableBoard = hiddenBoard(board);

    return playableBoard;
}

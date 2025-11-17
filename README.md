# Tic-Tac-Toe (Generalized N-in-a-Row)

Command-line game supporting arbitrary board size and custom win length. Two players alternate placing marks until one forms a consecutive sequence or the grid fills.

## Features

* Custom board dimensions
* Custom required chain length
* Input validation for moves
* Detection of wins in rows, columns, and both diagonal directions
* Tie detection when the board is full

## Build

`g++ -std=c++20 main.cpp -o tictactoe`

## Run

`./tictactoe`

## Usage

The program asks for:

* Number of rows
* Number of columns
* Length of the winning chain

Players enter coordinates in 1-based indexing. Invalid moves trigger a repeat of the input step.

## Structure

* `Board` handles grid creation
* `Player` handles move placement
* Checking functions evaluate all win conditions
* Main loop prints the board and alternates turns

## Limitations

* No input sanitization beyond numeric checks
* No replay or menu system
* Console-only rendering

## License

MIT

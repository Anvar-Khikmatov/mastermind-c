# Mastermind Game in C

A terminal-based implementation of the classic code-breaking game, Mastermind, written entirely in C.

## Overview

The goal of the game is to guess a secret 4-digit code, where each digit is unique and between 0 and 8. Each round, the game provides feedback on how many digits are correct and in the right position (well-placed pieces) and how many are correct but in the wrong position (misplaced pieces).

## Features

Customizable Gameplay: Set your own secret code and number of attempts via command-line arguments.

Input Validation: Robust checking for valid, unique digits.

Dynamic Memory Handling: Implements custom input reading with malloc and realloc.

Command-Line Interface: Clean, interactive terminal interface.

## Usage

Run the executable with optional arguments:

bash
#### Default mode: random code, 10 attempts
./mastermind

#### Set a custom secret code
./mastermind -c 1234

#### Set a custom number of attempts
./mastermind -t 5

#### Set both a custom code and attempts (order doesn't matter)
./mastermind -c 4567 -t 15
./mastermind -t 15 -c 4567

## Technical Details

* This project demonstrates core C programming concepts, including:

* Dynamic memory allocation (malloc, realloc, free)

* String manipulation and validation

* Recursive function calls

* Command-line argument parsing

* Header file structure and modular code design

## License
This project is open source and available under the [MIT License](LICENSE).
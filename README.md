Twixt

***************

This project is a CLI implementation of the game of Twixt.  
The code was written and tested on Windows, and thusly may cause some unexpected behaviours on Linux systems. 
It is requested that the difference be accounted for.

Project Structure
_________________

include/
    Board.h
    Win.h

src/
    main.c
    Board.c
    Win.c

Makefile
README

Compiling guide
________

Running the makefile in the root directory:

	make

Will create the executable:

	twixt


Running guide
_________

One may run the program with:

    ./twixt


Game Commands
_____________

    place r c     Place a peg at row r, column c.
    show          Display the current board.
    help          Show the list of commands.
    quit          Exit the program.


Notes: (Assumed rules per doubt clarification)

 - Corners cannot be played upon.
 - Red connects top to bottom.
 - Black connects left to right.
 - Friendly pegs automatically link after placement.
 - Links cannot cross over each other. As links are not directly displayed on board, the players must account for this on their own.
 - The game ends immediately once a winning chain is found, exiting the program.

Requirements
____________

 - C99-compatible compiler (tested with gcc)
 - Terminal/console capable of displaying basic ASCII


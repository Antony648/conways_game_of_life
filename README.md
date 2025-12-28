Conway's Game of Life

This is a simple implementation of conway's game of line
it is fully terminal based and uses ncurses for drawing in terminal
it has  wraparound  boundaries and real-time rendering

the code is pretty straighforward and no effeciency improving techniques are used

build and run
gcc conway.c -lncurses -O2 -Wall -Wextra -o conway
./conway
 
or run

make
./conway

ensure that ncurses are installed

all:
	gcc conway.c -lncurses -O2 -Wall -Wextra -o conway
clean:	
	rm ./conway


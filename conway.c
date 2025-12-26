#include <stdio.h>
#include <ncurses.h>
#include <unistd.h>
#include <stdbool.h>
#include <stdlib.h>
#define ROW_COUNT 100
#define COL_COUNT 74
unsigned char array1[ROW_COUNT][COL_COUNT];
unsigned char array2[ROW_COUNT][COL_COUNT];
unsigned char(*current)[COL_COUNT];
unsigned char(*new)[COL_COUNT];

/*void reset(unsigned char(*array)[30]);
void swap(unsigned char* [] array1,unsigned char** array2);
void update(unsigned char** current,unsigned char** new);
void display(unsigned char** array);
void rule4(int row,int col);
void chck_rules123(int row,int col);*/

//sample world example from external source
#include <stdlib.h>

// Seed helpers
void seed_block(int y, int x, unsigned char (*array)[COL_COUNT]) {
    array[y][x] = 1;
    array[y][x+1] = 1;
    array[y+1][x] = 1;
    array[y+1][x+1] = 1;
}

void seed_beehive(int y, int x, unsigned char (*array)[COL_COUNT]) {
    array[y+1][x] = 1;
    array[y+1][x+1] = 1;
    array[y][x+2] = 1;
    array[y+1][x+3] = 1;
    array[y+2][x+1] = 1;
    array[y+2][x+2] = 1;
}

void seed_loaf(int y, int x, unsigned char (*array)[COL_COUNT]) {
    array[y][x+1] = 1;
    array[y+1][x] = 1;
    array[y+1][x+2] = 1;
    array[y+2][x+1] = 1;
    array[y+2][x+3] = 1;
    array[y+3][x+2] = 1;
    array[y+3][x+3] = 1;
}

void seed_boat(int y, int x, unsigned char (*array)[COL_COUNT]) {
    array[y][x] = 1;
    array[y][x+1] = 1;
    array[y+1][x] = 1;
    array[y+1][x+2] = 1;
    array[y+2][x+1] = 1;
}

void seed_glider(int y, int x, unsigned char (*array)[COL_COUNT]) {
    array[y][x+1] = 1;
    array[y+1][x+2] = 1;
    array[y+2][x] = 1;
    array[y+2][x+1] = 1;
    array[y+2][x+2] = 1;
}

// The main seeding function
void seed_world(unsigned char (*array)[COL_COUNT]) {
    // Fill the grid with a grid of still lifes
    for(int i = 0; i < ROW_COUNT; i += 6) {
        for(int j = 0; j < COL_COUNT; j += 6) {
            int choice = rand() % 4; // random still life
            switch(choice) {
                case 0: seed_block(i,j,array); break;
                case 1: seed_beehive(i,j,array); break;
                case 2: seed_loaf(i,j,array); break;
                case 3: seed_boat(i,j,array); break;
            }
        }
    }

    // Add a few gliders for motion
    seed_glider(2, 2, array);
    seed_glider(ROW_COUNT-5, COL_COUNT-5, array);
    seed_glider(ROW_COUNT/2, COL_COUNT/4, array);
}

//end of sample world
//testcases
void beehive(int x,int y,unsigned char(*array)[COL_COUNT])
{
array[y+1][x] = 1;
array[y+1][x+1] = 1;
array[y][x+2] = 1;
array[y+1][x+3] = 1;
array[y+2][x+1] = 1;
array[y+2][x+2] = 1;
}
void glider(int x,int y,unsigned char(*array)[COL_COUNT])
{
	array[y][x+1]=1;
	array[y+1][x+2]=1;
	array[y+2][x]=1;
	array[y+2][x+1]=1;
	array[y+2][x+2]=1;

}
void loaf(int x, int y,unsigned char(*array)[COL_COUNT])
{
array[y][x+1] = 1;
array[y+1][x] = 1;
array[y+1][x+2] = 1;
array[y+2][x+1] = 1;
array[y+2][x+3] = 1;
array[y+3][x+2] = 1;
array[y+3][x+3] = 1;

}
void spaceships(int x, int y,unsigned char(*array)[COL_COUNT])
{
	array[y][x+1]=1;
	array[y][x+4]=1;
	array[y+1][x]=1;
	array[y+2][x]=1;
	array[y+2][x+4]=1;
	array[y+3][x]=1;
	array[y+3][x+1]=1;
	array[y+3][x+2]=1;
	array[y+3][x+3]=1;

}
void reset(unsigned char(* array)[COL_COUNT])
{
	for(int i=0;i<ROW_COUNT;i++)
		for(int j=0;j<COL_COUNT;j++)
			array[i][j]=0;
}

void swap(unsigned char(**array2)[COL_COUNT],unsigned char(** array1)[COL_COUNT])
{
	unsigned char(*tmp)[COL_COUNT];
	tmp=*array1;
	*array1=*array2;
	*array2=tmp;
}
void display(unsigned char(*array)[COL_COUNT])
{
	erase();
	int maxy,maxx;
	getmaxyx(stdscr,maxy,maxx);
	int row= ROW_COUNT <maxy? ROW_COUNT:maxy;
	int col= COL_COUNT< maxx/2?COL_COUNT:maxx/2;
	for(int i=0;i<row;i++)
		for(int j=0;j<col;j++)
			if(array[i][j])
			{
				mvaddch(i,j*2,ACS_CKBOARD);
				mvaddch(i,j*2+1,ACS_CKBOARD);
			}
	refresh();
	
}
int sub_row(int val)
{
	val=val-1;
	return val<0?ROW_COUNT-1:val;
	
}
int add_row(int val)
{
	val=val+1;
	return val>ROW_COUNT-1?0:val;
}
int sub_col(int val)
{
	val=val-1;
	return val<0?COL_COUNT-1:val;
}
int add_col(int val)
{
	val=val+1;
	return val>COL_COUNT-1?0:val;
}
unsigned char get_count(int row,int col,unsigned char(*val)[COL_COUNT])
{
	int count=0;
	for(int i=sub_row(row),k=0;k<3;i=add_row(i),k++)
		for(int j=sub_col(col),n=0;n<3;j=add_col(j),n++)
			if(i==row && j==col)
				continue;
			else
				count+=val[i][j]?1:0;
	return count;
}
unsigned char rule4(int row,int col,unsigned char(* val)[COL_COUNT])
{
	if(get_count(row,col,val)==3)
		return 1;
	return 0;
	
}
unsigned char chck_rules123(int row,int col,unsigned char(* val)[COL_COUNT])
{
	int count=get_count(row,col,val);
	if(count<2)
		return 0;
	if(count>3)
		return 0;
	return 1;

}
void update(unsigned char(* current)[COL_COUNT],unsigned char(* new)[COL_COUNT])
{
	reset(new);
	//rule1 any living cell with fewer than 2(1 or 0) neighbours die
	//rule2 any living cell with 2 or 3 neighbours live to next generation
	//rule3 any living cell with more than 3(4 and above) neigbours die
	//rule4 any dead cell with exactly 3 neighbours come to life
	for(int i=0;i<ROW_COUNT;i++)
		for(int j=0;j<COL_COUNT;j++)
		{
			if(!current[i][j])
				new[i][j]=rule4(i,j,current);
			else
				new[i][j]=chck_rules123(i,j,current);
		}

}
int main()
{

	initscr();
	noecho();
	curs_set(0);
	timeout(0);
	keypad(stdscr,TRUE);

	reset(array1);
	reset(array2);
//	seed_world(array1);
	current=array1;
	new=array2;
//	array1[15][1]=1;array1[16][1]=1;array1[17][1]=1;
//	seed_glider(50,15,current);
	spaceships(50,15,current);
//	loaf(50,15,current);
//	beehive(50,15,current);
	display(array1);
	while(true)
	{
		display(current);
		update(current,new);
		swap(&current,&new);
		napms(100);
	}
	endwin();
	return 0;

}

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>

/* Queue structure which holds all necessary data */
struct Direction
{
  int x;
  int y;
};

typedef struct Direction Struct;

int *board;
unsigned short *boardtext;

Struct TurnLeft(int x, int y, int left, int right, int leftbutton, int rightbutton);
Struct TurnRight(int x, int y, int left, int right, int leftbutton, int rightbutton); //change unit vector of direction
void SnakesSpawn(int w); //Snakes spawn
void MaxScoreAndLives(int w, int h, int maxscore, int life1, int life2);
void WallsAndEmptyBoard(int w);
void FoodSpawn(int w, int h);
void Background(int w, int h);
int ButtonIsLeft (int value); //true if button is in left position
int ButtonIsRight (int value); //true if button is in right position
int IsFood (int coord); //true if head is on food
int NewHead (int OldHead, int Direction_x); //head update
int IsCrash (int coord); //true if head is in wall or body
unsigned Colour (int x);
int char_width(font_descriptor_t* fdes, int ch);
void draw_char (int x, int y, char ch, int width, font_descriptor_t* fdes, int col);
void draw_text (int displayw, font_descriptor_t* fdes, int x, int y, char str[], int charlen, int col);

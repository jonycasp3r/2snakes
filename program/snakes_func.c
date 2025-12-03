#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>

#include "mzapo_parlcd.h"
#include "mzapo_phys.h"
#include "mzapo_regs.h"
#include "serialize_lock.h"
#include "font_types.h"
#include "snakes_func.h"




Struct TurnLeft(int x, int y, int left, int right, int leftbutton, int rightbutton) //change unit vector of direction
{
  Struct dir;
  if ((left==1 || leftbutton==1) && (right==0 && rightbutton==0))
  {
    if (x==1 && y==0)
    {
      dir.x=0;
      dir.y=-1;
    }
    if (x==0 && y==-1)
    {
      dir.x=-1;
      dir.y=0;
    }
    if (x==-1 && y==0)
    {
      dir.x=0;
      dir.y=1;
    }
    if (x==0 && y==1)
    {
      dir.x=1;
      dir.y=0;
    }
    return dir;
  }
  dir.x=x;
  dir.y=y;
  return dir;
}
Struct TurnRight(int x, int y, int left, int right, int leftbutton, int rightbutton) //change unit vector of direction
{
  Struct dir;
  if ((left==0 && leftbutton==0)  && (right==1 || rightbutton==1))
  {
    if (x==1 && y==0)
    {
      dir.x=0;
      dir.y=1;
    }
    if (x==0 && y==1)
    {
      dir.x=-1;
      dir.y=0;
    }
    if (x==-1 && y==0)
    {
      dir.x=0;
      dir.y=-1;
    }
    if (x==0 && y==-1)
    {
      dir.x=1;
      dir.y=0;
    }
    return dir;
  }
  dir.x=x;
  dir.y=y;
  return dir;
}

void SnakesSpawn(int w) //Snakes spawn
{
  for (int i=0;i<4;i++)
    {
      board[3*w+13+i]=1;
      board[28*w+31+i]=2;
    }
}

void MaxScoreAndLives(int w, int h, int maxscore, int life1, int life2)
{
  for (int i=0; i<life1;i++) //visualization of lives
    {
      board[w-life1+i]=5;
    }
  for (int i=0;i<life2;i++)
    {
      board[(h-1)*w+i]=5;
    }
  board[maxscore-1]=4; //visualization of maxscore
  board[(h-1)*w+w-maxscore]=4;
}

void WallsAndEmptyBoard(int w)
{
  for (int i=0;i<32;i++)
  {
    for (int j=0;j<48;j++)
    {
      if (i==0 || i==31 || j==0 || j==47) //Walls
      {
        board[i*w+j]=-1;
      }
      else //Empty board
        {
          board[i*w+j]=0;
        }
    }
  }
}

void FoodSpawn(int w, int h)
{
  int random_coord;
  while (1)
    {
      random_coord=rand() % w*h;
      if (board[random_coord]==0)
      {
        board[random_coord]=3;
        break;
      }
    }
}
void Background(int w, int h)
{
  for (int i=0;i<w*h;i++)
  {
    boardtext[i]=3;
  }
}
int ButtonIsLeft (int value) //true if button is in left position
{
  if (value > 32 && value < 96)
  {
    return 1;
  }
  return 0;
}

int ButtonIsRight (int value) //true if button is in right position
{
  if (value > 160 && value < 224)
  {
    return 1;
  }
  return 0;
}

int IsFood (int coord) //true if head is on food
{
  if (coord==3)
  {
    return 1;
  }
  return 0;
}

int NewHead (int OldHead, int Direction_x) //head update
{
  int newhead;
  newhead=OldHead+Direction_x;
  return newhead;
}

int IsCrash (int coord) //true if head is in wall or body
{
  if (coord!=0 && coord!=3)
  {
    return 1;
  }
  return 0;
}

unsigned Colour (int x)
{
  unsigned colour;
  if (x==-1)
  {
    colour=0xFFFF; //white
  }
  if (x==0)
  {
    colour=0x07E0; //green
  }
  if (x==1)
  {
    colour=0xF800; //red
  }
  if (x==2)
  {
    colour=0x001F; //blue
  }
  if (x==3)
  {
    colour=0x0000;; //black
  }
  if (x==4)
  {
    colour=0x0D0F;//dark green
  }
  if (x==5)
  {
    colour=0xF818; //purple
  }
  if (x==10)
  {
    colour=0xDBCF; //pale red
  }
  if (x==20)
  {
    colour=0x949B; //pale blue
  }
  return colour;
}
int char_width(font_descriptor_t* fdes, int ch)
{
  int width_ch = 0;
  if ((ch>=fdes->firstchar) && (ch-fdes->firstchar<fdes->size)) //if char is in list
  {
    ch=ch-fdes->firstchar;
    if (!fdes->width) //no width means maxwidth
    {
      width_ch=fdes->maxwidth;
    }
    else
    {
      width_ch=fdes->width[ch];
    }
  }
  return width_ch;
}

void draw_char (int x, int y, char ch, int width, font_descriptor_t* fdes, int col)
{
  int char_w=char_width(fdes,ch);
  const font_bits_t *ptr;
  if ((ch>=fdes->firstchar) && (ch-fdes->firstchar<fdes->size))
  {
    if (fdes->offset)
    {
     ptr=&fdes->bits[fdes->offset[ch-fdes->firstchar]];
    }
    else
    {
      int bw=(fdes->maxwidth+15)/16;
      ptr=&fdes->bits[(ch-fdes->firstchar)*bw*fdes->height];
    }
    for (int i=0;i<fdes->height;i++)
    {
      font_bits_t val=*ptr;
      for (int j=0;j<char_w;j++)
      {
        if ((val & 0x8000)!=0)
        {
          boardtext[(i+y)*width+j+x]=col;
        }
        val<<=1;
      }
      ptr++;
    }
  }
}

void draw_text (int displayw, font_descriptor_t* fdes, int x, int y, char str[], int charlen, int col)
{
  char *ch=str;
  for (int i=0; i<charlen; i++)
  {
    draw_char(x, y, *ch,displayw,fdes, col);
    x+=char_width(fdes, *ch);
    ch++;
  }
}


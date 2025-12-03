/*******************************************************************
  Project main function template for MicroZed based MZ_APO board
  designed by Petr Porazil at PiKRON

  snakes.c      - main file

  include your name there and license for distribution.

  APO - Snakes, Jonáš Holub, 2021

 *******************************************************************/

#define _POSIX_C_SOURCE 200112L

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


int main(int argc, char *argv[])
{
  unsigned char *mem_base;
  mem_base = map_phys_address(SPILED_REG_BASE_PHYS, SPILED_REG_SIZE, 0);
  if (mem_base == NULL) exit(1);

  unsigned char *parlcd_mem_base;
  parlcd_mem_base = map_phys_address(PARLCD_REG_BASE_PHYS, PARLCD_REG_SIZE, 0);
  if (parlcd_mem_base == NULL) exit(1);

  int displayw=480;
  int displayh=320;
  int left1=0;
  int left2=0;
  int right1=0;
  int right2=0;
  int width=48;
  int height=32;
  int life1=3;
  int life2=3;
  int round_restart=1;
  int maxscore=5;
  int left1button; int left2button; int right1button; int right2button;
  int space=0;
  int easy=1;
  char ch1=' ';
  unsigned c;
  int delayms=150;
  font_descriptor_t* fdes = &font_winFreeSystem14x16;
  board=(int*)malloc(width*height*sizeof(int));
  boardtext=(unsigned short *)malloc(displayw*displayh*2);

  Background(displayw,displayh);

     while (1) //Menu - select mode (Player 1)
    {
      uint32_t rgb_knobs_value;
      rgb_knobs_value = *(volatile uint32_t*)(mem_base + SPILED_REG_KNOBS_8BIT_o);
      int rk = (rgb_knobs_value>>16) & 0xFF;
      int rb = (rgb_knobs_value>>26) & 1;
      left1button=ButtonIsLeft(rk);
      right1button=ButtonIsRight(rk);

      static struct termios oldt, newt;
      tcgetattr( STDIN_FILENO, &oldt);
      newt = oldt;
      newt.c_lflag &= ~(ICANON);
      newt.c_cc[VMIN] = 0; // bytes until read unblocks.
      newt.c_cc[VTIME] = 0;
      tcsetattr( STDIN_FILENO, TCSANOW, &newt);
      int r = read(0, &ch1, 1);
      while (r==1) {
      if (ch1=='a') {
        left1=1;
      } else if (ch1=='s') {
        right1=1;
      } else if (ch1=='k') {
        left2=1;
      } else if (ch1=='l') {
        right2=1;
      } else if (ch1==' ') {
        space=1;
      }
      r = read(0, &ch1, 1);
      }
      tcsetattr( STDIN_FILENO, TCSANOW, &oldt);

      if (left1==1 || right1==1 || left1button==1 || right1button)
      {
        easy=-1*easy;
      }
      Background(displayw,displayh);
      draw_text(displayw,fdes,180,50,"SELECT MODE",11,-1);
      draw_text(displayw,fdes,180,100,"EASY",4,easy);
      draw_text(displayw,fdes,180,140,"HARD",4,-1*easy);
      parlcd_write_cmd(parlcd_mem_base,0x2c);
      for (int y=0;y<320;y++)
      {
        for (int x=0;x<480;x++)
        {
          c=Colour(boardtext[y*displayw+x]);

          parlcd_write_data(parlcd_mem_base,c);
        } 
      }
      if (space==1 || rb==1)
      {
        break;
      }
      left1=0;
      right1=0;
      left1button=0;
      right2button=0;
    }
  
  if (easy==1)
  {
    delayms=300;
  }
  
  while (round_restart==1)
  {
    Struct direction1;
    Struct direction2;
    direction1.x=1; //unit vectors
    direction1.y=0;
    direction2.x=-1;
    direction2.y=0;
    int gameover=0;
    int head1x=16; //positions of head
    int head1y=3;
    int head2x=31;
    int head2y=28;
    left1=0;
    left2=0;
    right1=0;
    right2=0;
    int score1=0;
    int score2=0;
 
    WallsAndEmptyBoard(width);
    SnakesSpawn(width);
    MaxScoreAndLives(width, height, maxscore, life1, life2);
    FoodSpawn(width,height);

    while (gameover==0)
    {
      uint32_t rgb_knobs_value;
      rgb_knobs_value = *(volatile uint32_t*)(mem_base + SPILED_REG_KNOBS_8BIT_o);
      int rk = (rgb_knobs_value>>16) & 0xFF;
      int bk = (rgb_knobs_value>>0) & 0xFF;

      static struct termios oldt, newt;
      tcgetattr( STDIN_FILENO, &oldt);
      newt = oldt;
      newt.c_lflag &= ~(ICANON);
      newt.c_cc[VMIN] = 0;
      newt.c_cc[VTIME] = 0;
      tcsetattr( STDIN_FILENO, TCSANOW, &newt);
      int r = read(0, &ch1, 1);
      while (r==1) {
      if (ch1=='a') {
        left1=1;
      } else if (ch1=='s') {
        right1=1;
      } else if (ch1=='k') {
        left2=1;
      } else if (ch1=='l') {
        right2=1;}

      r = read(0, &ch1, 1);
      }
      tcsetattr( STDIN_FILENO, TCSANOW, &oldt);

      parlcd_write_cmd(parlcd_mem_base,0x2c);
      for (int y=0;y<32;y++)
      {
        for (int i=0;i<10;i++)
        {
          for (int x=0;x<48;x++)
          {
              for (int j=0;j<10;j++)
            {
              c=Colour(board[y*width+x]);
              parlcd_write_data(parlcd_mem_base,c);
            }  
          }
        }  
      }
      parlcd_delay(delayms);
      *(volatile uint32_t*)(mem_base + SPILED_REG_LED_RGB1_o) = 0x0000FF00;
      *(volatile uint32_t*)(mem_base + SPILED_REG_LED_RGB2_o) = 0x0000FF00;
      left1button=ButtonIsLeft(rk);
      left2button=ButtonIsLeft(bk);
      right1button=ButtonIsRight(rk);
      right2button=ButtonIsRight(rk);
      direction1=TurnLeft(direction1.x, direction1.y,left1,right1,left1button,right1button);
      direction2=TurnLeft(direction2.x,direction2.y,left2,right2,left2button,right2button);
      direction1=TurnRight(direction1.x,direction1.y,left1,right1,left1button,right2button);
      direction2=TurnRight(direction2.x,direction2.y,left1,right2,left1button,right2button);
      head1x=NewHead(head1x,direction1.x); //head - new coords
      head2x=NewHead(head2x,direction2.x);
      head1y=NewHead(head1y,direction1.y);
      head2y=NewHead(head2y,direction2.y);
      if (IsCrash(board[head1y*width+head1x])==1)
      {
        *(volatile uint32_t*)(mem_base + SPILED_REG_LED_RGB1_o) = 0x00FF0000; //red led
        gameover=1;
        if (IsCrash(board[(head2y)*width+head2x])==0) //if 1 = Draw
        {
          life1=life1-1;
          if (life1==0) //Player 2 won
          {
            
            draw_text(displayw, fdes, 180, 150, "Player 2 won.",13,-1);
            round_restart=0;
          } 
        }         
      }
      if (IsCrash(board[head2y*width+head2x])==1)
      {
        *(volatile uint32_t*)(mem_base + SPILED_REG_LED_RGB2_o) = 0x00FF0000; //red led
        gameover=1;
        if (IsCrash(board[(head1y)*width+head1x])==0)
        {
          life2=life2-1;
          if (life2==0) //Player 1 won
          {
              round_restart=0;
              Background(displayw,displayh);
              draw_text(displayw, fdes, 180, 150, "Player 1 won.",13,-1);
          }
        }  
      }
      if (IsFood(board[head1y*width+head1x])==1)
      {
        *(volatile uint32_t*)(mem_base + SPILED_REG_LED_RGB1_o) = 0x000000FF; //blue led
        board[score1]=10;
        score1++;
        FoodSpawn(width,height);
      }
      if (IsFood(board[head2y*width+head2x])==1)
      {
        *(volatile uint32_t*)(mem_base + SPILED_REG_LED_RGB2_o) = 0x000000FF; //blue led
        board[(height-1)*width+width-1-score2]=20;
        score2++;
        FoodSpawn(width,height);
      }
      left1=left2=right1=right2=0;
      board[head1y*width+head1x]=1; //head move
      board[head2y*width+head2x]=2;
      if (score1==maxscore) //Player 1 won
      {
        gameover=1;
        round_restart=0;
        Background(displayw,displayh);
        draw_text(displayw, fdes, 180, 150, "Player 1 won.",13,-1);
      }
      if (score2==maxscore) //Player 2 won
      {
        gameover=1;
        round_restart=0;
        Background(displayw,displayh);
        draw_text(displayw, fdes, 180, 150, "Player 2 won.",13,-1);
      }   
    }
  }
  parlcd_write_cmd(parlcd_mem_base,0x2c);
    for (int y=0;y<320;y++)
    {
      for (int x=0;x<480;x++)
        {
          c=Colour(boardtext[y*displayw+x]);
          parlcd_write_data(parlcd_mem_base,c);
        } 
    }

  free(board);
  /* Serialize execution of applications */

  /* Try to acquire lock the first */
  if (serialize_lock(1) <= 0) {
    printf("System is occupied\n");

    if (1) {
      printf("Waitting\n");
      /* Wait till application holding lock releases it or exits */
      serialize_lock(0);
    }
  }

  printf("Hello world\n");

  sleep(4);

  printf("Goodbye world\n");

  /* Release the lock */
  serialize_unlock();

  return 0;
}

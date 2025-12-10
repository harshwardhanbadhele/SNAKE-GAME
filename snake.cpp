/*SNAKE GAME */

#include<stdio.h>  //for basic function like print
#include<windows.h>  //hidecursor and clearscreen
#include<conio.h>  //function khbit
#include<stdlib.h>  //return and gameover
#include<time.h>  //for null time 

#define length 20  //preprocessed values
#define width 50

//variable declaration
int gameover=0;
int score=0;
int print,k;        
int tailx[100],taily[100];
int x=length/2,y=width/2;
int tail_length=0;
int x_min=1,x_max=length-1;
int y_min=1,y_max=width-1;
int fx,fy;
int prevx,prevy;



enum direction  //enumeration for direction of snake movement.enum is used to avoid complication
{
	STOP=0,LEFT,RIGHT,UP,DOWN	
};
enum direction dir;

void setup()    //setup function to initialize the  variables
{
	
	dir=STOP;
	fx= x_min + rand() % (x_max - x_min + 1);
	
	fy=y_min + rand()%(y_max - y_min +1);

}

void snake()  //tracks snake movement
{

	if(tail_length>0)
	{
		prevx=tailx[0];
		prevy=taily[0];
		tailx[0]=x;
		taily[0]=y;
	}
	else
	{
		tailx[0]=x;
		taily[0]=y;
	}
	
	int prev2x,prev2y;
	for(int b=1;b<tail_length;b++)
	{
		prev2x=tailx[b];
		prev2y=taily[b];
		tailx[b]=prevx;
		taily[b]=prevy;
		prevx=prev2x;
		prevy=prev2y;
	}
	switch(dir)  //tracks snake head movement
	{
		case LEFT:
			y--;
			break;
		case DOWN:
			x++;
			break;
		case RIGHT:
			y++;
			break;
		case UP:
			x--;
			break;
		default:
			break;
	}
	if(x==0 || x==length || y==0 || y==width)   //ends the game if the snake hits the wall
	{
		gameover=1;
	}
	
	for(int u=0;u<tail_length;u++)  //ends game if snake bites  the tail
	{
		if(x==tailx[u] && y==taily[u])
		{
			gameover=1;
		}
	}
	
	if(x==fx && y==fy)   //inc. points if snake eats the apple
	{
		score+=100;
		fx= x_min + rand() % (x_max - x_min + 1);
		fy=y_min + rand()%(y_max - y_min +1);
		tail_length++;
	}
}
void clearScreenFast() //clears screen faster and smoother than system("cls")
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = {0, 0};
    SetConsoleCursorPosition(hOut, pos);
}


void display()  //draws the border,food,and snake
{
	//system("cls");  // clears the screen
	clearScreenFast();  //used to avoid gradual lag as the game process
	int i,j;
	for(i=0;i<=length;i++)
	{
		for(j=0;j<=width;j++)
		{
			print=0;
			if(i==0 || i==length || j==0 || j==width)
			{
				printf("*");
				print=1;
			}
			else if(i==fx &&j==fy)
			{
				printf("@");
				print=1;
			}
			else if(i==x && j==y)
			{
				printf("0");
				print=1;
			}
		
			else
			{
			
				for(k=0;k<tail_length;k++)
				{
					if(tailx[k]==i && taily[k]==j)
					{
						printf("+");
						print=1;
					}
					
				}
			}
			if(print==0)
			{
				printf(" ");
			}
		}
		printf("\n");
	}
	printf("\nSCORE :%d\n",score);
}

void input()  //takes direction input
{
	if(_kbhit()) //checks if user have input some value
	{
		switch(_getch())   //check with just char c=getch()
		{
			case 'w':
				dir=UP;
				break;
			case 's':
				dir=DOWN;
				break;
			case 'a':
				dir=LEFT;
				break;
			case 'd':
				dir=RIGHT;
				break;	
			case 'x':
				gameover=1;
				break;
		}
	}
}
void hidecursor() //hides the cursor for smoother input
{
	HANDLE out =GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO cursorInfo;
	GetConsoleCursorInfo(out,&cursorInfo);
	cursorInfo.bVisible=false;
	SetConsoleCursorInfo(out,&cursorInfo);
}

int main()
{
	hidecursor();
	printf("A=left S=down D=right W=up X=exit\n\n\n");
	FILE *ptr;
	ptr=fopen("highscore.txt","r+");
	int highscore;
	
	
	
	srand(time(NULL));
	setup();
	
	while(gameover==0)
	{
		display();
		input();
		snake();
		Sleep(100);  //delays the frame
	}
	if(ptr==NULL)
	{
		highscore=score;
		fprintf(ptr,"%d",highscore);
	}
	else
	{
		fscanf(ptr,"%d",&highscore);
		if(highscore<score)
		{
			highscore=score;
			fprintf(ptr,"%d",highscore);
		}
	}
	
	
		
	printf("GAME OVER XX : your score :%d\nHIGHSCORE:%d",score,highscore);  //tracks the highscore of game and display score

	return 0;
}

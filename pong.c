#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>


#define H 20
#define W 40

struct ball
{
	int pos_x;
	int pos_y;
	int dir_x;
	int dir_y;
};

struct termios old_term;
int old_flags;

volatile sig_atomic_t running = 1;

void handle_sigint(int sig)
{
	(void)sig;
	running = 0;
}

void init_keyboard(void)
{
    struct termios new_term;

    tcgetattr(STDIN_FILENO, &old_term);
    old_flags = fcntl(STDIN_FILENO, F_GETFL);

    new_term = old_term;
    new_term.c_lflag &= ~(ICANON | ECHO);

    tcsetattr(STDIN_FILENO, TCSANOW, &new_term);

    fcntl(STDIN_FILENO, F_SETFL, O_NONBLOCK);
}

void reset_keyboard(void)
{
    tcsetattr(STDIN_FILENO, TCSANOW, &old_term);
    fcntl(STDIN_FILENO, F_SETFL, old_flags);
    printf("\033[?25h");
}

void print_bar(int **bar, int width,int height,int p1_score, int p2_score,char *name_1, char *name_2)
{
	printf("\033[H");
	printf(" ____\n");
	printf("|  _ \\ ___  _ __   __ _\n");
        printf("| |_) / _ \\| '_ \\ / _` |\n");
	printf("|  __/ (_) | | | | (_| |\n");
	printf("|_|   \\___/|_| |_|\\__, |\n");
        printf("                   |___/\n"); 	
	for (int i=0; i<height; i++)
	{
		for (int j=0; j<width;j++)
		{
	
			if (bar[i][j]==0)
			{
				printf(" ");
			}
			else if (bar[i][j]==1)
			{
				printf ("|");
			}
			else if (bar[i][j]==2)
			{
				printf ("o");
			}
			else if (bar[i][j]==3)
			{
				printf ("=");
			}
		}
		printf("\n");
	}
	printf ("%s : %d\n",name_1,p1_score);
	printf ("%s : %d\n",name_2,p2_score);
	fflush(stdout);
}

void show_victory(void)
{
    printf("\033[2J\033[H");
    printf("  ____\n");
    printf(" / ___| __ _ _ __ ___   ___\n");
    printf("| |  _ / _` | '_ ` _ \\ / _ \\\n");
    printf("| |_| | (_| | | | | | |  __/\n");
    printf(" \\____|\\__,_|_| |_| |_|\\___|\n");
    printf(" / _ \\__   _____ _ __| |\n");
    printf("| | | \\ \\ / / _ \\ '__| |\n");
    printf("| |_| |\\ V /  __/ |  |_|\n");
    printf(" \\___/  \\_/ \\___|_|  (_)\n\n");
    fflush(stdout);
}

void move_ball(struct ball *ball,int **mat,int *offset)
{
	int value = rand();
	mat[ball->pos_y][ball->pos_x]=0;
	if (ball->pos_y<=1 ||ball->pos_y>=H-2)
	{
		ball->dir_y=-(ball->dir_y);
		if (value%3==0 && (ball->dir_y<2 && ball->dir_y>-2))
		{
			(ball->dir_y)*=2;
			(*offset)*=2;
		}
		else if (ball->dir_y>1 || ball->dir_y<-1)
		{
			(ball->dir_y)/=2;
			(*offset)/=2;
		}
		if (value%3==1 && (ball->dir_x<2 && ball->dir_x>-2))
		{
			(ball->dir_x)*=2;
			(*offset)*=2;
		}
		else if (ball->dir_x>1 || ball->dir_x<-1)
		{
			(ball->dir_x)/=2;
			(*offset)/=2;
		}
	}
	if ((ball->pos_x<=1 && mat[ball->pos_y][0]==1) || (ball->pos_x>=W-2 && mat[ball->pos_y][W-1]==1))
	{
		ball->dir_x=-(ball->dir_x);	
		if (value%3==0 && (ball->dir_x<2 && ball->dir_x>-2))
		{
			(ball->dir_x)*=2;
			(*offset)*=2;
		}
		else if (ball->dir_x>1 || ball->dir_x<-1)
		{
			(ball->dir_x)/=2;
			(*offset)/=2;
		}
		if (value%3==1 && (ball->dir_y<2 && ball->dir_y>-2))
		{
			(ball->dir_y)*=2;
			(*offset)*=2;
		}
		else if (ball->dir_y>1 || ball->dir_y<-1)
		{
			(ball->dir_y)/=2;
			(*offset)/=2;
		}
	}
	if (ball->dir_x!=0)
	{
		if ((ball->pos_x + ball->dir_x>=W-1 || ball->pos_x + ball->dir_x<=0) && 
				(ball->dir_x>1 || ball->dir_x<-1))
		{
			(ball->dir_x)/=2;
			(*offset)/=2;

		}
		(ball->pos_x)+=ball->dir_x;

	}
	if (ball->dir_y!=0)
	{
		if ((ball->pos_y + ball->dir_y>=H-1 || ball->pos_y + ball->dir_y<=0) 
				&&  (ball->dir_y>1 || ball->dir_y<-1))
		{
			(ball->dir_y)/=2;
			(*offset)/=2;

		}
		(ball->pos_y)+=ball->dir_y;
	}
	mat[ball->pos_y][ball->pos_x]=2;
}

void move_paddle(int **mat, int *p1, int *p2, int paddle_choice,int dir)
{
	if (paddle_choice==1)
	{
		if (dir==1 && *p1<H-5)
		{
			mat[*p1][0]=0;
			(*p1)++;
			mat[(*p1)+4][0]=1;
		}
		else if (dir==-1 && *p1>0)
		{
			mat[(*p1)+4][0]=0;
			(*p1)--;
			mat[*p1][0]=1;

		}
	}
	else if (paddle_choice==2)
	{
		if (dir==1 && *p2<H-5)
		{
			mat[*p2][W-1]=0;
			(*p2)++;
			mat[(*p2)+4][W-1]=1;
		}
		else if (dir==-1 && *p2>0)
		{
			mat[(*p2)+4][W-1]=0;
			(*p1)--;
			mat[*p2][W-1]=1;
		}
	}
}

	
int game_over(struct ball *ball,int *p1_score, int *p2_score,int **mat)
{
	if (ball->pos_x<=0)
	{
		(*p1_score)--;
		mat[ball->pos_y][ball->pos_x]=0;
		ball->pos_x=W/2;
		ball->pos_y=H/2;
		mat[ball->pos_y][ball->pos_x]=2;
		ball->dir_x=1;
	}
	else if	(ball->pos_x>=W-1)
	{
		(*p2_score)--;
		mat[ball->pos_y][ball->pos_x]=0;
		ball->pos_x=W/2;
		ball->pos_y=H/2;
		mat[ball->pos_y][ball->pos_x]=2;
		ball->dir_x=-1;
	}
	if (*p1_score==0 || *p2_score==0)
	{
		return 0;
	}
	return 1;
}
void init_mat(int **mat)
{
        for (size_t i=(H-5)/2; i<(H-5)/2+5;i++)
	{  
	        mat[i][0]=1;
		mat[i][W-1]=1;
	}
	mat[H/2][W/2]=2;
	for  (size_t i=1; i<W-1;i++)
	{
		mat[0][i]=3;
		mat[H-1][i]=3;
	}
}

void handle_input(int **mat, int *p1, int *p2,int *timer, int mode)
{
	static int p1_dir = 0;
	static int p2_dir = 0;
	char c;
	while (read(STDIN_FILENO, &c, 1) == 1)
	{
		if (c == 'z') 
		{
			p1_dir = -1;
		}
		else if (c == 's') 
		{
			p1_dir = 1;
		}
		else if (c == 'o' && mode==0) 
		{
			p2_dir = -1;
		}
		else if (c == 'l' && mode==0) 
		{
			p2_dir = 1;
		}
	}
	(*timer)++;
	if (*timer >= 5)
	{
		*timer=0;
		if (p1_dir != 0)
		{
			move_paddle(mat, p1, p2, 1, p1_dir);
		}
		if (p2_dir != 0)
		{
			move_paddle(mat, p1, p2, 2, p2_dir);
		}
	}
}

void handle_computer(int **mat, int *timer, int *p2,struct ball *ball)
{
	static int p2_dir = 0;
	int pred=ball->pos_y+ball->dir_y*2;
	if (pred>(*p2)+2)
	{
		p2_dir=1;
	}
	else if (pred<(*p2)+2)
	{
		p2_dir=-1;
	}
	(*timer)++;
	if (*timer >= 5)
        {
                *timer=0;
                if (p2_dir != 0)
                {
                        move_paddle(mat, p2, p2, 2, p2_dir);
                }
	}
		
}

int main(int argc, char **argv)
{
	if (argc!=2)
	{
		printf("./pong [pvp|pve]\n");
		return 0;
	}
	int mode=0;
	if (strcmp(argv[1],"pve")==0)
	{
		mode=1;
	}
	srand(time(NULL));
	printf("\033[2J\033[H");
        printf(" ____\n");
        printf("|  _ \\ ___  _ __   __ _\n");
        printf("| |_) / _ \\| '_ \\ / _` |\n");
        printf("|  __/ (_) | | | | (_| |\n");
        printf("|_|   \\___/|_| |_|\\__, |\n");
        printf("                   |___/\n");
	char name_1[10];
	char name_2[10];
	printf("Player 1 Name : ");
	scanf(" %9[^\n]", name_1);
	if (mode==0)
	{
		printf("Player 2 Name : ");
		scanf(" %9[^\n]", name_2);
	}
	else
	{
		strcpy(name_2,"Computer");
	}
	signal(SIGINT, handle_sigint);
	init_keyboard();
	atexit(reset_keyboard);
	printf("\033[2J");
	printf("\033[?25l");
	int **mat=malloc(sizeof(int *)*H);
	for (size_t i=0; i<H;i++)
	{
		mat[i]=calloc(sizeof(int),W);
	}
	init_mat(mat);
	struct ball ball=
	{
		W/2,
		H/2,
		(rand() % 2) ? 1 : -1,
		(rand() % 2) ? 1 : -1
	};
	int p1_paddle=(H-5)/2;
	int p2_paddle=(H-5)/2;
	int p1_score=3;
	int p2_score=3;
	int paddle_timer=0;
	int computer_timer=0;
	int ball_timer = 0;
	int offset=4;
	while (running)
	{
		handle_input(mat, &p1_paddle, &p2_paddle,&paddle_timer,mode);
		if (mode==1)
		{
			handle_computer(mat,&computer_timer, &p2_paddle,&ball);
		}
		print_bar(mat,W,H,p1_score,p2_score,name_1,name_2);
		ball_timer++;
		if (ball_timer >= offset)
		{
			ball_timer=0;
			move_ball(&ball, mat, &offset);
			running=game_over(&ball,&p1_score,&p2_score, mat) && running;
		}
		usleep(25000);
	}
	show_victory();
	if (p1_score==0)
	{
		printf("%s win!\n",name_2);
	}
	if (p2_score==0)
	{
		printf("%s win!\n",name_1);
	}
	for (size_t i=0; i<H;i++)
	{
		free(mat[i]);
	}
	free(mat);
	return 0;
}

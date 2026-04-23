#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>
#include <termios.h>
#include <sys/time.h>
#include <unistd.h>

/* game over flag & board state */
int game_over, b[4][4];
FILE *fp;

void init(){
	int i, j;
	game_over = 0;
	for(i=0; i<4; i++)
		for(j=0; j<4; j++)
			b[i][j] = 0;
}


void rotate(int b[4][4]){
	/* user code */ 
	int new_b[4][4];
	for(int i=0;i<4;i++){
		for(int j=0;j<4;j++){
			new_b[j][3-i]=b[i][j];
		}
	}
	for(int i=0;i<4;i++){
		for(int j=0;j<4;j++){
			b[i][j]=new_b[i][j];
		}
	}
}

int set_board(int dir, int b[4][4]){
    int move_check=0;
    switch (dir){
        case 0: //RIGHT
            for(int i = 0; i < 4; i++){
                int temp[4] = {0, 0, 0, 0};
                int temp_index = 3;
                for(int j = 3; j >= 0; j--) {
                    if (b[i][j]!=0){
                        if(temp[temp_index]==0) {
                            temp[temp_index]=b[i][j];
                        } 
						else if(temp[temp_index]==b[i][j]) {
                            temp[temp_index]*=2;
                            move_check=1;  
                        } 
						else{
                            temp_index--;
                            temp[temp_index]=b[i][j];
                            move_check = 1;  
                        }
                    }
                }

                for(int j=0;j<4;j++){
                    if(b[i][j]!=temp[j]){
                        move_check = 1;  
                    }
                    b[i][j]=temp[j];
                }
            }
            break;
        case 1: // UP
            rotate(b);
            move_check=set_board(0,b); 
            rotate(b);
            rotate(b);
            rotate(b);
            break;
        case 2: // LEFT
            for(int i=0;i<4;i++){
                int temp[4]={0,0,0,0};
                int temp_index=0;
                for (int j=0;j<4;j++){
                    if(b[i][j]!=0){
                        if(temp[temp_index]==0) {
                            temp[temp_index]=b[i][j];
                        }
						else if(temp[temp_index]==b[i][j]) {
                            temp[temp_index]*=2;
                            move_check=1;  
                        }
						else {
                            temp_index++;
                            temp[temp_index]=b[i][j];
                            move_check=1;  
                        }
                    }
                }

                for (int j = 0; j < 4; j++) {
                    if (b[i][j] != temp[j]) {
                        move_check = 1;  
                    }
                    b[i][j] = temp[j];
                }
            }
            break;

        case 3: // DOWN
            rotate(b);
            move_check = set_board(2, b);
            rotate(b);
            rotate(b);
            rotate(b);
            break;
    }
    return move_check;
}


int is_game_over(){
	/* user code */
	for(int i=0;i<4;i++){
		for(int j=0;j<4;j++){
			if(b[i][j]==0){
				return 1;
			}
		}
	}
	//if(full)
	for(int i=0;i<4;i++){
		for(int j=0;j<4;j++){
			if(i-1>=0){
				if(b[i][j]==b[i-1][j]) return 1;
			}
			if(i+1<=3){
				if(b[i][j]==b[i+1][j]) return 1;
			}
			if(j-1>=0){
				if(b[i][j]==b[i][j-1]) return 1;
			}
			if(j+1<=3){
				if(b[i][j]==b[i][j+1]) return 1;
			}
		}
	}
	/* if game over return 0, else then return 1 */
	return 0;
}

void draw_board(int tot, int command){
	int i, j, k, c[8][8], score;
	/* console clear */
	system("clear");

	score = 0;
	/* user code */
	int temp=0;
	for(int i=0;i<4;i++){
		for(int j=0;j<4;j++){
			if(score<b[i][j]) score=b[i][j];
			temp+=b[i][j];
		}
	}
	/* calculate score & check sum of all block equasls variable tot */
	if(temp!=tot) game_over=0;
	printf("    Score : %d\n", score);
	fprintf(fp, "%d %d\n", score, command);

	for(i=0; i<4; i++){
		for(j=0; j<4; j++){
			c[i][j] = 32;
			for(k=0; k<50; k++){
				if( b[i][j] == (1<<k) ){
					c[i][j] = 32 + (k%6);
					break;
				}
			}

		}
	}
	for(i=0; i<4; i++){
		for(j=0; j<4; j++)
			fprintf(fp, "%d ", b[i][j]);
		fprintf(fp, "\n");
	}

	for(i=0; i<4; i++){
		puts("");
		puts("");
		for(j=0; j<4; j++)
			printf("\033[%dm%5d\033[0m", c[i][j], b[i][j]);
		puts("");
		puts("");
	}
}

int make_two_or_four(){
	/* user code */
	int check=1; //full
	for(int i=0;i<4;i++){
		for(int j=0;j<4;j++){
			if(b[i][j]==0){
				check=0;//not full
				break;
			}
		}
	}

	if(check==1){
		return 0;
	}
	else{
		int x=rand()%4;
		int y=rand()%4;
		while(b[y][x]!=0){
			x=rand()%4;
			y=rand()%4;
		}

		int num=rand()%9;
		if(num<=5){
			num=2;
		}

		else num=4;

		b[y][x]=num;
		return num;
	}
	/* return 2 or 4 that makes in this times */
	
	/* if can not make two or four, then return 0 */	
}


int getch(void)
{
	char   ch;
	int   error;
	static struct termios Otty, Ntty;

	fflush(stdout);
	tcgetattr(0, &Otty);
	Ntty = Otty;
	Ntty.c_iflag = 0;
	Ntty.c_oflag = 0;
	Ntty.c_lflag &= ~ICANON;
#if 1
	Ntty.c_lflag &= ~ECHO;
#else
	Ntty.c_lflag |= ECHO;
#endif
	Ntty.c_cc[VMIN] = 0;
	Ntty.c_cc[VTIME] = 1;

#if 1
#define FLAG TCSAFLUSH
#else
#define FLAG TCSANOW
#endif

	if (0 == (error = tcsetattr(0, FLAG, &Ntty)))
	{
		error = read(0, &ch, 1);
		error += tcsetattr(0, FLAG, &Otty);
	}

	return (error == 1 ? (int)ch : -1);
}


int GetCommand() {
	int ch = getch();

	switch (ch)
	{
	case 'd':
	case 'D': return 0;
	case 'w':
	case 'W': return 1;
	case 'a':
	case 'A': return 2;
	case 's':
	case 'S': return 3;
	default: return -1;
	}

	return -1;
}


int main() {
	int command = -1;
	fp = fopen("output.txt", "w");
	init();
	srand(time(NULL));

	int tot = 0;

	/* make init board */
	/* user code */
	make_two_or_four();
	make_two_or_four();
	draw_board(tot, -1);

	
	do {
		command = GetCommand();

		if (command != -1) {
			if( set_board(command, b) ){

				/* user code */
				tot+=make_two_or_four();
				draw_board(tot, command);
			}
			game_over=!is_game_over();
		}


	} while (!game_over);

	system("clear");
	printf("game over!\n");
	fclose( fp );
}

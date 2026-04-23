#include<stdio.h>
#include<stdlib.h>
#include<time.h>


int main(){
    FILE* fr=fopen("maze.maz","w");
    int N,M;
    int count=1;
    scanf("%d",&N);
    scanf("%d",&M);

    int width=2*N+1;
    int height=2*M+1;

    char maze[height][width];

    int* mark[height][width];
    int *set[N*M];
    for(int i=0;i<N*M;i++) {
        set[i]=(int*)malloc(sizeof(int));
        *set[i]=i+1;
    }

    srand((unsigned)time(NULL));
    
    //초기 방 만들기
    for(int i=0;i<width;i++){
        for(int j=0;j<height;j++){
            if(i%2==0&&j%2==0){
                maze[j][i]='+';
            }
            else if(i%2==0&&j%2==1){
                maze[j][i]='|';
            }
            else if(i%2==1&&j%2==0){
                maze[j][i]='-';
            }
            else{
                maze[j][i]=' ';
            }
            mark[j][i]=NULL;
        }
    }

    //처음줄 초기화
    for(int i=1;i<width-1;i+=2){
        mark[1][i]=set[(i-1)/2];
    }
    count=N;

    for(int i=1;i<height-2;i+=2){
        for(int j=2;j<width-1;j+=2){//i번째 row
            int* right=mark[i][j+1];
            int* left=mark[i][j-1];
            if(*left!=*right&&rand()%2==1){
                maze[i][j]=' ';
                int old=*right;
                for(int  k=1;k<width-1;k+=2){
                    if(mark[i][k]!=NULL&&*mark[i][k]==old){
                        mark[i][k]=left;
                    }
                }
                
            }
        }
        int checked[N*M];
        for(int i=0;i<N*M;i++){
            checked[i]=0;
        }

        for(int j=1;j<width-1;j+=2){//i+1번째 row
            int id=*mark[i][j];
            if(mark[i][j]==NULL) continue;
            if(!checked[id]||rand()&2==1){
                maze[i+1][j]=' ';
                mark[i+2][j]=mark[i][j];
                checked[id]=1;
            }
        }
        for(int j=1;j<width-1;j+=2){
            if(mark[i+2][j]==NULL){
                mark[i+2][j]=set[count];
                count++;
            }
        }

    }

    //마지막
    for(int j=2;j<width-1;j+=2){
        int* left=mark[height-2][j-1];
        int* right=mark[height-2][j+1];
        if(*left!=*right){
            maze[height-2][j]=' ';

            int old=*right;
            for(int k=1;k<width;k+=2){
                if(mark[height-2][k]!=NULL&& *mark[height-2][k]==old){
                    mark[height-2][k]=left;
                }
            }
        }
    }

    //쓰기
    for(int i=0;i<height;i++){
        for(int j=0;j<width;j++){
            fprintf(fr,"%c",maze[i][j]);
        }
        fprintf(fr,"\n");
    }


    fclose(fr);


    return 0;
}
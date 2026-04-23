#include<stdio.h>
#include<stdlib.h>


void transpose(int **a,int **b,int rows,int cols){
    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++){
            b[j][i]=a[i][j];
        }
    }
}

int main(){

    int row,col,i,j;
    FILE *fr=fopen("input.txt","r");
    FILE *fw=fopen("output.txt","w");
    fscanf(fr,"%d %d",&row,&col);

    int **matrix=(int**)malloc(row*sizeof(int*));
    int **transposed_matrix=(int**)malloc(col*sizeof(int*));
    for(int i=0;i<row;i++){
        matrix[i]=(int*)malloc(col*sizeof(int));
    }
    for(int i=0;i<col;i++){
        transposed_matrix[i]=(int*)malloc(row*sizeof(int));
    }  

    for(i=0;i<row;i++){
        for(j=0;j<col;j++){
            fscanf(fr,"%d",&matrix[i][j]);
        }
    }
    transpose(matrix,transposed_matrix,row,col);

    fprintf(fw,"%d %d\n",col,row);
    for(i=0;i<col;i++){
        for(j=0;j<row;j++){
            fprintf(fw,"%d",transposed_matrix[i][j]);
            if(j==row-1){
                fprintf(fw,"\n");
            }
            else{
                fprintf(fw," ");
            }
        }
    }
    fclose(fr);
    fclose(fw);

    free(matrix);
    free(transposed_matrix);
    
    return 0;
}

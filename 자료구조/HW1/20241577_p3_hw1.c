#include<stdio.h>
#include<stdlib.h>
#define MAX_TERMS 1000

typedef struct {
    int row;
    int col;
    int val;
} Term;

int COMPARE(int a,int b){
    if(a>b) return 1;
    if(a==b) return 0;
    return -1;
}

int i,j;
Term* readMatrix(int row, int col,FILE *fra, int*count){
    int **matrix=(int**)malloc(row*sizeof(int*));
    Term *sp_matrix=(Term*)malloc(MAX_TERMS*sizeof(Term));
    *count=0;
    for(int i=0;i<row;i++){
        matrix[i]=(int*)malloc(col*sizeof(int));
    }

    for(i=0;i<row;i++){
        for(j=0;j<col;j++){
            fscanf(fra,"%d",&matrix[i][j]);
        }
    }

    for(i=0;i<row;i++){
        for(j=0;j<col;j++){
            if(matrix[i][j]!=0){
                (*count)++;
                sp_matrix[*count].row=i;
                sp_matrix[*count].col=j;
                sp_matrix[*count].val=matrix[i][j];
            }
        }
    }
    sp_matrix[0].row=row;
    sp_matrix[0].col=col;
    sp_matrix[0].val=*count;

    for(i=0;i<row;i++){
        free(matrix[i]);
    }


    return sp_matrix;
}

void fast_transpose(Term a[], Term b[]){
    int row_terms[MAX_TERMS], starting_pos[MAX_TERMS];
    int i, j, num_cols = a[0].col, num_terms = a[0].val;
    b[0].row = num_cols; 
    b[0].col = a[0].row;
    b[0].val = num_terms;

    if (num_terms > 0) {
        for (i=0;i<num_cols;i++) row_terms[i]=0;
        for (i=1;i<=num_terms;i++) row_terms[a[i].col]++;
        starting_pos[0]=1;

        for (i=1;i<num_cols;i++)
            starting_pos[i]=starting_pos[i-1]+row_terms[i-1];
        for (i=1;i<=num_terms;i++) {
            j=starting_pos[a[i].col]++;
            b[j].row=a[i].col;
            b[j].col=a[i].row;
            b[j].val=a[i].val;
        }
    }
}


void storesum(Term d[],int *totald, int row, int col, int *sum){
    if(*sum){
        if(*totald< MAX_TERMS){
            d[++(*totald)].row=row;
            d[*totald].col=col;
            d[*totald].val=*sum;
            *sum=0;
        }
    }
}

void mmult(Term a[],Term b[],Term d[]){
    int i,j,col,totalb=b[0].val,totald=0;
    int rows_a=a[0].row,cols_a=a[0].col,totala=a[0].val;
    int cols_b=b[0].col;
    int row_begin=1,row=a[1].row,sum=0;
    Term *new_b=(Term*)malloc(MAX_TERMS*sizeof(Term));

    if(cols_a!=b[0].row){
        fprintf(stderr,"Incompatible matrices\n");
        exit(1);
    }

    fast_transpose(b,new_b);

    a[totala+1].row=rows_a;
    new_b[totalb+1].row=cols_b;new_b[totalb+1].col=-1;

    for(i=1;i<=totala;){
        col=new_b[1].row;
        for(j=1;j<=totalb+1;){
            if(a[i].row!=row){
                storesum(d,&totald,row,col,&sum);
                i=row_begin;
                for(;new_b[j].row==col;j++);
                col=new_b[j].row;
            }
            else if(new_b[j].row!=col){
                storesum(d,&totald,row,col,&sum);
                i=row_begin;
                col=new_b[j].row;
            }
            else switch (COMPARE(a[i].col,new_b[j].col))
            {
            case -1:
                    i++;
                break;
            case 0:
                sum+=(a[i++].val*new_b[j++].val);
                break;
            case 1:
                j++;
            }
        }
        for(;a[i].row==row;i++);
        row_begin=i;
        row=a[i].row;
    }
    d[0].row=rows_a;
    d[0].col=cols_a;
    d[0].val=totald;

}
void printMatrix(Term *mat, FILE*fw){
    for(i=0;i<=mat[0].val;i++){
        fprintf(fw,"%d %d %d\n",mat[i].row,mat[i].col,mat[i].val);
    }
}

int main(){
    int rowA,colA,rowB,colB,i,j,countA,countB;
    FILE *fra=fopen("inputA.txt","r");
    FILE *frb=fopen("inputB.txt","r");
    FILE *fw=fopen("output.txt","w");

    fscanf(fra,"%d %d",&rowA,&colA);
    fscanf(frb,"%d %d",&rowB,&colB);

    Term *matrixA;
    Term *matrixB;
    matrixA=readMatrix(rowA,colA,fra,&countA);
    matrixB=readMatrix(rowB,colB,frb,&countB);

    Term *matrixC=(Term*)malloc(MAX_TERMS*sizeof(Term));
    mmult(matrixA,matrixB,matrixC);
    printMatrix(matrixC,fw);


    fclose(fra);
    fclose(frb);
    fclose(fw);

    

    return 0;
}
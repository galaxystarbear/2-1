#include <stdio.h>

#define MAX_TERMS 100

typedef struct{
    int coef;
    int exp;
}Term;

typedef struct{
    Term terms[MAX_TERMS];
    int n;
}Polynomial;

void readPoly(Polynomial *p){
    scanf("%d",&p->n);
    for (int i=0;i<p->n;++i){
        scanf("%d %d",&p->terms[i].coef,&p->terms[i].exp);
    }
}

Polynomial pmult(Polynomial a,Polynomial b){
    Polynomial result={0};
    int temp[MAX_TERMS]={0};

    for(int i=0;i<a.n;++i){
        for(int j=0;j<b.n;++j){
            int e_sum=a.terms[i].exp+b.terms[j].exp;
            int c_mul=a.terms[i].coef*b.terms[j].coef;
            temp[e_sum] +=c_mul;
        }
    }

    for (int e=MAX_TERMS-1;e>=0;--e){
        if(temp[e]!=0){
            result.terms[result.n].coef=temp[e];
            result.terms[result.n].exp=e;
            result.n++;
        }
    }

    return result;
}


void printPoly(Polynomial p){
    for (int i=0;i<p.n;++i) {
        int coef=p.terms[i].coef;
        int exp=p.terms[i].exp;

        if (i!=0&&coef>0)
            printf("+");
        printf("%d",coef);
        if(exp>0)
            printf("x^%d",exp);
    }
    printf("\n");
}

int main(){
    Polynomial A, B, C;

    printf("Input polynomial:\n");
    readPoly(&A);

    printf("Input polynomial:\n");
    readPoly(&B);

    C=pmult(A, B);

    printPoly(C);

    return 0;
}

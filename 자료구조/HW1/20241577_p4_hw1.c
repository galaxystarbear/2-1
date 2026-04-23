#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define max_string_size 100
#define max_pattern_size 100

void fail(char *pat,int* failure){
    int i,n=strlen(pat);
    failure[0]=-1;
    for(int j=1;j<n;j++){
        i=failure[j-1];
        while((pat[j]!=pat[i+1])&&(i>=0)){
            i=failure[i];
        }
        if(pat[j]==pat[i+1]){
            failure[j]=i+1;
        }
        else failure[j]=-1;
    }
}

int pmatch(char *string, char*pat,int *failure){
    int i=0,j=0;
    int lens=strlen(string);
    int lenp=strlen(pat);
    while(i<lens&&j<lenp){
        if(string[i]==pat[j]){
            i++;j++;
        }
        else if(j==0) i++;
        else j=failure[j-1]+1;
    }
    return((j==lenp)?(i-lenp):-1);
}


int main(){
    int failure[max_pattern_size];
    char string[30];
    scanf("%30s",string);
    char pat[30];
    scanf("%30s",pat);
    fail(pat,failure);
    int index=0;
    while(index<=strlen(string)-strlen(pat)) {
        int match_pos=pmatch(string+index,pat,failure);
        if (match_pos!=-1){
            printf("%d\n",index+match_pos);
            index+=match_pos+1;
        }
        else{
            break;
        }
    }
    
    return 0;
}
#include<stdio.h>
#include<stdlib.h>
#define MAX_SIZE 50

typedef enum {head, entry} tagfield;

typedef struct entry_node{
    int row;
    int col;
    int value;
} entry_node;

typedef struct matrix_node *matrix_pointer;

typedef struct matrix_node{
    matrix_pointer down;
    matrix_pointer right;
    tagfield tag;
    union{
        matrix_pointer next;
        struct entry_node entry;
    } u;
} matrix_node;

matrix_pointer hdnode[MAX_SIZE];
matrix_pointer hdnode_t[MAX_SIZE];

matrix_pointer new_node(){
    matrix_pointer temp=(matrix_pointer)malloc(sizeof(struct matrix_node));
    return temp;
}

matrix_pointer mread(){
    FILE* fr=fopen("input.txt","r");
    int num_rows, num_cols, num_terms, num_heads, i;
    int row,col,value,current_row;
    matrix_pointer temp, last, node;

    fscanf(fr,"%d %d %d",&num_rows,&num_cols,&num_terms);
    num_heads=(num_cols>num_rows)? num_cols:num_rows;
    
    node=new_node();
    node->tag=entry;
    node->u.entry.row=num_rows;
    node->u.entry.col=num_cols;
    node->u.entry.value=num_terms;

    if(!num_heads) node->right=node;
    else{
        for(i=0;i<num_heads;i++){//초기화
            temp=new_node();
            hdnode[i]=temp;
            hdnode[i]->tag=head;
            hdnode[i]->right=temp;
            hdnode[i]->u.next=temp;
        }
        current_row = 0;
        last = hdnode[0];

        for (i=0; i<num_terms; i++) {
            fscanf(fr,"%d %d %d", &row, &col, &value);

            if (row > current_row) { 
                last->right = hdnode[current_row];
                current_row = row; last = hdnode[row];
            }
            temp = new_node(); //현재 고려되는 노드(i번째)
            temp->tag = entry;
            temp->u.entry.row = row;
            temp->u.entry.col = col;
            temp->u.entry.value = value;

            last->right = temp;
            last = temp;
            hdnode[col]->u.next->down = temp;
            hdnode[col]->u.next = temp;
        }
        last->right=hdnode[current_row];

        for(i=0;i<num_cols;i++){//잇기
            hdnode[i]->u.next->down=hdnode[i];
        }
        for(i=0;i<num_heads;i++){//헤드들 잇기
            hdnode[i]->u.next=hdnode[i+1];
        }
        hdnode[num_heads-1]->u.next=node;
        node->right=hdnode[0];

    }
    fclose(fr);
    return node;
}

void mwrite(matrix_pointer node){
    int i;
    FILE* fw=fopen("output.txt","w");
    
    matrix_pointer temp, head=node->right;
    fprintf(fw,"%d %d %d\n",node->u.entry.row,node->u.entry.col,node->u.entry.value);

    for(i=0;i<node->u.entry.row;i++){
        for(temp=head->right;temp!=head;temp=temp->right){
            fprintf(fw,"%d %d %d\n",temp->u.entry.row,temp->u.entry.col,temp->u.entry.value);
        }
        head=head->u.next;
    }
    fclose(fw);

}

matrix_pointer mtranspose(matrix_pointer node) {
    int num_rows, num_cols, num_heads;
    matrix_pointer temp, newnode, last;

    num_rows = node->u.entry.row;
    num_cols = node->u.entry.col;
    num_heads = (num_rows > num_cols) ? num_rows : num_cols;

    for(int i=0;i<num_heads;i++){//초기화
        temp=new_node();
        hdnode_t[i]=temp;
        temp->tag=head;
        temp->right=temp;
        temp->u.next=temp;
    }

    matrix_pointer head=node->right;
    for(int i=0;i<num_rows;i++){
        for(temp=head->right;temp!=head;temp=temp->right){
            newnode=new_node();
            newnode->tag=entry;
            newnode->u.entry.row=temp->u.entry.col;
            newnode->u.entry.col=temp->u.entry.row;
            newnode->u.entry.value=temp->u.entry.value;

            last=hdnode_t[temp->u.entry.col]->right;
            if (last==hdnode_t[temp->u.entry.col]){
                hdnode_t[temp->u.entry.col]->right=newnode;
            }
            else{
                while(last->right!=hdnode_t[temp->u.entry.col])
                    last=last->right;
                last->right=newnode;
            }

            newnode->right=hdnode_t[temp->u.entry.col];
            
            hdnode_t[temp->u.entry.col]->u.next->down=newnode;
            hdnode_t[temp->u.entry.col]->u.next=newnode;
        }
        head=head->u.next;
    }

    for(int i=0;i<num_cols;i++){
        hdnode_t[i]->u.next->down=hdnode_t[i];
    }

    for(int i=0;i<num_heads-1;i++){
        hdnode_t[i]->u.next=hdnode_t[i + 1];
    }

    hdnode_t[num_heads - 1]->u.next=node;
    
    matrix_pointer a=new_node();
    a->tag = entry;
    a->u.entry.row=node->u.entry.col;
    a->u.entry.col=node->u.entry.row;
    a->u.entry.value=node->u.entry.value;
    a->right=hdnode_t[0];

    hdnode_t[num_heads - 1]->u.next=a;
    return a;

}

int main(){
    matrix_pointer temp= mread();
    matrix_pointer temp2=mtranspose(temp);
    mwrite(temp2);
    return 0;
}

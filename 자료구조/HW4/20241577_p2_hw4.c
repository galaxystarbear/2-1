#include<stdio.h>
#include<stdlib.h>
typedef struct node* tree_pointer;
typedef struct node{
    int key;
    struct node* left_child;
    struct node* right_child;
}node;

void printTree(tree_pointer root,int count){
    if(root==NULL) return;
    printf("[%d] = %d\n",count,root->key);
    printTree(root->left_child,count+1);
    printTree(root->right_child,count+1);
}

tree_pointer create(){
    tree_pointer it=(tree_pointer)malloc(sizeof(node));
    return it;
}
tree_pointer modified_search(tree_pointer tree, int num){
    tree_pointer prv;
    while(tree){
        if(num==tree->key) return NULL;
        prv=tree;
        if(num<tree->key) {
            tree=tree->left_child;
        }
        else{
            tree=tree->right_child;
        }
    }
    return prv;
}

tree_pointer it_search(tree_pointer tree, int num){
    while(tree){
        if(num==tree->key) return tree;
        if(num<tree->key) {
            tree=tree->left_child;
        }
        else{
            tree=tree->right_child;
        }
    }
    return NULL;
}

void insert(tree_pointer* root, int num){
    tree_pointer ptr, temp=modified_search(*root,num);
    if(temp||(*root)!=NULL){
        ptr=(tree_pointer)malloc(sizeof(root));
        ptr->key=num;
        ptr->left_child=ptr->right_child=NULL;
        if(*root){
            if(num<temp->key){
                temp->left_child=ptr;
            }
            else{
                temp->right_child=ptr;
            }
        }
        else{
            *root=ptr;
        }
    }
}

int main(){
    int order,num;
    tree_pointer root= create();
    printf("Binary Search Tree Operations\n");
    while(1){
        printf("\n1. Insert 2. Search 0. Quit:");
        scanf("%d",&order);
        switch(order){
            case 0:
                return 0;
            case 1:
                printf("Enter a number: ");
                scanf("%d",&num);
                insert(&root,num);
                break;
            case 2:
                printf("Search for y: ");
                scanf("%d",&num);
                if(it_search(root,num)){
                    printf("%d was FOUND in the tree.\n",num);
                }
                else{
                    printf("%d is not in the tree.\n",num);
                }
                break;
        }
        printTree(root->right_child,1);
        
    }
    return 0;
}
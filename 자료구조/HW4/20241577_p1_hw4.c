#include<stdio.h>
#include<stdlib.h>
#define HEAP_EMPTY(n)(!n)

typedef struct{
    int key;
}element;

element* create(int size){
    element* it=(element*)malloc(size*sizeof(element));
    return it;
}

void push(element item, int*n, element heap[]){
    int i=++(*n);
    while((i!=1)&&(item.key<heap[i/2].key)){
        heap[i]=heap[i/2];
        i=i/2;
    }
    heap[i]=item;
}

void printHeap(int len, element heap[]){
    for(int i=1;i<=len;i++){
        printf("[%d] = %d\n",i,heap[i].key);
    }
}

int search(int num,int len,element heap[]){
    for(int i=1;i<=len;i++){
        if(heap[i].key==num){
            return i;
        }
    }
    return 0;
}

element delete(int index, int*n,element heap[]){
    int parent,child;
    element removed, temp;
    if(HEAP_EMPTY(*n)||index>*n) return removed;

    removed=heap[index];
    temp=heap[(*n)--];

    if(index>*n+1) return removed;

    parent=index; child=parent*2;
    while(child<=*n){
        if((child<*n)&&(heap[child].key>heap[child+1].key)){
            child++;
        }
        if(temp.key<=heap[child].key) break;

        heap[parent]=heap[child];
        parent=child;
        child*=2;
    }
    heap[parent]=temp;
    return removed;
}

int main(){
    int n=0;
    int order,num;
    int new,index;
    element item;
    element* heap=create(200);
    printf("MIN Heap Operations\n");
    while(1){
        printf("\n1. Insert 2. Delete 3. Search 4. Top Priority 5. Change Priority 6. Remove Priority 0. Quit:");
        scanf("%d",&order);
        switch(order){
            case 0:
                return 0;
            case 1:
                printf("Enter a number: ");
                scanf("%d",&num);
                printf("n = ");
                scanf("%d",&n);

                item.key=num;
                push(item,&n,heap);

                printHeap(n,heap);
                break;
            case 2:
                if(num=delete(1,&n,heap).key) printf("%d was deleted from the heap.\n",num);
                printHeap(n,heap);
                break;
            case 3:
                printf("Search for y: ");
                scanf("%d",&num);
                if(index=search(num,n,heap)){
                    printf("%d was FOUND in position %d.\n",num,index);
                }
                else{
                    printf("%d is not in the heap.\n",num);
                }
                break;
            case 4:
                printf("The top priority is: %d.\n",heap[1].key);
                break;
            case 5:
                printf("Change Priority of: ");
                scanf("%d",&num);
                printf("New Priority: ");
                scanf("%d",&new);

                index=search(num,n,heap);
                heap[index].key=new;

                int parent=index/2;
                int child=index*2;
                element temp=heap[index];
                int i=index;
                if(parent>=1&& heap[index].key<heap[parent].key){
                    while(i>1&&temp.key<heap[i/2].key){
                        heap[i]=heap[i/2];
                        i/=2;
                    }
                    heap[i]=temp;
                }
                else if(child<=n){
                    int c=i*2;

                    while(c<=n){
                        if(c+1<=n&&heap[c].key>heap[c+1].key) c++;
                        if(temp.key<=heap[c].key) break;
                        heap[i]=heap[c];
                        i=c;
                        c=i*2;
                    }
                    heap[i]=temp;
                }

                printHeap(n,heap);
                break;
            case 6:
                printf("Remove Priority: ");
                scanf("%d",&num);
                if(index=search(num,n,heap)){
                    delete(index,&n,heap);
                }
                else{
                    printf("%d is not in the priority queue.\n",num);
                }
                printHeap(n,heap);
        }

    }
    return 0;
}
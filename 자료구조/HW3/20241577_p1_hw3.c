#include <stdio.h>
#include<stdlib.h>
#define compare(x,y) ((x>y)? -1: (x==y)? 0: 1)

typedef struct Node{
    int coef;
    int expon;
    struct Node* next;
} Node;

void insert(int coef_, int exp_,Node** c,Node** head){
    Node* node=(Node*)malloc(sizeof(Node));
    node->coef=coef_;
    node->expon=exp_;
    node->next=NULL;
    if((*head)==NULL){
        *head=node;
        *c=node;

        return;
    }

    if((*head)->expon<node->expon){
        node->next=(*head);
        (*head)=node;
        return;
    }

    Node* prev;
    for(Node* temp=*head;temp!=NULL;temp=temp->next){
        if(temp->expon<node->expon){
            prev->next=node;
            node->next=temp;
            return;
        }
        prev=temp;
    }

    (*c)->next=node;
    (*c)=node;
}

void pread(Node** head, int num){
    int coef,expon;
    Node* temp=NULL;
    Node* last=NULL;
    for(int i=0;i<num;i++){
        scanf("%d %d",&coef,&expon);
        temp=(Node*)malloc(sizeof(Node));
        temp->coef=coef;
        temp->expon=expon;
        
        if(*head==NULL){
            *head=temp;
            temp->next=*head;
        }
        else{
            temp->next=*head;
            last->next=temp;
        }
        last=temp;
    }
    last->next=*head;
}

void pwrite(Node* head){
    Node* temp=head;
    do{
        if(temp->expon==0&&temp->coef>0) printf(" + %d",temp->coef);
        else if(temp->expon==0) printf(" - %d",temp->coef*(-1));
        else if(temp->coef>0&&temp!=head){
            printf(" + ");
            printf("%dx^%d",temp->coef,temp->expon);
        }
        else if(temp->coef<0&&temp!=head){
            printf(" - ");
            printf("%dx^%d",temp->coef*(-1),temp->expon);
        }
        else if(temp==head){
            printf("%dx^%d",temp->coef,temp->expon);
        }
        temp=temp->next;

    }while(temp!=head);
}

Node* padd(Node* a, Node* b){
    int sum=0;
    int checkA=1, checkB=1;

    Node* tempa=a;
    Node* tempb=b;
    Node* head=(Node*)malloc(sizeof(Node));
    head->next=NULL;
    Node* tempc=head;

    do{
        switch(compare(tempa->expon,tempb->expon)){
            case -1:
                insert(tempa->coef,tempa->expon,&tempc,&head->next);
                tempa=tempa->next;
                if(tempa==a) checkA=0;
                break;
            case 0:
                sum=tempa->coef+tempb->coef;
                if(sum){
                    insert(sum,tempa->expon,&tempc,&head->next);
                }
                tempa=tempa->next;
                tempb=tempb->next;

                if(tempa==a)checkA=0;
                if(tempb==b)checkB=0;
                break;
            case 1:
                insert(tempb->coef,tempb->expon,&tempc,&head->next);
                tempb=tempb->next;
                if(tempb==b) checkB=0;
                break;
        }
    }while(checkA&&checkB);

    if(checkA){
        do{
            insert(tempa->coef,tempa->expon,&tempc,&head->next);
            tempa=tempa->next;
            if(tempa==a) checkA=0;
        }while(checkA);
    }

    if(checkB){
        do{
            insert(tempb->coef,tempb->expon,&tempc,&head->next);
            tempb=tempb->next; 
            if(tempb==b) checkB=0;
        }while(checkB);
    }


    if(head->next!=NULL) tempc->next=head->next;

    return head->next;
}

Node* psub(Node* a, Node* b){
    int sum=0;
    int checkA=1, checkB=1;
    Node* tempa=a;
    Node* tempb=b;
    Node* head=(Node*)malloc(sizeof(Node));
    Node* tempc=head;

    do{
        switch(compare(tempa->expon,tempb->expon)){
            case -1:
                insert(tempa->coef,tempa->expon,&tempc,&head->next);
                tempa=tempa->next;
                if(tempa==a) checkA=0;
                break;
            case 0:
                sum=tempa->coef-tempb->coef;
                if(sum){
                    insert(sum,tempa->expon,&tempc,&head->next);
                }
                tempa=tempa->next;
                tempb=tempb->next;
                if(tempa==a) checkA=0;
                if(tempb==b) checkB=0;
                break;
            case 1:
                insert((tempb->coef)*(-1),tempb->expon,&tempc,&head->next);
                tempb=tempb->next;
                if(tempb==b) checkB=0;
                break;
        }
    }while(checkA&&checkB);

    if(checkA){
        do{
            insert(tempa->coef,tempa->expon,&tempc,&head->next);
            tempa=tempa->next;
            if(tempa==a) checkA=0;
        }while(checkA);
    }

    if(checkB){
        do{
            insert(tempb->coef*(-1),tempb->expon,&tempc,&head->next);
            tempb=tempb->next; 
            if(tempb==b) checkB=0;
        }while(checkB);
    }
    if(head->next!=NULL) tempc->next=head->next;

    return head->next;
}

Node* pmult(Node* a, Node* b){
    int expon_sum=0,found=0;

    Node* tempa=a;
    Node* tempb=b;
    Node* c=(Node*)malloc(sizeof(Node));
    c->next=NULL;
    Node* tempc=c;
    Node* cir;

    do{
        tempa=a;
        do{
            cir=c->next;
            found=0;
            expon_sum=tempa->expon+tempb->expon;
            while(cir!=NULL){
                if(cir->expon==expon_sum){
                    cir->coef+=tempa->coef*tempb->coef;
                    found=1;
                    break;
                }
                cir=cir->next;
            }

            if(!found){
                insert(tempa->coef*tempb->coef,expon_sum,&tempc,&c->next);
            }

            tempa=tempa->next;

        }while(tempa!=a);

        tempb=tempb->next;

    }while(tempb!=b);

    if(c->next!=NULL) tempc->next=c->next;

    return c->next;

}


int eval(Node* a,int x){
    Node* temp=a;
    int sum=0;
    int multiplier=1,check=1;
    do{
        multiplier=1;
        for(int i=0;i<temp->expon;i++){
            multiplier*=x;
        }
        sum+=temp->coef*multiplier;
        temp=temp->next;
        if(temp==a)check=0;
    }while(check);

    return sum;
}
Node* avail;

void perase(Node** a){
    Node* head=*a;
    Node* point=head->next;
    
    while(point!=head){
        Node* temp=point;
        point=point->next;
        temp->next=avail;
        avail=temp;
    }

    head->next=avail;
    avail=head;
    *a=NULL;
}


int main(){
    int numA, numB;
    Node* a=NULL;
    Node* b=NULL;
    Node* node=malloc(sizeof(Node));
    int i, order,x;
    printf("Enter number of terms in polynomial A: ");
    scanf("%d",&numA);
    printf("Enter terms for A(coef exp):\n");
    pread(&a,numA);

    printf("Enter number of terms in polynomial B: ");
    scanf("%d",&numB);
    printf("Enter terms for B(coef exp):\n");
    pread(&b,numB);


    while(1){
        printf("\n\nChoose operation:\n1. Addition\n2. Subtraction\n3. Multiplication\n4. Evaluation\n5. Quit\n");
        printf("Enter choice: ");
        scanf("%d",&order);
        switch(order){
            case 1:
                printf("Result: ");
                pwrite(padd(a,b));
                break;
            case 2:
                printf("Result: ");
                pwrite(psub(a,b));
                break;
            case 3:
                printf("Result: ");
                pwrite(pmult(a,b));
                break;
            case 4:
                printf("Enter x value: ");
                scanf("%d",&x);
                printf("A(%d) = %d\n",x,eval(a,x));
                printf("B(%d) = %d\n",x,eval(b,x));
                break;
            case 5:
                perase(&a);
                perase(&b);
                printf("Good Bye\n");
                return 0;
        }
    }
}
#include<iostream>
using namespace std;

class node {
public:
    int info;
    node*next;
};
node* front=NULL;
node*rear=NULL;

void enqueue(int item){
    node*n=new node();
    n->info=item;
    n->next=NULL;
    if(front==NULL){
        front=rear=n;
    }
    else{
        rear->next=n;
        rear=n;
    }
}
int dequeue(){
 
    if(front==NULL){
        cout<<"underflow!\n";
        return 0;
    }
    else{
        int item=front->info;
        node*d=front;
        front=front->next;
        delete d;
        return item;
    }
}
void peek(){
    if(front==NULL){
        cout<<"\nempty\n";
}
else{
    cout<<endl<<front->info<<endl;
}
}
void isempty(){
    if(front==NULL){
        cout<<"\nempty list\n";
    }
    else{
        cout<<"\nnot empty\n";
    }
}
void display(){
    if(front!=NULL){
        node*t=front;
        while(t!=NULL){
            cout<<endl<<t->info;
            t=t->next;
        }

    }
}
main(){
    isempty();
    enqueue(23);
    enqueue(445);
   enqueue(235);
   isempty();
   display();
   cout<<endl<<"deleted:"<<dequeue();
   display();

}
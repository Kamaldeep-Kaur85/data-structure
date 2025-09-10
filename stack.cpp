#include<iostream>
using namespace std;

class node{
     public:
        int info;
        node* next;
};
node *top=NULL;
void push(int item){
    node* n=new node();
    n->info=item;
    if (top==NULL){
        top=n;
    }
    else{
        n->next=top;
        top=n;
    }
}
int pop(){
    if (top==NULL){
        cout<<"underflow";
        return 0;
    }
    else{
        int item=top->info;
        node*t=top;
        top=top->next;
        delete t;
        return item;
    }
}
void peek(){
    if(top==NULL)
        cout<<"empty"<<endl;
    else
        cout<<top->info<<endl;
}
void isempty(){
    if(top==NULL){
        cout<<"empty\n";
    }
    else{
        cout<<"not empty\n";
    }
}
void display(){
    if (top==NULL){
        cout<<"\nempty\n";
    }
    else{
        node* t=top;
        while(t!=NULL){
            cout<<t->info<<endl;
            t=t->next;
        }
    }
}
main(){
    isempty();
    push(12);
    push(14);
    push(124);
    push(123);
    push(34);
    cout<<"\n deleting"<<pop()<<endl;
    peek();
    display();
}

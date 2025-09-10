#include<iostream>
using namespace std;
int  push(int s[],int n,int *top,int item){
    *top=*top+1;
    if (*top==n){
        cout<<"overflow!";
        return 0;
    }
    else{
        s[*top]=item;
        return 0;
    }
}
int pop(int s[],int n,int *top){
    if(*top==-1){
        cout<<"underflow";
        return 0;
    }
    else{
        int item=s[(*top)--];
        return item;
    }
}
void peek(int s[],int n,int *top){
    if(*top==-1){
        cout<<"empty file!";
     
    }
    else{
        for(int i=*top;i>=0;i--){
        cout<<endl<<s[i];
    }}
}
int main(){
    
    int n,top=-1;
    cout<<"enter size:";
    cin>>n;
    int stack[n];
    push(stack,n,&top,4);
    push(stack,n,&top,34);
    push(stack,n,&top,42);
    pop(stack,n,&top);
    push(stack,n,&top,14);
    peek(stack,n,&top);
    return 0;
}
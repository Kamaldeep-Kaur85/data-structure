#include<iostream>
using namespace std;
class node{
    public:
        int info;
        node* next;
};
//insertion at beginning
void beg_insert(node **head,int item ){
    node *n=new node();
    n->info=item;
    n->next=NULL;
    if(*head==NULL){
        *head=n;
    }
    else{
        n->next=*head;
        *head=n;
    }

}
//insertion at given position
void insert_Pos(node** head, int data, int pos) {
    node* n = new node();
    n->info = data;
    n->next = NULL;
    int count=1;
    if (pos == 1) {
        n->next = *head;
        *head = n;
        return;
    }
   else {
        node *t=*head;
        while(t!=NULL){
            if(count==pos-1){
                break;
            }
            t=t->next;
            count++;
        }
    if (t==NULL) {
        cout << "Position out of range!" << endl;
        delete n;
        return;
    }
    n->next = t->next;
    t->next = n;
}}
//insertion at end
void end_insert(node **head,int item){
    node* n=new node();
    n->info=item;
    n->next=NULL;
    if(*head==NULL){
        *head=n;
    }
    else{
        node* t=*head;
        while(t->next!=NULL){
            t=t->next;
        }
        t->next=n;
    }
}
//display all keys
void display(node *head){
    node *t=head;
    if(head=NULL){
        cout<<"empty";
    }
    else{
    while(t!=NULL){
        cout<<t->info<<"    ";
        t=t->next;    }}
}
//deletion at beginning
int beg_del(node**head){
    int item;
    node *t;
    if(*head=NULL){
        cout<<"empty";
        return 0;
    }
    else{
        t=*head;
        *head=(*head)->next;
        delete t;
    }
    return item;
}
//deletion of given key
void del(node **head,int item){
    node* t,*pre;
    if(*head==NULL){
        cout<<"empty";
    }
    else if((*head)->info==item){
        t=*head;
        *head=(*head)->next;
        delete t;
    }
    else{
        t=*head;
        pre=*head;
        while(t!=NULL){
            if(t->info==item){
                pre->next=t->next;
                delete t;
                break;}
            pre=t;
            t=t->next;
    }
    }
}
//deletion at specific pos
void del_Pos(node**head, int pos) {
int count=1;
    if (*head == NULL) {
        cout << "List is empty!\n";
        return;
    }
    node* t = *head;
    if (pos == 1) {
        *head = (*head)->next;
        delete t;
        return;
    }
   else {
        while(t!=NULL){
            if(count==pos-1){
                break;
            }
            t=t->next;
            count++;
        }
    if (t == NULL || t->next == NULL) {
        cout << "Position out of range!\n";
        return;
    }
    node* d = t->next;
    t->next = d->next;

    delete d;}}
// Function to reverse linked list
void reverse(node * *head) {
    node* prev = NULL;
    node* curr = *head;
    node* next = NULL;
    while (curr != NULL) {
        next = curr->next;  
        curr->next = prev;   
        prev = curr;        
        curr = next;       
    }
    *head = prev; 
}
//search for key
void search(node* head,int item){
    int i=0;
    node * t=head;
    while(t!=NULL){
        i+=1;
        if(t->info==item){
            cout<<"item found at pos: "<<i;
            break;
        }
        t=t->next;
    }
}

int main(){
    node *head=NULL;
    beg_insert(&head,98);
    beg_insert(&head,67);
    end_insert(&head,100);
    end_insert(&head,12);
    insert_Pos(&head,234,3);
    display(head);
    cout<<endl;
    del(&head,67);
    del(&head,12);
    del(&head,3);
   search(head,100);
   reverse(&head);
    display(head);

}
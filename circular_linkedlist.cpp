#include <iostream>
using namespace std;
class node{
    public:
    int info;
    node*next;
};
node *head=NULL;
node *rear=NULL;
//insertion at end
void end_insert(int item){
    node*n=new node();
    n->info=item;
    n->next=NULL;
    if (head==NULL){
        head=n;
        rear=n;
        rear->next=head;
    }
    else {
        n->next=head;
        rear->next=n;
        rear=n;
    }
}
//insertion at beginning
 void beg_insert(int item){
    node*n=new node();
    n->info=item;
    n->next=NULL;
    if (head==NULL){
        head=n;
        rear=n;
        rear->next=head;
    }
    else {
        n->next=head;
        head=n;
        rear->next=head;
    }}
    //display all element
void display(){
    if (head==NULL){
        return;
    }
    else{
        node*t=head->next;
        cout<<head->info;
        while(t!=head){
            cout<<endl<<t->info;
            t=t->next;
        }
    }
}
//deletion of given key
void kdelete(int key){
  if(head==NULL)  {
      cout<<"\n empty!\n";
  }
  else{
      node *pre=head;
      node *t=head->next;
      if(head->info==key){
          head=head->next;
          rear->next=head;
          delete pre;
      }
      
      else{
          while(t!=head){
              if(t->info==key){
                  pre->next=t->next;
                  if(t==rear){
                      rear=pre;
                  }
                  delete t;
                  return;
              }
          }
          if(t==head){
              cout<<"\nnot found";
          }
      }
  }
}
int main() {
    // Write C++ code here
     end_insert(56);
     end_insert(45);
     end_insert(67);
     end_insert(456);
     beg_insert(156);
     beg_insert(89);
     display();
     kdelete(67);
     display();

    return 0;
}


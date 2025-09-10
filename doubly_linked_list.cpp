
#include<iostream>
using namespace std;
class node{
    public:
        int info;
        node* next;
        node* pre;
};
node*head=NULL;
//insertion at given position
void pos_insert(int item,int pos){
    int count=0;
    node*n=new node();
    n->info=item;
    n->next=n->pre=NULL;
    if(head==NULL){
        head=n;
    }
    if (pos==1){
        n->next=head;
        head->pre=n;
        head=n;
        return;
    }
    else{
        count=2;
        node *t=head->next;
        while(t->next!=NULL){
            if( count!=pos){
                break;
            }
            t=t->next;
            count++;
        }
      if(t==NULL){
            cout<<"\npos is out of range\n";
        }  
        else if(count==pos && t->next==NULL){
            n->pre=t;
            t->next=n;
        }
        else{
            n->pre=t->pre;
            n->next=t;
            t->pre->next=n;
            t->pre=n;

        }
        
}}
//insertion at beginning
void beg_insert(int item){
    node*n=new node();
    n->info=item;
    n->next=n->pre=NULL;
    if(head==NULL){
        head=n;
    }
    else{
        head->pre=n;
        n->next=head;
        head=n;
    }
}
//display all element
void display(){
    node *t=head;
    while(t!=NULL){
        cout<<t->info<<endl;
        t=t->next;
    }
}
//insertion at end
void end_insert(int item){
    node*n=new node();
    n->info=item;
    n->next=n->pre=NULL;
    if(head==NULL){
        head=n;
    }
    else{
        node *t=head;
        while(t->next!=NULL){
            t=t->next;
        }
        n->pre=t;
        n->next=NULL;
        t->next=n;
    }
}
//insertion before given value
void pre_insert(int item,int val){
    node*n=new node();
    n->info=item;
    n->next=n->pre=NULL;
    if(head==NULL){
        head=n;
    }
    else{
        node * t=head;
        while(t->info!=val && t->next!=NULL){
            t=t->next;
        }
        if(t==NULL){
            cout<<"value not found"<<endl;
        }
        if(t->pre==NULL){
            n->next=t;
            t->pre=n;
            head=n;
        }
        else{
               n->next=t;
               n->pre=t->pre;
             t->pre->next=n;
             t->pre=n;

        }}}
//insertion next of given value
void next_insert(int item, int val){
     node*n=new node();
    n->info=item;
    n->next=n->pre=NULL;
    if(head==NULL){
        head=n;
    }
    else{
        node * t=head;
        while(t->info!=val && t!=NULL){
            t=t->next;
        }
        if(t==NULL){
            cout<<"value not found\n";
        }
        else{
            n->next=t->next;
            if(t->next!=NULL){
            t->next->pre=n;}
            t->next=n;
            n->pre=t;
        }}
}
//forward traverse
void forward_traverse(){
    node *t=head;
    cout<<endl;
    while(t!=NULL){
        cout<<" "<<t->info;
        t=t->next;
    }
    cout<<endl;
}
//reverse traverse
void reverse_traverse(){
    node *t=head;
    if(head==NULL){
        return;
    }
    while(t->next!=NULL){
        t=t->next;
    }
    while(t!=NULL){
        cout<<" "<<t->info;
        t=t->pre;
    }

}

//deletion at beginning
int beg_del(){
    int item;
    if(head==NULL){
        cout<<"empty list";
        return 0;
    }
    else{
        item=head->info;
        node* t=head;
        head->next->pre=NULL;
        head=head->next;
        delete t;
        return item;
    }
}
//deletion at ending
int end_del(){
    int item;
    if(head==NULL){
        cout<<"empty\n";
        return 0;
    }
    else {
        node *t=head;
        while(t->next!=NULL){
            t=t->next;
        }
        item=t->info;
        t->pre->next=NULL;
        delete t;
        return item;
    }
}
//deletion previous from given value
int pre_del(int val){
    int item;
    if(head==NULL){
        cout<<"empty\n";
        return 0;
    }
    else {
        node *t=head;
        while(t!=NULL){
            if(t->info==val){
                break;
            }
            t=t->next;
        }
        if(t==NULL){
            cout<<"value not found\n";
            return 0;
        }
        if(t->pre==NULL){
            cout<<"no item before given value:";
            return 0;
        }
        else{
            node *d=t->pre;
            item=d->info;
            if(d->pre==NULL){
                t->pre=NULL;
                head=head->next;
                delete d;
                return item;
            }
            d->pre->next=d->next;
            t->pre=d->pre;
            delete d;
            return item;
        }
}}
//deletion of next element of given value
int next_del(int val){
    int item;
    if(head==NULL){
        cout<<"empty\n";
        return 0;
    }
    else {
        node *t=head;
        while(t!=NULL){
            if(t->info==val){
                break;
            }
            t=t->next;
        }
        if(t==NULL){
            cout<<"value not found\n";
            return 0;
        }
        if(t->next==NULL){
            cout<<"no item after given value";
            return 0;
        }
        else{
            node *d=t->next;
            item=d->info;
            if(d->next==NULL){
                t->next=NULL;
                delete d;
                return item;
            }
            d->next->pre=d->pre;
            t->next=d->next;
            delete d;
            return item;
        }
}}
//deletion at specific position
int del_pos(int pos){
    int count=1;
    int item;
    if(head==NULL){
        cout<<"empty\n";
        return 0;
    }
    else {
        node *t=head;
        while(t!=NULL){
            if(count==pos){
                break;
            }
            t=t->next;
            count++;
        }
        if(t==NULL){
            cout<<"out of limit";
            return 0;
        }
        else{
            item=t->info;
        if(t->next==NULL){
            t->pre->next=NULL;
            delete t;
            return item;
        }
        if(t->pre==NULL){
                t->next->pre=NULL;
                head=head->next;
                delete t;
                return item;
            }
        else{
            t->pre->next=t->next;
            t->next->pre=t->pre;
            delete t;
            return item;
        }
        }
    
}}

int main(){
    beg_insert(100);
    beg_insert(200);
    end_insert(123);
    pre_insert(34,200);
    next_insert(234,200);
    pos_insert(1245,4);
    pos_insert(1234,1);
    pos_insert(12309,7);
    pos_insert(432,8);
    display();
    forward_traverse();
    reverse_traverse();
    return 0;
}
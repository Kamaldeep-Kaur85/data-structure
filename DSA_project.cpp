#include<iostream>
#include<iomanip>
using namespace std;
//customer class holds customer data
class customer {
    private:
        int id;
        string name;
        string email_id;

        unsigned long long mobno;
    public:
    //function to set details of customer
        void set(int cid,unsigned long long m,string n,string eid){
            id=cid;
            name=n;
            email_id=eid;
            mobno=m;

        }
     //function to display customer's data
        void display(){
            cout<<setw(20)<<id<<setw(20)<<name<<setw(20)<<mobno<<setw(20)<<email_id<<setw(20)<<endl;

        }
        friend int find_customer(int cust_id);
        friend void delete_customer(int cust_);
};
// class list node to manage data of customer
class listnode{
    public:
        customer list;
        listnode* pre;
        listnode* next;
};
listnode *customers;                  //head of  link list having customer data
int find_customer(int cust_id){        //search for customer through customer id
    listnode* temp=customers;
    if(customers==NULL){
        cout<<"not found!"<<endl;
       return 0;
    }
    else
     {   while (temp!=NULL){
            if( temp->list.id==cust_id){
                temp->list.display();
                return 1;
            }
            temp=temp->next;
       }  }
    return 0;
}
int count;        //counter to manage customer id
//function to create new  customer 
void new_customer(int id,unsigned long long mobno,string name,string emlid){
    listnode *l=new listnode();
    l->next=NULL;
    l->pre=NULL;
    l->list.set(id,mobno,name,emlid);
    if(customers==NULL){
        customers=l;
        count=1;
    }
    else{
        l->next=customers;
        l->next->pre=l;
        customers=l;
        count+=1;
    }
    cout<<"customer id:"<<count;
}
//function to display all customers
void display_customer(){
    listnode *l=customers;
    cout<<endl;
    cout<<endl<<setw(20)<<"id"<<setw(20)<<"name"<<setw(20)<<"mobno"<<setw(20)<<"email_id"<<setw(20)<<endl;   
     while(l!=NULL){
        l->list.display();
        cout<<endl;
        l=l->next;
    }
}
//function to delete cutomer by id
void delete_customer(int cust_id)
{
    listnode * temp=customers;
    if(customers==NULL){
        cout<<"id not found!!!"<<endl;
    }
    else{
        while(temp!=NULL){
            if(temp->list.id==cust_id){
                listnode *d=temp;
                if (temp->pre==NULL){
                    temp->next->pre=NULL;
                    temp=temp->next;
                }                
                else if(temp->next==NULL){
                    temp->pre->next=NULL;
                }
                else 
                {   temp->pre->next=temp->next;
                    temp->next->pre=temp->pre; 
                }
                delete d;
                break;
            }
            temp=temp->next;
        }
        cout<<endl<<"deleted successfully!"<<endl;
    }
}
//class product for binry search tree
class product{
    public:
        string pname;
        float price;
        int quantity;
        product* left;
        product *right;
        //function to display product info
        void visit(){
            cout<<"product name:"<<pname<<endl<<"price:"<<price<<endl<<endl;
        }
    };
    product *root=NULL;       //root of the product BST
    //function for in order display products
void view_products(product* root){
    if(root!=NULL){
    root->visit();
    view_products(root->left);
    view_products(root->right);}

}
//function to search product
void search_product(product* root,string product_name)
{
    if(root==NULL){
         cout<<"product not found!\n";
       
    }
    else if(root->pname==product_name){
        cout<<"product:"<<root->pname<<endl<<"price:"<<root->price<<endl<<"quantity:"<<root->quantity<<endl;
    
    }
    else if(root->pname>product_name){
       search_product(root->left,product_name);
    }
    else {
        search_product(root->right,product_name);
    }
}
//adding new product to increasing quantity
product* new_product(product*root,string product_name,float price,int qty){
    product*n=new product;
    n->pname=product_name;
    n->price=price;
    n->quantity=qty;
    n->left=n->right=NULL;
    if(root==NULL){
        n->quantity=1;
        return n; 
    }
    if(root->pname==product_name){
        (root->quantity)++;
        return root;
    }
    if(root ->pname>product_name){
        if(root->left==NULL){
            root->left=n;
        }
        else{
            root->left=new_product(root->left,product_name,price,qty);
        }
    }
    if(root->pname<product_name){
        if(root->right==NULL){
            root->right=n;
        }
        else{
            root->right=new_product(root->right,product_name,price,qty);
        }
    }
    return root;
    }
    product* product_ordered(product*root,string product_name,int qty){
        if(root==NULL){
            return NULL; 
        }
        if(root->pname==product_name && root->quantity>0){
            if (root->quantity>=qty)
                (root->quantity)=(root->quantity)-qty;
            else 
                root->quantity=0;
            return root;
        }
        if(root->pname>product_name && root->left!=NULL){
                root->left=product_ordered(root->left,product_name,qty);
                return root;
            
        }
        if(root->pname<product_name && root->right!=NULL){
                root->right=product_ordered(root->right,product_name,qty);
                return root;
        }
        return root;
        }

class order {
private:
    int ordr_id;
    int cust_id;
    string product[100];
    int qty[100];
    int product_count;
public:
    void set(int oid, int n,int custid) {
        ordr_id = oid;
        cust_id=custid;
        product_count = n;
        cout << "Enter " << n << " product, one per line:\n";
        for (int i = 0; i < n; i++) {
            cout << "Product " << i + 1 << ": ";
            cin>>product[i];
            cout<<"quantity:";
            cin>>qty[i];
            root=product_ordered(root,product[i],qty[i]);
            
        }
    }

    void display() {
        cout << "\nOrder ID: " << ordr_id << endl;
        cout << "Products: ";
        for (int i = 0; i < product_count; i++) {
            cout << product[i] << " "<<endl;
            cout<<qty[i]<<endl;
        }
        cout << endl;
    }
    friend void my_orders(int cust_id);
};

class orderlist {
public:
    order detail;
    orderlist* next;
};
orderlist* front = NULL;
orderlist* rear = NULL;
int ord=0;
void enqueue( int order_id, int n,int cust_id) {
    orderlist* newOrder = new orderlist();
    newOrder->detail.set(order_id, n,cust_id);
    newOrder->next = NULL;
    if (front == NULL) {
        front = rear = newOrder;
        ord=1;
    } else {
        rear->next = newOrder;
        rear = newOrder;
        ord+=1;
    }}


void order_recieved(){
    orderlist* temp=front;
    if(front==NULL){
        cout<<"no pending order !"<<endl;
    }
    else {
        front=front->next;
        delete temp;
        cout<<"done!"<<endl;
    }
}
void displayOrders() {
    orderlist* temp = front;
    while (temp != NULL) {
        temp->detail.display();
        temp = temp->next;
    }
}
void my_orders(int customer_id){
    if(front==NULL){
        cout<<"no order"<<endl;
    }
    else{
        orderlist* temp = front;
        while (temp != NULL){
            if(temp->detail.cust_id==customer_id){
                temp->detail.display();
            }
            temp=temp->next;
        }
    }
}
class node{
    public:
        string product;
        int customer_id;
        node*next;
        node*pre;
};
node*cart;
void add_to_cart(string new_product,int cust_id){
    node *n=new node();
    n->product=new_product;
    n->customer_id=cust_id;
    n->next=n->pre=NULL;
    if(cart==NULL){
        cart=n;
    }
    else{
        n->next=cart;
        cart->pre=n;
        cart=n;
    }
}
void remove_from_cart(string product_to_remove,int id){
    node *p=cart;
    if(cart==NULL){
        cout<<"no item in cart:";
    }
    else{
    while(p!=NULL){
        if(p->product==product_to_remove && p->customer_id==id){
                node *temp=p;
                if(p->pre==NULL){
                    p->next->pre=NULL;
                    p=p->next;
                                        }
                else if(p->next==NULL){
                    p->pre->next=NULL;
                }
                else{
                p->pre->next=p->next;
                p->next->pre=p->pre;
                }
                delete temp;
                break;
        }
        p=p->next;
    }  delete p;
}}
void products_in_cart(int cust_id){
    node*p=cart;
    if(cart==NULL){
        cout<<"no product in cart"<<endl;
    }
    else{
        cout<<endl<<"products in cart:";
        while(p!=NULL){
            if(p->customer_id==cust_id){
            cout<<p->product<<endl;   
        }
        p=p->next;
    }
    }
}
int main() {
    root=new_product(root,"adaptor",100.0,400);
    root=new_product(root,"jeans",234,500);
    root=new_product(root,"t-shirt",234,500);
    root=new_product(root,"remote",234,400);
    root=new_product(root,"mouse",100.0,450);
    root=new_product(root,"pen",23,600);
    root=new_product(root,"brush",23.0,300);
    root=new_product(root,"book",200.0,120);

    int customer_id,choice;
    string name,product,r="y";
    unsigned long long mobile_no;
    string email_id;
    cout<<"1.create new account? "<<endl<<"2.place order "<<endl<<"3.show pending orders."<<endl<<"4.add to cart"<<endl<<"5.remove from cart"<<endl<<"6.delete my account"<<endl<<"7.search product"<<endl<<"8.i have recieved my order"<<endl<<"9.products in my cart:"<<endl<<"10.diaplay all customers"<<endl<<"11.want to see my profile"<<endl<<"12.view products"<<endl;
    while (r=="y"){

    cout<<endl<<"enter choice:";
    cin>>choice;
    switch (choice){
        case 1:
            cout<<endl<<"name:";
            cin>>name;
            cout<<"mobile number:";
            cin>>mobile_no;
            cout<<"email id:";
            cin>>email_id;
            new_customer(count+1,mobile_no,name,email_id);
            break;
        case 2:
            int totalOrders;
            cout << "Enter number of orders to place: ";
            cin >> totalOrders;
            cout<<"enter customer id:";
            cin>>customer_id;
            if( find_customer(customer_id)){
                
            for (int i = 0; i < totalOrders; i++) {
                int numProducts;
                cout << "\nOrder #" << i+ 1 << " - Enter number of products: ";
                cin >> numProducts;
                enqueue( ord + 1, numProducts,customer_id);
            }}
            else{
                cout<<"\nid not found!"<<endl; 
             }
            break;
        case 3:
            int customer_id;
            cout<<"enter customer id:";
            cin>>customer_id;
            if( find_customer(customer_id)){
            my_orders(customer_id);}
            else{
                cout<<"\nid not found!"<<endl; 
             }
            break;
        case 4:
            cout<<"enter product name:";
            cin>>product;
            cout<<endl<<"customer id:";
            cin>>customer_id;
            if( find_customer(customer_id) ){
                add_to_cart(product,customer_id);}
            else{
                cout<<"\nnot able to add product!"<<endl; 
             }
            break;
        case 5:
            cout<<"enter customer id:";
            cin>>customer_id;
            cout<<"enter product to remove:";
            cin>>product;
            if( find_customer(customer_id)){
                remove_from_cart(product,customer_id);
            }
            else{
                cout<<endl<<"id not found!"<<endl;
            }
            break;
        case 6:
            cout<<"enter customer id:";
            cin>>customer_id;
            if( find_customer(customer_id)){
            delete_customer(customer_id);}
            else{
               cout<<"\nid not found!"<<endl; 
            }
            break;
        case 7:
            cout<<"enter product:";
            cin>>product;
            search_product(root,product);
            break;
        case 8:
            order_recieved();
            break;
        case 9:
            cout<<"enter customer id:";
            cin>>customer_id;
            if( find_customer(customer_id)){
            products_in_cart(customer_id);}
            else{
                cout<<"\nid not found!"<<endl; 
             }
            break;
        case 10:
             display_customer();
             break;
        case 11:
             cout<<"enter customer id:";
             cin>>customer_id;
             find_customer(customer_id);
             break;
        default:
            view_products(root);
            break;       
    }
    cout<<endl<<"want to do more operations? y/n:";
    cin>>r;
}
        return 0;

}

#include <iostream>
using namespace std;
class node
{
public:
    int info;
    node *left;
    node *right;
    void visit()
    {
        cout << info << "    ";
    }
};
node *root = NULL;
//insertion
node *insert(node *root, int item)
{
    node *n = new node();
    n->left = n->right = NULL;
    n->info = item;
    if (root == NULL)
    {
        root = n;
        return root;
    }
    else if (root->info < item)
    {
        if (root->right == NULL)
        {
            root->right = n;
            return root;
        }
        else
        {
            root->right = insert(root->right, item);
        }
    }
    else if (root->info > item)
    {
        if (root->left == NULL)
        {
            root->left = n;
            return root;
        }
        else
        {
            root->left = insert(root->left, item);
        }
    }
    return root;

}
//inorder
void inorder(node *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        root->visit();
        inorder(root->right);
    }
}
//postorder
void postorder(node *root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        root->visit();
    }
}
//preorder
void preorder(node *root)
{
    if (root != NULL)
    {
        root->visit();
        preorder(root->left);
        preorder(root->right);
    }
}
//deletion
node* deletetree(node* root, int item) {
    if (root == NULL) {
        cout << "empty" << endl;
        return NULL;
    }
    if (item < root->info) {
        root->left = deletetree(root->left, item);
    } 
    else if (item > root->info) {
        root->right = deletetree(root->right, item);
    } 
    else { 

        if (root->left == NULL && root->right == NULL) {
            delete root;
            return NULL;
        }
        else if (root->left == NULL) {
            node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL) {
            node* temp = root->left;
            delete root;
            return temp;
        }
        else {
            node* par = root;
            node* last = root->left;
            while (last->right != NULL) {
                par = last;
                last = last->right;
            }
            root->info = last->info; 

            if (par->right == last)
                par->right = deletetree(par->right, last->info);
            else
                par->left = deletetree(par->left, last->info);
        }
    }
    return root;
}
//searching
void searching(node*root, int item){
    if(root==NULL){
        cout<<"\nempty\n";
    }
    else if(root->info==item){
        cout<<"\n item found\n";
    }
    else if(item<root->info){
        if(root->left==NULL){
            cout<<"\nitem not found\n";
            return;
        }
        searching(root->left,item);
    }
    else{
         if(root->right==NULL){
            cout<<"\nitem not found\n";
            return;
        }
        searching(root->right,item);
    }
}
//display
void display(node* root){
    if(root!=NULL){
    display(root->left);
    cout<<root->info<<endl;
    display(root->right);
}}

int main()
{
    root = insert(root, 5);
    root = insert(root, 34);
    root = insert(root, 1);
    root = insert(root, 2);
    root = insert(root, 13);
    root = insert(root, 4);
     cout<<"\npretorder\n";
    preorder(root);
    root=deletetree(root,4);
    cout<<"\npostorder\n";
    postorder(root);
    searching(root,5);
}

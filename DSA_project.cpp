#include <iostream>
#include <iomanip>
using namespace std;
// customer class holds customer data
class customer {
private:
    int id;
    string name;
    string email_id;
    unsigned long long mobno;

public:
    void set(int cid, unsigned long long m, string n, string eid) {
        id = cid;
        name = n;
        email_id = eid;
        mobno = m;
    }

    void display() {
        cout << left << setw(10) << id 
             << setw(20) << name 
             << setw(15) << mobno 
             << setw(25) << email_id << endl;
    }

    // Getting the ID for logical checks in other functions
    int getId() { return id; }

    friend int find_customer(int cust_id);
    friend void delete_customer(int cust_id);
};

struct listnode {
    customer list;
    listnode *pre = NULL;
    listnode *next = NULL;
};

// Global management variables
listnode *customers = NULL; 
int last_assigned_id = 0; 

// --- FIXED: Find Customer ---
int find_customer(int cust_id) {
    listnode *temp = customers;
    while (temp != NULL) {
        if (temp->list.getId() == cust_id) {
            temp->list.display();
            return 1;
        }
        temp = temp->next;
    }
    cout << "Customer ID " << cust_id << " not found!" << endl;
    return 0;
}

// --- FIXED: New Customer (Proper ID handling) ---
void new_customer(unsigned long long mobno, string name, string emlid) {
    listnode *l = new listnode();
    last_assigned_id++; // Always unique
    l->list.set(last_assigned_id, mobno, name, emlid);
    
    if (customers == NULL) {
        customers = l;
    } else {
        l->next = customers;
        customers->pre = l;
        customers = l;
    }
    cout << "Account created! Your Customer ID is: " << last_assigned_id << endl;
}

// function to delete cutomer by id
void delete_customer(int cust_id) {
    listnode *temp = customers;
    while (temp != NULL) {
        if (temp->list.getId() == cust_id) {
            // If it's the head node
            if (temp == customers) {
                customers = temp->next;
                if (customers != NULL) customers->pre = NULL;
            } 
            // If it's a middle or end node
            else {
                if (temp->pre != NULL) temp->pre->next = temp->next;
                if (temp->next != NULL) temp->next->pre = temp->pre;
            }
            
            delete temp;
            cout << "Customer " << cust_id << " deleted successfully!" << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Error: ID not found." << endl;
}
// class product for binry search tree
class product {
public:
    string pname;
    float price;
    int quantity;
    product *left;
    product *right;

    // Constructor for easier allocation
    product(string name, float prc, int qty) {
        pname = name;
        price = prc;
        quantity = qty;
        left = right = NULL;
    }

    void visit() {
        cout << left << setw(15) << pname << setw(10) << price << setw(10) << quantity << endl;
    }
};

product *root = NULL;

void view_products(product *root) {
    if (root != NULL) {
        view_products(root->left);
        root->visit();
        view_products(root->right);
    }
}
// function to search product
void search_product(product *root, string product_name) {
    if (root == NULL) {
        cout << "Product not found!\n";
    } else if (root->pname == product_name) {
        cout << "Product: " << root->pname << "\nPrice: " << root->price << "\nQuantity: " << root->quantity << endl;
    } else if (root->pname > product_name) {
        search_product(root->left, product_name);
    } else {
        search_product(root->right, product_name);
    }
}
// adding new product to increasing quantity
product* new_product(product* root, string name, float price, int qty) {
    if (root == NULL) return new product(name, price, qty);

    if (name == root->pname) {
        root->quantity += qty;
    } else if (name < root->pname) {
        root->left = new_product(root->left, name, price, qty);
    } else {
        root->right = new_product(root->right, name, price, qty);
    }
    return root;
}
product *product_ordered(product *root, string product_name, int qty) {
    if (root == NULL) return NULL;

    if (root->pname == product_name) {
        if (root->quantity >= qty)
            root->quantity -= qty;
        else {
            cout << "Insufficient stock for " << product_name << ". Setting to 0." << endl;
            root->quantity = 0;
        }
        return root;
    }
    if (root->pname > product_name)
        root->left = product_ordered(root->left, product_name, qty);
    else
        root->right = product_ordered(root->right, product_name, qty);
    
    return root;
}

// --- ORDER SYSTEM (Queue) ---
class order {
private:
    int ordr_id;
    int cust_id;
    string product_names[100];
    int qty[100];
    int product_count;

public:
    void set(int oid, int n, int custid) {
        ordr_id = oid;
        cust_id = custid;
        product_count = n;
        for (int i = 0; i < n; i++) {
            cout << "Product " << i + 1 << " name: ";
            cin >> product_names[i];
            cout << "Quantity: ";
            cin >> qty[i];
            root = product_ordered(root, product_names[i], qty[i]);
        }
    }

    void display() {
        cout << "\nOrder ID: " << ordr_id << " | Customer ID: " << cust_id << endl;
        for (int i = 0; i < product_count; i++) {
            cout << "- " << product_names[i] << " (Qty: " << qty[i] << ")" << endl;
        }
    }
    
    int get_cust_id() { return cust_id; }
};

class orderlist {
public:
    order detail;
    orderlist *next;
};

orderlist *front = NULL, *rear = NULL;
int order_counter = 0;

void enqueue(int n, int cust_id) {
    orderlist *newOrder = new orderlist();
    order_counter++;
    newOrder->detail.set(order_counter, n, cust_id);
    newOrder->next = NULL;

    if (rear == NULL) {
        front = rear = newOrder;
    } else {
        rear->next = newOrder;
        rear = newOrder;
    }
}

void order_recieved() {
    if (front == NULL) {
        cout << "No pending orders!" << endl;
        return;
    }
    orderlist *temp = front;
    front = front->next;
    if (front == NULL) rear = NULL;
    delete temp;
    cout << "Order processed successfully!" << endl;
}
// void displayOrders()
// {
//         orderlist *temp = front;
//         while (temp != NULL)
//     {
//                 temp->detail.display();
//                 temp = temp->next;
//            
//     }
// }
void my_orders(int customer_id) {
    orderlist *temp = front;
    bool found = false;
    while (temp != NULL) {
        if (temp->detail.get_cust_id() == customer_id) {
            temp->detail.display();
            found = true;
        }
        temp = temp->next;
    }
    if (!found) cout << "No orders found for this ID." << endl;
}
class node
{
public:
    string product;
    int customer_id;
    node *next;
    node *pre;
};

// Global head pointer for the cart
node *cart = NULL;

// --- Function to add items to the cart ---
void add_to_cart(string new_product, int cust_id)
{
    node *n = new node();
    n->product = new_product;
    n->customer_id = cust_id;
    n->next = NULL;
    n->pre = NULL;

    if (cart == NULL)
    {
        cart = n;
    }
    else
    {
        // Inserting at the beginning for O(1) complexity
        n->next = cart;
        cart->pre = n;
        cart = n;
    }
    cout << "Added '" << new_product << "' to cart for Customer ID: " << cust_id << endl;
}

// --- Function to remove items from the cart ---
void remove_from_cart(string product_to_remove, int id)
{
    node *p = cart;
    if (cart == NULL)
    {
        cout << "Your cart is empty!" << endl;
        return;
    }

    bool found = false;
    while (p != NULL)
    {
        if (p->product == product_to_remove && p->customer_id == id)
        {
            node *temp = p;
            found = true;

            // Case 1: Deleting the Head node
            if (p->pre == NULL)
            {
                cart = p->next;
                if (cart != NULL)
                {
                    cart->pre = NULL;
                }
            }
            // Case 2: Deleting the Last node
            else if (p->next == NULL)
            {
                p->pre->next = NULL;
            }
            // Case 3: Deleting a Middle node
            else
            {
                p->pre->next = p->next;
                p->next->pre = p->pre;
            }

            delete temp;
            cout << "Successfully removed '" << product_to_remove << "' from cart." << endl;
            return; // Exit after deleting the first matching instance
        }
        p = p->next;
    }

    if (!found)
    {
        cout << "Product '" << product_to_remove << "' not found in cart for ID: " << id << endl;
    }
}



// --- Function to view items in the cart ---
void products_in_cart(int cust_id)
{
    node *p = cart;
    bool hasItems = false;

    if (cart == NULL)
    {
        cout << "The cart is empty!" << endl;
        return;
    }

    cout << "\n--- Current Cart for Customer " << cust_id << " ---" << endl;
    while (p != NULL)
    {
        if (p->customer_id == cust_id)
        {
            cout << "- " << p->product << endl;
            hasItems = true;
        }
        p = p->next;
    }

    if (!hasItems)
    {
        cout << "No products found in your cart." << endl;
    }
}
#include <iostream>
#include <string>

using namespace std;

// Assuming these global counters exist to maintain unique IDs
int last_customer_id = 0; 
int last_order_id = 0;

int main()
{
    // Initialize Product BST with inventory
    root = new_product(root, "adaptor", 100.0, 400);
    root = new_product(root, "jeans", 234.0, 500);
    root = new_product(root, "t-shirt", 234.0, 500);
    root = new_product(root, "remote", 234.0, 400);
    root = new_product(root, "mouse", 100.0, 450);
    root = new_product(root, "pen", 23.0, 600);
    root = new_product(root, "brush", 23.0, 300);
    root = new_product(root, "book", 200.0, 120);

    int customer_id, choice;
    string name, product_name, r = "y";
    unsigned long long mobile_no;
    string email_id;

    

    while (r == "y" || r == "Y")
    {
        cout << "\n==================================";
        cout << "\n E-COMMERCE MANAGEMENT SYSTEM";
        cout << "\n==================================";
        cout << "\n1.  Create New Account"
             << "\n2.  Place Order"
             << "\n3.  Show My Pending Orders"
             << "\n4.  Add to Cart"
             << "\n5.  Remove from Cart"
             << "\n6.  Delete My Account"
             << "\n7.  Search Product"
             << "\n8.  Mark Order as Received"
             << "\n9.  View Products in My Cart"
             << "\n10. Display All Customers (Admin)"
             << "\n11. View My Profile"
             << "\n12. View All Products";
        
        cout << "\n\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1: // Create Account
                cout << "\nEnter Name: ";
                cin >> name;
                cout << "Mobile Number: ";
                cin >> mobile_no;
                cout << "Email ID: ";
                cin >> email_id;
                // Using a unique incrementing ID instead of 'count+1'
                new_customer(mobile_no, name, email_id); 
                break;

            case 2: // Place Order
                cout << "Enter Customer ID: ";
                cin >> customer_id;
                if (find_customer(customer_id))
                {
                    int numProducts;
                    cout << "How many different products are in this order? ";
                    cin >> numProducts;
                    // enqueue handles creating the order ID internally
                    enqueue(numProducts, customer_id);
                }
                else {
                    cout << "\nError: Customer ID not found. Create an account first." << endl;
                }
                break;

            case 3: // Show My Orders
                cout << "Enter Customer ID: ";
                cin >> customer_id;
                if (find_customer(customer_id))
                {
                    my_orders(customer_id);
                }
                else {
                    cout << "\nError: ID not found." << endl;
                }
                break;

            case 4: // Add to Cart
                cout << "Enter Product Name: ";
                cin >> product_name;
                cout << "Enter Customer ID: ";
                cin >> customer_id;
                if (find_customer(customer_id))
                {
                    add_to_cart(product_name, customer_id);
                }
                else {
                    cout << "\nError: Could not verify identity." << endl;
                }
                break;

            case 5: // Remove from Cart
                cout << "Enter Customer ID: ";
                cin >> customer_id;
                cout << "Enter Product Name to remove: ";
                cin >> product_name;
                if (find_customer(customer_id))
                {
                    remove_from_cart(product_name, customer_id);
                }
                else {
                    cout << "\nError: ID not found." << endl;
                }
                break;

            case 6: // Delete Account
                cout << "Enter Customer ID to delete: ";
                cin >> customer_id;
                delete_customer(customer_id);
                break;

            case 7: // Search Product
                cout << "Enter Product Name: ";
                cin >> product_name;
                search_product(root, product_name);
                break;

            case 8: // Order Received (Dequeue)
                order_recieved();
                break;

            case 9: // View Cart
                cout << "Enter Customer ID: ";
                cin >> customer_id;
                if (find_customer(customer_id))
                {
                    products_in_cart(customer_id);
                }
                else {
                    cout << "\nError: ID not found." << endl;
                }
                break;

            case 10: // Display All Customers
                customers->list.display();
                break;

            case 11: // Profile
                cout << "Enter Customer ID: ";
                cin >> customer_id;
                if (!find_customer(customer_id))
                    cout << "Profile not found." << endl;
                break;

            case 12: // View All Inventory
                cout << "\n--- CURRENT INVENTORY ---" << endl;
                view_products(root);
                break;

            default:
                cout << "Invalid choice. Please try again." << endl;
                break;
        }

        cout << "\nWant to perform more operations? (y/n): ";
        cin >> r;
    }

    cout << "\nThank you for using the E-Commerce System!" << endl;
    return 0;
}

/*
 * =====================================================
 *   STORE MANAGEMENT SYSTEM
 *   Data Structures & Algorithms Mini Project
 * =====================================================
 * Data Structures Used:
 *   1. Linked List     - Inventory management
 *   2. Binary Search Tree (BST) - Fast product search by name
 *   3. Stack           - Undo last action (transaction history)
 *   4. Queue           - Order processing
 *   5. Sorting         - Bubble sort & selection sort (price/name)
 * =====================================================
 */

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// ─────────────────────────────────────────────
//  PRODUCT STRUCTURE
// ─────────────────────────────────────────────
struct Product {
    int    id;
    string name;
    double price;
    int    quantity;
};

// ─────────────────────────────────────────────
//  1. LINKED LIST — Inventory
// ─────────────────────────────────────────────
struct ListNode {
    Product data;
    ListNode* next;
    ListNode(Product p) : data(p), next(nullptr) {}
};

class LinkedList {
private:
    ListNode* head;
    int size;

public:
    LinkedList() : head(nullptr), size(0) {}

    // Add product at end
    void addProduct(Product p) {
        ListNode* newNode = new ListNode(p);
        if (!head) { head = newNode; }
        else {
            ListNode* cur = head;
            while (cur->next) cur = cur->next;
            cur->next = newNode;
        }
        size++;
    }

    // Remove product by ID; returns true if removed
    bool removeProduct(int id) {
        if (!head) return false;
        if (head->data.id == id) {
            ListNode* temp = head;
            head = head->next;
            delete temp;
            size--;
            return true;
        }
        ListNode* cur = head;
        while (cur->next && cur->next->data.id != id)
            cur = cur->next;
        if (!cur->next) return false;
        ListNode* temp = cur->next;
        cur->next = temp->next;
        delete temp;
        size--;
        return true;
    }

    // Update quantity
    bool updateQuantity(int id, int qty) {
        ListNode* cur = head;
        while (cur) {
            if (cur->data.id == id) { cur->data.quantity = qty; return true; }
            cur = cur->next;
        }
        return false;
    }

    // Get product pointer by ID
    Product* getProduct(int id) {
        ListNode* cur = head;
        while (cur) {
            if (cur->data.id == id) return &cur->data;
            cur = cur->next;
        }
        return nullptr;
    }

    // Reduce stock (for orders)
    bool reduceStock(int id, int qty) {
        Product* p = getProduct(id);
        if (!p || p->quantity < qty) return false;
        p->quantity -= qty;
        return true;
    }

    void displayAll() {
        if (!head) { cout << "  [No products in inventory]\n"; return; }
        cout << "  " << string(60, '-') << "\n";
        cout << "  " << left << setw(6) << "ID"
             << setw(22) << "Name"
             << setw(12) << "Price ($)"
             << setw(10) << "Qty" << "\n";
        cout << "  " << string(60, '-') << "\n";
        ListNode* cur = head;
        while (cur) {
            cout << "  " << setw(6) << cur->data.id
                 << setw(22) << cur->data.name
                 << setw(12) << fixed << setprecision(2) << cur->data.price
                 << setw(10) << cur->data.quantity << "\n";
            cur = cur->next;
        }
        cout << "  " << string(60, '-') << "\n";
    }

    // Copy all to array for sorting
    int toArray(Product arr[], int maxSize) {
        int i = 0;
        ListNode* cur = head;
        while (cur && i < maxSize) { arr[i++] = cur->data; cur = cur->next; }
        return i;
    }

    int getSize() { return size; }
    ListNode* getHead() { return head; }

    ~LinkedList() {
        while (head) {
            ListNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// ─────────────────────────────────────────────
//  2. BST — Search product by name
// ─────────────────────────────────────────────
struct BSTNode {
    string name;
    int    productId;   // reference back to linked list
    BSTNode* left;
    BSTNode* right;
    BSTNode(string n, int id) : name(n), productId(id), left(nullptr), right(nullptr) {}
};

class BST {
private:
    BSTNode* root;

    BSTNode* insert(BSTNode* node, string name, int id) {
        if (!node) return new BSTNode(name, id);
        if (name < node->name)  node->left  = insert(node->left,  name, id);
        else if (name > node->name) node->right = insert(node->right, name, id);
        return node;
    }

    BSTNode* search(BSTNode* node, string name) {
        if (!node || node->name == name) return node;
        if (name < node->name) return search(node->left, name);
        return search(node->right, name);
    }

    BSTNode* deleteNode(BSTNode* node, string name) {
        if (!node) return nullptr;
        if (name < node->name) node->left = deleteNode(node->left, name);
        else if (name > node->name) node->right = deleteNode(node->right, name);
        else {
            if (!node->left) { BSTNode* t = node->right; delete node; return t; }
            if (!node->right) { BSTNode* t = node->left;  delete node; return t; }
            // Find in-order successor
            BSTNode* succ = node->right;
            while (succ->left) succ = succ->left;
            node->name = succ->name;
            node->productId = succ->productId;
            node->right = deleteNode(node->right, succ->name);
        }
        return node;
    }

    void destroy(BSTNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    void insert(string name, int id) { root = insert(root, name, id); }
    BSTNode* search(string name)     { return search(root, name); }
    void remove(string name)         { root = deleteNode(root, name); }
    ~BST() { destroy(root); }
};

// ─────────────────────────────────────────────
//  3. STACK — Undo last remove action
// ─────────────────────────────────────────────
struct StackNode {
    Product data;
    StackNode* next;
    StackNode(Product p) : data(p), next(nullptr) {}
};

class Stack {
private:
    StackNode* top;
    int size;
public:
    Stack() : top(nullptr), size(0) {}

    void push(Product p) {
        StackNode* node = new StackNode(p);
        node->next = top;
        top = node;
        size++;
    }

    Product pop() {
        if (!top) throw runtime_error("Stack is empty");
        Product p = top->data;
        StackNode* temp = top;
        top = top->next;
        delete temp;
        size--;
        return p;
    }

    bool isEmpty() { return size == 0; }
    int getSize()  { return size; }

    ~Stack() {
        while (top) {
            StackNode* temp = top;
            top = top->next;
            delete temp;
        }
    }
};

// ─────────────────────────────────────────────
//  4. QUEUE — Order processing
// ─────────────────────────────────────────────
struct Order {
    int    orderId;
    int    productId;
    string productName;
    int    quantity;
    double totalPrice;
};

struct QueueNode {
    Order data;
    QueueNode* next;
    QueueNode(Order o) : data(o), next(nullptr) {}
};

class Queue {
private:
    QueueNode* front;
    QueueNode* rear;
    int size;
public:
    Queue() : front(nullptr), rear(nullptr), size(0) {}

    void enqueue(Order o) {
        QueueNode* node = new QueueNode(o);
        if (!rear) { front = rear = node; }
        else { rear->next = node; rear = node; }
        size++;
    }

    Order dequeue() {
        if (!front) throw runtime_error("Queue is empty");
        Order o = front->data;
        QueueNode* temp = front;
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
        size--;
        return o;
    }

    void displayAll() {
        if (!front) { cout << "  [No pending orders]\n"; return; }
        cout << "  " << string(65, '-') << "\n";
        cout << "  " << left << setw(10) << "Order ID"
             << setw(22) << "Product"
             << setw(8)  << "Qty"
             << setw(14) << "Total ($)" << "\n";
        cout << "  " << string(65, '-') << "\n";
        QueueNode* cur = front;
        while (cur) {
            cout << "  " << setw(10) << cur->data.orderId
                 << setw(22) << cur->data.productName
                 << setw(8)  << cur->data.quantity
                 << setw(14) << fixed << setprecision(2) << cur->data.totalPrice << "\n";
            cur = cur->next;
        }
        cout << "  " << string(65, '-') << "\n";
    }

    bool isEmpty() { return size == 0; }
    int getSize()  { return size; }

    ~Queue() {
        while (front) {
            QueueNode* temp = front;
            front = front->next;
            delete temp;
        }
    }
};

// ─────────────────────────────────────────────
//  5. SORTING — Bubble (by name) & Selection (by price)
// ─────────────────────────────────────────────
void bubbleSortByName(Product arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j].name > arr[j+1].name)
                swap(arr[j], arr[j+1]);
}

void selectionSortByPrice(Product arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j].price < arr[minIdx].price)
                minIdx = j;
        swap(arr[i], arr[minIdx]);
    }
}

void displayArray(Product arr[], int n) {
    cout << "  " << string(60, '-') << "\n";
    cout << "  " << left << setw(6) << "ID"
         << setw(22) << "Name"
         << setw(12) << "Price ($)"
         << setw(10) << "Qty" << "\n";
    cout << "  " << string(60, '-') << "\n";
    for (int i = 0; i < n; i++) {
        cout << "  " << setw(6) << arr[i].id
             << setw(22) << arr[i].name
             << setw(12) << fixed << setprecision(2) << arr[i].price
             << setw(10) << arr[i].quantity << "\n";
    }
    cout << "  " << string(60, '-') << "\n";
}

// ─────────────────────────────────────────────
//  STORE MANAGEMENT SYSTEM — Main Class
// ─────────────────────────────────────────────
class StoreManagementSystem {
private:
    LinkedList inventory;
    BST        searchTree;
    Stack      undoStack;   // stores recently deleted products
    Queue      orderQueue;
    int        nextProductId;
    int        nextOrderId;

    void printHeader(const string& title) {
        cout << "\n  ╔" << string(58, '=') << "╗\n";
        cout << "  ║" << string((58 - (int)title.size()) / 2, ' ')
             << title
             << string((59 - (int)title.size()) / 2, ' ') << "║\n";
        cout << "  ╚" << string(58, '=') << "╝\n";
    }

public:
    StoreManagementSystem() : nextProductId(1001), nextOrderId(1) {
        // Pre-load some sample products
        addProduct("Apple",      0.99,  100);
        addProduct("Bread",      2.49,   50);
        addProduct("Milk",       1.79,   75);
        addProduct("Orange",     1.25,   80);
        addProduct("Cheese",     4.99,   30);
        addProduct("Butter",     3.50,   40);
        addProduct("Eggs",       2.99,   60);
    }

    // ── Add Product ──────────────────────────
    void addProduct(string name, double price, int qty) {
        Product p = { nextProductId++, name, price, qty };
        inventory.addProduct(p);
        searchTree.insert(p.name, p.id);
    }

    void addProductMenu() {
        printHeader("ADD NEW PRODUCT");
        string name; double price; int qty;
        cout << "\n  Product Name  : "; cin.ignore(); getline(cin, name);
        cout << "  Price ($)     : "; cin >> price;
        cout << "  Quantity      : "; cin >> qty;
        addProduct(name, price, qty);
        cout << "\n  ✓ Product '" << name << "' added successfully! (ID: " << nextProductId - 1 << ")\n";
    }

    // ── Remove Product ────────────────────────
    void removeProductMenu() {
        printHeader("REMOVE PRODUCT");
        inventory.displayAll();
        cout << "\n  Enter Product ID to remove: ";
        int id; cin >> id;
        Product* p = inventory.getProduct(id);
        if (!p) { cout << "  ✗ Product ID not found.\n"; return; }
        undoStack.push(*p);                  // save to undo stack
        searchTree.remove(p->name);
        inventory.removeProduct(id);
        cout << "  ✓ Product removed. (You can UNDO this action from the menu)\n";
    }

    // ── Undo Last Remove ─────────────────────
    void undoRemove() {
        if (undoStack.isEmpty()) {
            cout << "\n  ✗ Nothing to undo.\n"; return;
        }
        Product p = undoStack.pop();
        inventory.addProduct(p);
        searchTree.insert(p.name, p.id);
        cout << "\n  ✓ Restored product '" << p.name << "' (ID: " << p.id << ")\n";
    }

    // ── Search Product ────────────────────────
    void searchProductMenu() {
        printHeader("SEARCH PRODUCT (BST)");
        cout << "\n  Enter product name: ";
        cin.ignore(); string name; getline(cin, name);
        BSTNode* result = searchTree.search(name);
        if (!result) { cout << "  ✗ Product '" << name << "' not found.\n"; return; }
        Product* p = inventory.getProduct(result->productId);
        if (!p) { cout << "  ✗ Data inconsistency error.\n"; return; }
        cout << "\n  ✓ Found!\n";
        cout << "  " << string(40, '-') << "\n";
        cout << "  ID       : " << p->id       << "\n";
        cout << "  Name     : " << p->name     << "\n";
        cout << "  Price    : $" << fixed << setprecision(2) << p->price << "\n";
        cout << "  Quantity : " << p->quantity  << "\n";
        cout << "  " << string(40, '-') << "\n";
    }

    // ── Place Order ───────────────────────────
    void placeOrderMenu() {
        printHeader("PLACE ORDER");
        inventory.displayAll();
        cout << "\n  Enter Product ID : "; int id;   cin >> id;
        cout << "  Enter Quantity   : "; int qty;  cin >> qty;
        Product* p = inventory.getProduct(id);
        if (!p)              { cout << "  ✗ Product not found.\n"; return; }
        if (p->quantity < qty) { cout << "  ✗ Insufficient stock (available: " << p->quantity << ").\n"; return; }
        Order o = { nextOrderId++, id, p->name, qty, p->price * qty };
        orderQueue.enqueue(o);
        inventory.reduceStock(id, qty);
        cout << "\n  ✓ Order #" << o.orderId << " placed — $"
             << fixed << setprecision(2) << o.totalPrice << " for " << qty << "x " << p->name << "\n";
    }

    // ── Process Next Order ────────────────────
    void processNextOrder() {
        if (orderQueue.isEmpty()) { cout << "\n  ✗ No pending orders.\n"; return; }
        Order o = orderQueue.dequeue();
        cout << "\n  ✓ Processed Order #" << o.orderId
             << " — " << o.quantity << "x " << o.productName
             << " ($" << fixed << setprecision(2) << o.totalPrice << ")\n";
    }

    // ── Sort Inventory ────────────────────────
    void sortInventoryMenu() {
        printHeader("SORT INVENTORY");
        cout << "\n  Sort by:\n";
        cout << "    1. Name  (Bubble Sort)\n";
        cout << "    2. Price (Selection Sort)\n";
        cout << "  Choice: ";
        int ch; cin >> ch;

        int n = inventory.getSize();
        if (n == 0) { cout << "  [Empty inventory]\n"; return; }
        Product* arr = new Product[n];
        inventory.toArray(arr, n);

        if (ch == 1) {
            bubbleSortByName(arr, n);
            cout << "\n  Sorted by Name (A→Z):\n";
        } else {
            selectionSortByPrice(arr, n);
            cout << "\n  Sorted by Price (Low→High):\n";
        }
        displayArray(arr, n);
        delete[] arr;
    }

    // ── Low Stock Alert ───────────────────────
    void lowStockAlert(int threshold = 20) {
        printHeader("LOW STOCK ALERT");
        cout << "\n  Products with quantity <= " << threshold << ":\n\n";
        bool found = false;
        ListNode* cur = inventory.getHead();
        while (cur) {
            if (cur->data.quantity <= threshold) {
                cout << "  ⚠  [" << cur->data.id << "] "
                     << left << setw(20) << cur->data.name
                     << " — Only " << cur->data.quantity << " left!\n";
                found = true;
            }
            cur = cur->next;
        }
        if (!found) cout << "  ✓ All products are sufficiently stocked.\n";
    }

    // ── Update Quantity ───────────────────────
    void updateQuantityMenu() {
        printHeader("UPDATE STOCK QUANTITY");
        inventory.displayAll();
        cout << "\n  Enter Product ID : "; int id; cin >> id;
        cout << "  New Quantity     : "; int qty; cin >> qty;
        if (inventory.updateQuantity(id, qty))
            cout << "  ✓ Quantity updated.\n";
        else
            cout << "  ✗ Product not found.\n";
    }

    // ── Main Menu ─────────────────────────────
    void run() {
        int choice;
        do {
            cout << "\n\n";
            cout << "  ╔══════════════════════════════════════════════════════════╗\n";
            cout << "  ║           STORE MANAGEMENT SYSTEM — MAIN MENU           ║\n";
            cout << "  ╠══════════════════════════════════════════════════════════╣\n";
            cout << "  ║  INVENTORY                                               ║\n";
            cout << "  ║   1. View All Products          (Linked List)            ║\n";
            cout << "  ║   2. Add Product                (Linked List)            ║\n";
            cout << "  ║   3. Remove Product             (Linked List + Stack)    ║\n";
            cout << "  ║   4. Undo Last Remove           (Stack)                  ║\n";
            cout << "  ║   5. Update Stock Quantity                               ║\n";
            cout << "  ║                                                          ║\n";
            cout << "  ║  SEARCH & SORT                                           ║\n";
            cout << "  ║   6. Search Product by Name     (BST)                   ║\n";
            cout << "  ║   7. Sort Inventory             (Bubble / Selection)     ║\n";
            cout << "  ║                                                          ║\n";
            cout << "  ║  ORDERS                                                  ║\n";
            cout << "  ║   8. Place New Order            (Queue)                  ║\n";
            cout << "  ║   9. View Pending Orders        (Queue)                  ║\n";
            cout << "  ║  10. Process Next Order         (Queue)                  ║\n";
            cout << "  ║                                                          ║\n";
            cout << "  ║  11. Low Stock Alert                                     ║\n";
            cout << "  ║   0. Exit                                                ║\n";
            cout << "  ╚══════════════════════════════════════════════════════════╝\n";
            cout << "\n  Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1:  printHeader("ALL PRODUCTS"); inventory.displayAll(); break;
                case 2:  addProductMenu();       break;
                case 3:  removeProductMenu();    break;
                case 4:  undoRemove();           break;
                case 5:  updateQuantityMenu();   break;
                case 6:  searchProductMenu();    break;
                case 7:  sortInventoryMenu();    break;
                case 8:  placeOrderMenu();       break;
                case 9:  printHeader("PENDING ORDERS"); orderQueue.displayAll(); break;
                case 10: processNextOrder();     break;
                case 11: lowStockAlert();        break;
                case 0:  cout << "\n  Goodbye!\n\n"; break;
                default: cout << "\n  ✗ Invalid choice. Try again.\n";
            }
        } while (choice != 0);
    }
};

// ─────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────
int main() {
    StoreManagementSystem store;
    store.run();
    return 0;
}

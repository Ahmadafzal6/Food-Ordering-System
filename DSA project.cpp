#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
using namespace std;

/* ----------------- MENU NODE (BST) ----------------- */
struct MenuNode {
    string item;
    int price;
    MenuNode* left;
    MenuNode* right;

    MenuNode(string i, int p) {
        item = i;
        price = p;
        left = right = NULL;
    }
};

MenuNode* insertMenu(MenuNode* root, string item, int price) {
    if (!root)
        return new MenuNode(item, price);
    if (item < root->item)
        root->left = insertMenu(root->left, item, price);
    else
        root->right = insertMenu(root->right, item, price);
    return root;
}

/* ----------------- RESTAURANT NODE (Linked List) ----------------- */
struct RestNode {
    string name;
    MenuNode* menu;
    RestNode* next;
};

RestNode* addRestaurant(RestNode* head, string name, MenuNode* menu) {
    RestNode* n = new RestNode();
    n->name = name;
    n->menu = menu;
    n->next = NULL;
    if (!head)
        return n;
    RestNode* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = n;
    return head;
}

/* ----------------- STACK FOR ORDER HISTORY ----------------- */
struct Order {
    string customerName;
    string address;
    string phone;
    string restaurantName;
    vector<pair<string, int>> items;
    int total;
};

class OrderStack {
public:
    Order arr[200];
    int top;
    OrderStack()
    {
        top = -1;
    }

    void push(Order o) {
        if (top < 199)
            arr[++top] = o;
    }

    Order pop() {
        if (top >= 0)
            return arr[top--];
        Order e; e.total = 0;
        return e;
    }

    bool empty() {
        return top == -1;
    }

    void showHistory() {
        cout << "\n-----|| Order History || -----\n";
        if (top == -1)
        {
            cout << "No previous orders.\n";
            return;
        }
        for (int i = top;i >= 0;i--) {
            cout << "Customer: " << arr[i].customerName << ", Restaurant: " << arr[i].restaurantName
                << ", Total: Rs " << arr[i].total << endl;
        }
    }
};

/* ----------------- UTILITY / INPUT VALIDATION ----------------- */
int safeIntInput() {
    int x;
    while (true) {
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        else {
            cout << "Invalid input. Enter a number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

string safeLine() {
    string s;
    getline(cin, s);
    return s;
}

/* ----------------- DISPLAY MENU WITH NUMBERING ----------------- */
void displayMenuNumbered(MenuNode* root, vector<MenuNode*>& numVec) {
    if (!root)
        return;
    displayMenuNumbered(root->left, numVec);
    numVec.push_back(root);
    cout << numVec.size() << ". " << root->item << " - Rs " << root->price << endl;
    displayMenuNumbered(root->right, numVec);
}

/* ----------------- COPY MENU TO VECTOR ----------------- */
void copyMenuToVector(MenuNode* node, vector<MenuNode*>& numVec) {
    if (!node)
        return;
    copyMenuToVector(node->left, numVec);
    numVec.push_back(node);
    copyMenuToVector(node->right, numVec);
}

/* ----------------- SORT MENU BY PRICE ----------------- */
void displayMenuSorted(MenuNode* root, vector<MenuNode*>& numVec) {
    numVec.clear();
    copyMenuToVector(root, numVec);
    if (numVec.size() == 0) {
        cout << "Menu is empty.\n";
        return;
    }

    cout << "Sort Menu by Price: 1. Ascending 2. Descending: ";
    int choice = safeIntInput();
    for (int i = 0;i < (int)numVec.size() - 1;i++) {
        for (int j = 0;j < (int)numVec.size() - i - 1;j++) {
            if ((choice == 1 && numVec[j]->price > numVec[j + 1]->price) ||
                (choice == 2 && numVec[j]->price < numVec[j + 1]->price)) {
                swap(numVec[j], numVec[j + 1]);
            }
        }
    }

    cout << "\n----- Sorted Menu -----\n";
    for (int i = 0;i < (int)numVec.size();i++) {
        cout << i + 1 << ". " << numVec[i]->item << " - Rs " << numVec[i]->price << endl;
    }
}

/* ----------------- SEARCH MENU BY NAME ----------------- */
void searchMenuByName(MenuNode* root, string name) {
    if (!root) return;
    searchMenuByName(root->left, name);
    string itemLower = root->item;
    string keyLower = name;
    // simple lowercase transform for case-insensitive match
    for (char& c : itemLower) c = tolower(c);
    for (char& c : keyLower) c = tolower(c);
    if (itemLower.find(keyLower) != string::npos)
        cout << root->item << " - Rs " << root->price << endl;
    searchMenuByName(root->right, name);
}

/* ----------------- SEARCH MENU BY PRICE RANGE ----------------- */
void searchMenuByPrice(MenuNode* root, int minP, int maxP) {
    if (!root) return;
    searchMenuByPrice(root->left, minP, maxP);
    if (root->price >= minP && root->price <= maxP)
        cout << root->item << " - Rs " << root->price << endl;
    searchMenuByPrice(root->right, minP, maxP);
}

/* ----------------- BST TRAVERSALS ----------------- */
void inorderMenuPrint(MenuNode* root) {
    if (!root) return;
    inorderMenuPrint(root->left);
    cout << root->item << " - Rs " << root->price << endl;
    inorderMenuPrint(root->right);
}

void preorderMenu(MenuNode* root) {
    if (!root) return;
    cout << root->item << " - Rs " << root->price << endl;
    preorderMenu(root->left);
    preorderMenu(root->right);
}

void postorderMenu(MenuNode* root) {
    if (!root)
        return;
    postorderMenu(root->left);
    postorderMenu(root->right);
    cout << root->item << " - Rs " << root->price << endl;
}

/* ----------------- MENU STATISTICS ----------------- */
void menuStats(MenuNode* root, int& count, int& total, int& maxPrice, int& minPrice) {
    if (!root)
        return;
    menuStats(root->left, count, total, maxPrice, minPrice);
    count++;
    total += root->price;
    if (root->price > maxPrice) maxPrice = root->price;
    if (root->price < minPrice) minPrice = root->price;
    menuStats(root->right, count, total, maxPrice, minPrice);
}

/* ----------------- EDIT / DELETE MENU NODE (BST helper) ----------------- */
MenuNode* findMin(MenuNode* node) {
    MenuNode* current = node;
    while (current != NULL && current->left != NULL) {
        current = current->left;
    }
    return current;
}

MenuNode* deleteMenuItem(MenuNode* root, const string& key) {
    if (!root)
        return root;
    if (key < root->item)

        root->left = deleteMenuItem(root->left, key);

    else if
        (key > root->item) root->right = deleteMenuItem(root->right, key);

    else {
        // node found
        if (root->left == NULL) {
            MenuNode* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL) {
            MenuNode* temp = root->left;
            delete root;
            return temp;
        }
        MenuNode* temp = findMin(root->right);
        root->item = temp->item;
        root->price = temp->price;
        root->right = deleteMenuItem(root->right, temp->item);
    }
    return root;
}

MenuNode* updateMenuPrice(MenuNode* root, const string& key, int newPrice) {
    if (!root) return NULL;
    if (key == root->item) {
        root->price = newPrice;
        return root;
    }
    MenuNode* found = NULL;
    if (key < root->item)
        found = updateMenuPrice(root->left, key, newPrice);
    else
        found = updateMenuPrice(root->right, key, newPrice);
    return found;
}

/* ----------------- EXPORT MENU TO CSV ----------------- */
void exportMenuCSV(MenuNode* root, ofstream& ofs) {
    if (!root)
        return;
    exportMenuCSV(root->left, ofs);
    ofs << "\"" << root->item << "\"," << root->price << "\n";
    exportMenuCSV(root->right, ofs);
}

void saveMenuToCSV(RestNode* head) {
    ofstream ofs("menu_export.csv");
    ofs << "Restaurant,Item,Price\n";
    RestNode* temp = head;
    while (temp != NULL) {

        vector<MenuNode*> v;
        copyMenuToVector(temp->menu, v);
        for (int i = 0;i < (int)v.size();i++) {
            ofs << "\"" << temp->name << "\"," << "\"" << v[i]->item << "\"," << v[i]->price << "\n";
        }
        temp = temp->next;
    }
    ofs.close();
    cout << "Menus exported to 'menu_export.csv'.\n";
}

/* ----------------- SAVE ORDERS TO FILE ----------------- */
void appendOrderToFile(const Order& o) {
    ofstream ofs("orders.txt", ios::app);
    ofs << "Customer: " << o.customerName << "\n";
    ofs << "Address: " << o.address << "\n";
    ofs << "Phone: " << o.phone << "\n";
    ofs << "Restaurant: " << o.restaurantName << "\n";
    ofs << "Items:\n";
    for (auto& it : o.items) {
        ofs << it.first << " - Rs " << it.second << "\n";
    }
    ofs << "Total: Rs " << o.total << "\n";
    ofs << "-------------------------\n";
    ofs.close();
}

/* ----------------- FIND RESTAURANT BY NAME ----------------- */
RestNode* findRestaurant(RestNode* head, const string& name) {
    RestNode* temp = head;
    while (temp != NULL) {
        if (temp->name == name) return temp;
        temp = temp->next;
    }
    return NULL;
}

/* ----------------- USER PANEL ----------------- */
void userPanel(RestNode* restList, OrderStack& history, OrderStack& undoStack) {
    cout << "\n----- Available Restaurants -----\n";
    RestNode* temp = restList;
    vector<RestNode*> restVec;
    int i = 1;
    while (temp != NULL) {
        cout << i << ". " << temp->name << endl;
        restVec.push_back(temp);
        temp = temp->next;
        i++;
    }
    if (restVec.size() == 0) {
        cout << "No restaurants available.\n";
        return;
    }

    cout << "Select restaurant number: ";
    int rChoice = safeIntInput();
    if (rChoice < 1 || rChoice >(int)restVec.size()) {
        cout << "Invalid choice.\n";
        return;
    }

    RestNode* selected = restVec[rChoice - 1];

    cin.ignore();
    string cname, caddr, cphone;
    cout << "Enter your Name: ";
    getline(cin, cname);
    cout << "Enter your Address: ";
    getline(cin, caddr);
    cout << "Enter your Phone: ";
    getline(cin, cphone);

    vector<MenuNode*> numVec;
    cout << "Do you want to sort menu by price? (y/n): ";
    char sortChoice; cin >> sortChoice;
    if (sortChoice == 'y' || sortChoice == 'Y')
        displayMenuSorted(selected->menu, numVec);
    else
        displayMenuNumbered(selected->menu, numVec);

    cout << "Do you want to search items by name? (y/n): ";
    char searchChoice; cin >> searchChoice;
    if (searchChoice == 'y' || searchChoice == 'Y') {
        cin.ignore();
        cout << "Enter item name keyword: ";
        string searchName = safeLine();
        cout << "Results:\n";
        searchMenuByName(selected->menu, searchName);
    }

    cout << "Do you want to search items by price range? (y/n): ";
    char prChoice; cin >> prChoice;
    if (prChoice == 'y' || prChoice == 'Y') {
        cout << "Enter min price: ";
        int minp = safeIntInput();
        cout << "Enter max price: ";
        int maxp = safeIntInput();
        cout << "Results:\n";
        searchMenuByPrice(selected->menu, minp, maxp);
    }

    Order o;
    o.customerName = cname;
    o.address = caddr;
    o.phone = cphone;
    o.restaurantName = selected->name;
    o.total = 0;

    while (true) {
        cout << "Enter item number to add (0 to finish): ";
        int itemNum = safeIntInput();
        if (itemNum == 0) break;
        if (itemNum < 1 || itemNum >(int)numVec.size()) {
            cout << "Invalid item number.\n";
            continue;
        }
        cout << "Quantity: ";
        int qty = safeIntInput();
        if (qty < 1) qty = 1;
        o.items.push_back({ numVec[itemNum - 1]->item, numVec[itemNum - 1]->price * qty });
        o.total += numVec[itemNum - 1]->price * qty;
        cout << numVec[itemNum - 1]->item << " x" << qty << " added.\n";
    }

    cout << "\n----- BILL -----\n";
    cout << "Customer: " << o.customerName << "\nAddress: " << caddr << "\nPhone: " << cphone
        << "\nRestaurant: " << o.restaurantName << "\nItems:\n";

    ofstream file("bill.txt");
    file << "Customer: " << o.customerName << "\nAddress: " << caddr << "\nPhone: " << cphone
        << "\nRestaurant: " << o.restaurantName << "\nItems:\n";

    for (auto& it : o.items) {
        cout << it.first << " - Rs " << it.second << endl;
        file << it.first << " - Rs " << it.second << endl;
    }

    cout << "Total: Rs " << o.total << endl;
    file << "Total: Rs " << o.total << endl;
    file.close();

    history.push(o);
    appendOrderToFile(o);

    undoStack.push(o);

    cout << "Order saved to file 'bill.txt' and appended to 'orders.txt'.\n";
}

/* ----------------- SHOW SORTED ORDERS ----------------- */
void showSortedOrders(OrderStack& history) {
    if (history.top == -1) { cout << "No orders to sort.\n"; return; }
    vector<Order> orders;
    for (int i = 0;i <= history.top;i++) orders.push_back(history.arr[i]);
    cout << "Sort Orders by Total Amount: 1. Ascending 2. Descending: ";
    int choice = safeIntInput();
    for (int i = 0;i < (int)orders.size() - 1;i++) {
        for (int j = 0;j < (int)orders.size() - i - 1;j++) {
            if ((choice == 1 && orders[j].total > orders[j + 1].total) ||
                (choice == 2 && orders[j].total < orders[j + 1].total)) {
                swap(orders[j], orders[j + 1]);
            }
        }
    }
    cout << "\n----- Sorted Orders -----\n";
    for (auto& o : orders) cout << "Customer: " << o.customerName << ", Restaurant: " << o.restaurantName
        << ", Total: Rs " << o.total << endl;
}

/* ----------------- ADMIN: ADD / DELETE RESTAURANT ----------------- */
RestNode* deleteRestaurant(RestNode* head, const string& name) {
    if (!head) return head;
    RestNode* temp = head;
    RestNode* prev = NULL;
    while (temp != NULL && temp->name != name) {
        prev = temp;
        temp = temp->next;
    }
    if (!temp) return head; // not found
    if (!prev) {
        RestNode* nxt = head->next;
        // free menu tree nodes? (skipped for simplicity)
        delete head;
        return nxt;
    }
    else {
        prev->next = temp->next;
        delete temp;
        return head;
    }
}

/* ----------------- ADMIN PANEL (Extended) ----------------- */
void adminPanel(RestNode*& restaurants, OrderStack& history, OrderStack& undoStack) {
    while (true) {
        cout << "\n----- ADMIN PANEL -----\n";
        cout << "1. View Order History\n2. View Sorted Order History\n3. Export Menus to CSV\n4. Show Menu Statistics\n5. Edit Menu Item Price\n6. Delete Menu Item\n7. Add Restaurant\n8. Delete Restaurant\n9. Undo Last Order\n10. Exit\n";
        cout << "Enter choice: ";
        int c = safeIntInput();
        if (c == 1) history.showHistory();
        else if (c == 2) showSortedOrders(history);
        else if (c == 3) {
            saveMenuToCSV(restaurants);
        }
        else if (c == 4) {
            cout << "Select restaurant to view stats:\n";
            RestNode* temp = restaurants;
            vector<RestNode*> rv;
            int idx = 1;
            while (temp != NULL) {
                cout << idx << ". " << temp->name << endl;
                rv.push_back(temp);
                temp = temp->next;
                idx++;
            }
            if (rv.size() == 0)
            {
                cout << "No restaurants.\n";
                continue;
            }
            cout << "Enter number: ";
            int r = safeIntInput();
            if (r < 1 || r >(int)rv.size())
            {
                cout << "Invalid.\n";
                continue;
            }
            RestNode* sel = rv[r - 1];
            int count = 0; int total = 0; int maxP = -1; int minP = 10000000;
            menuStats(sel->menu, count, total, maxP, minP);
            if (count == 0) cout << "No items in menu.\n";
            else {
                cout << "Items count: " << count << "\nTotal price sum: " << total
                    << "\nAverage price: " << (total / count) << "\nMax price: " << maxP
                    << "\nMin price: " << minP << endl;
            }
        }
        else if (c == 5) {
            cout << "Enter restaurant name: ";
            cin.ignore();
            string rname = safeLine();
            RestNode* rn = findRestaurant(restaurants, rname);
            if (!rn)
            {
                cout << "Restaurant not found.\n";
                continue;
            }
            cout << "Enter menu item name to update price: ";
            string itn = safeLine();
            cout << "Enter new price: ";
            int np = safeIntInput();
            MenuNode* updated = updateMenuPrice(rn->menu, itn, np);
            if (updated) cout << "Price updated.\n";
            else cout << "Item not found.\n";
        }
        else if (c == 6) {
            cout << "Enter restaurant name: ";
            cin.ignore();
            string rname = safeLine();
            RestNode* rn = findRestaurant(restaurants, rname);
            if (!rn)
            {
                cout << "Restaurant not found.\n";
                continue;
            }
            cout << "Enter menu item name to delete: ";
            string itn = safeLine();
            rn->menu = deleteMenuItem(rn->menu, itn);
            cout << "If item existed, it was deleted.\n";
        }
        else if (c == 7) {
            cout << "Enter new restaurant name: ";
            cin.ignore();
            string newr = safeLine();
            MenuNode* newMenu = NULL;
            cout << "Add items for this restaurant. Enter 0 as price to stop.\n";
            while (true) {
                cout << "Item name: ";
                string iname = safeLine();
                cout << "Price: ";
                int p = safeIntInput();
                if (p == 0) break;
                newMenu = insertMenu(newMenu, iname, p);
            }
            restaurants = addRestaurant(restaurants, newr, newMenu);
            cout << "Restaurant added.\n";
        }
        else if (c == 8) {
            cout << "Enter restaurant name to delete: ";
            cin.ignore();
            string delr = safeLine();
            restaurants = deleteRestaurant(restaurants, delr);
            cout << "If existed, restaurant deleted.\n";
        }
        else if (c == 9) {
            if (undoStack.empty())
            {
                cout << "No recent orders to undo.\n";
            }
            else {
                Order last = undoStack.pop();

                bool removed = false;
                for (int i = history.top; i >= 0;i--) {
                    if (history.arr[i].customerName == last.customerName &&
                        history.arr[i].total == last.total &&
                        history.arr[i].restaurantName == last.restaurantName)
                    {
                        for (int j = i;j < history.top;j++)
                            history.arr[j] = history.arr[j + 1];
                        history.top--;
                        removed = true;
                        break;
                    }
                }
                if (removed) cout << "Last order undone (removed from history).\n";
                else cout << "Could not find order in history.\n";
            }
        }
        else break;
    }
}

/* ----------------- SMALL HELP / ABOUT ----------------- */
void showHelp() {
    cout << "\n=== HELP ===\n";
    cout << "1) Choose Admin for administrative tasks (view, sort, edit, export).\n";
    cout << "2) Choose User to place orders. Menus use BST; restaurants use linked-list.\n";
    cout << "3) Use numeric inputs where requested. Invalid numeric input will be re-prompted.\n";
    cout << "4) Exported files: bill.txt, orders.txt, menu_export.csv\n";
}

/* ----------------- BOOTSTRAP DEFAULT DATA ----------------- */
void seedData(RestNode*& restaurants) {
    MenuNode* kfc = NULL;
    kfc = insertMenu(kfc, "Zinger Burger", 450);
    kfc = insertMenu(kfc, "Krunch Burger", 350);
    kfc = insertMenu(kfc, "Rice N Spice", 300);
    kfc = insertMenu(kfc, "Fries", 150);
    kfc = insertMenu(kfc, "Pepsi", 80);

    MenuNode* mcd = NULL;
    mcd = insertMenu(mcd, "Big Mac", 550);
    mcd = insertMenu(mcd, "McChicken", 400);
    mcd = insertMenu(mcd, "McWings", 300);
    mcd = insertMenu(mcd, "Fries", 180);
    mcd = insertMenu(mcd, "Coke", 100);

    MenuNode* pizza = NULL;
    pizza = insertMenu(pizza, "Chicken Tikka Pizza", 900);
    pizza = insertMenu(pizza, "Fajita Pizza", 950);
    pizza = insertMenu(pizza, "Pepperoni Pizza", 1100);
    pizza = insertMenu(pizza, "Garlic Bread", 250);
    pizza = insertMenu(pizza, "Drink", 100);

    MenuNode* hardees = NULL;
    hardees = insertMenu(hardees, "Thick Burger", 700);
    hardees = insertMenu(hardees, "Classic Burger", 550);
    hardees = insertMenu(hardees, "Fries", 200);
    hardees = insertMenu(hardees, "Drink", 120);
    hardees = insertMenu(hardees, "Wrap", 450);

    MenuNode* fc = NULL;
    fc = insertMenu(fc, "Broast", 400);
    fc = insertMenu(fc, "Leg Piece", 180);
    fc = insertMenu(fc, "Wings", 250);
    fc = insertMenu(fc, "Fries", 150);
    fc = insertMenu(fc, "Drink", 80);

    restaurants = addRestaurant(restaurants, "KFC", kfc);
    restaurants = addRestaurant(restaurants, "McDonalds", mcd);
    restaurants = addRestaurant(restaurants, "Pizza Hut", pizza);
    restaurants = addRestaurant(restaurants, "Hardees", hardees);
    restaurants = addRestaurant(restaurants, "Fri-Chicks", fc);
}

/* ----------------- MAIN FUNCTION ----------------- */
int main() {
    RestNode* restaurants = NULL;
    seedData(restaurants);

    OrderStack history;
    OrderStack undoStack;

    while (true) {
        cout << "\n===== FOOD ORDERING SYSTEM =====\n";
        cout << "1. Admin\n2. User\n3. Help\n4. Exit\nEnter choice: ";
        int c = safeIntInput();
        if (c == 1)
            adminPanel(restaurants, history, undoStack);
        else if (c == 2)
            userPanel(restaurants, history, undoStack);
        else if (c == 3)
            showHelp();
        else break;
    }

    cout << "Exiting. Goodbye!\n";
    return 0;
}

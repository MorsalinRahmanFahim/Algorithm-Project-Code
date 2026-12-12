// Mini E-Commerce and Shopping Management System | C++17
// Default admin password: admin123

#include<bits/stdc++.h>
using namespace std;

// 1. Data Structures and Global Variables
struct Product { int id; string name; double price; int stock; };
struct CartItem { int id; int quantity; };
struct SearchResult { int index; long long comparisons; };
vector<Product> products;
vector<CartItem> cart;
const string DATA_FILE = "products.txt";
const string ADMIN_PASSWORD = "admin123";

// 2. Input Validation
void clearInput() { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); }
int readInt(const string& prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) { clearInput(); return x; }
        cout << "Invalid input. Enter a whole number.\n"; clearInput();
    }
}
double readPrice(const string& prompt) {
    double x;
    while (true) {
        cout << prompt;
        if (cin >> x && x >= 0) { clearInput(); return x; }
        cout << "Invalid price. Enter a non-negative number.\n"; clearInput();
    }
}
string readText(const string& prompt) {
    string x;
    while (true) {
        cout << prompt; getline(cin, x);
        if (!x.empty() && x.find('|') == string::npos) return x;
        cout << "Name cannot be empty or contain '|'.\n";
    }
}

// 3. File Handling
void saveProducts() {
    ofstream out(DATA_FILE);
    if (!out) { cout << "Could not save products file.\n"; return; }
    out << fixed << setprecision(2);
    for (const Product& p : products)
        out << p.id << '|' << p.name << '|' << p.price << '|' << p.stock << '\n';
}
void loadProducts() {
    ifstream in(DATA_FILE);
    if (!in) return;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string a, name, b, c, extra;
        if (!getline(ss,a,'|') || !getline(ss,name,'|') || !getline(ss,b,'|') ||
            !getline(ss,c,'|') || getline(ss,extra,'|')) {
            cout << "Skipped corrupted product record.\n"; continue;
        }
        try {
            size_t n1,n2,n3;
            int id=stoi(a,&n1), stock=stoi(c,&n3);
            double price=stod(b,&n2);
            bool duplicate=false;
            for (const Product& p:products) if (p.id==id) duplicate=true;
            if (n1!=a.size() || n2!=b.size() || n3!=c.size() || id<=0 ||
                name.empty() || price<0 || stock<0 || duplicate) throw invalid_argument("bad");
            products.push_back({id,name,price,stock});
        } catch (...) { cout << "Skipped invalid or duplicate product record.\n"; }
    }
}

// 4. Product Display and Helpers
int findProduct(int id) {
    for (int i=0;i<(int)products.size();++i) if (products[i].id==id) return i;
    return -1;
}
void actionTitle(const string& title) {
    cout << "\n========== " << title << " ==========\n";
}
void printHeader() {
    cout << left << setw(10) << "ID" << setw(27) << "Product"
         << right << setw(12) << "Price" << setw(9) << "Stock" << '\n';
    cout << string(58,'-') << '\n';
}
void printProduct(const Product& p) {
    cout << left << setw(10) << p.id << setw(27) << p.name.substr(0,25)
         << right << setw(12) << fixed << setprecision(2) << p.price
         << setw(9) << p.stock << '\n';
}
void displayProducts(const vector<Product>& list) {
    if (list.empty()) { cout << "No products available.\n"; return; }
    printHeader(); for (const Product& p:list) printProduct(p);
}

// 5. Linear Search: O(n) time, O(1) auxiliary space
SearchResult linearSearch(const vector<Product>& list,int id) {
    long long count=0;
    for (int i=0;i<(int)list.size();++i) {
        ++count;
        if (list[i].id==id) return {i,count};
    }
    return {-1,count};
}

// 6. Quick Sort: manually sorts by ID or price, ascending or descending
// Average O(n log n), worst O(n^2); average recursion space O(log n).
int partitionProducts(vector<Product>& a,int low,int high,int byId,bool descending,long long& count) {
    int i=low-1;
    for (int j=low;j<high;++j) {
        ++count;
        bool left = byId ? a[j].id<=a[high].id :
                    (descending ? a[j].price>=a[high].price : a[j].price<=a[high].price);
        if (left) { ++i; swap(a[i],a[j]); }
    }
    swap(a[i+1],a[high]); return i+1;
}
void quickSort(vector<Product>& a,int low,int high,int byId,bool descending,long long& count) {
    if (low<high) {
        int p=partitionProducts(a,low,high,byId,descending,count);
        quickSort(a,low,p-1,byId,descending,count);
        quickSort(a,p+1,high,byId,descending,count);
    }
}
vector<Product> productsById() {
    vector<Product> copy=products; long long count=0;
    if (!copy.empty()) quickSort(copy,0,(int)copy.size()-1,1,false,count);
    return copy;
}
void sortByPrice(bool ascending) {
    if (products.empty()) { cout << "Inventory is empty.\n"; return; }
    vector<Product> copy=products; long long count=0;
    quickSort(copy,0,(int)copy.size()-1,0,!ascending,count);
    cout << (ascending ? "Price: Low to High\n" : "Price: High to Low\n");
    displayProducts(copy);
}

// 7. Binary Search: O(log n) time on data sorted by Product ID
SearchResult binarySearch(const vector<Product>& list,int id) {
    int low=0,high=(int)list.size()-1; long long count=0;
    while (low<=high) {
        int mid=low+(high-low)/2; ++count;
        if (list[mid].id==id) return {mid,count};
        ++count;
        if (list[mid].id<id) low=mid+1; else high=mid-1;
    }
    return {-1,count};
}
void searchProduct() {
    if (products.empty()) { cout << "Inventory is empty.\n"; return; }
    int id=readInt("Enter Product ID: ");
    vector<Product> copy=productsById();
    cout << "Binary Search (inventory copy sorted by ID first).\n";
    SearchResult r=binarySearch(copy,id);
    if (r.index<0) cout << "Product not found.\n";
    else { cout << "Product found:\n"; printHeader(); printProduct(copy[r.index]); }
}

// 8. Searching Algorithm Comparison: select one algorithm and show comparisons
void searchingComparison() {
    if (products.empty()) { cout << "Inventory is empty.\n"; return; }
    cout << "1. Linear Search\n2. Binary Search\n";
    int choice=readInt("Choose algorithm: ");
    if (choice!=1 && choice!=2) { cout << "Invalid choice.\n"; return; }
    int id=readInt("Enter Product ID: "); SearchResult r;
    if (choice==1) {
        r=linearSearch(products,id); cout << "Linear Search: ";
    } else {
        vector<Product> copy=productsById(); r=binarySearch(copy,id);
        cout << "Binary Search: ";
    }
    cout << "Number of comparisons: " << r.comparisons << '\n';
}

// 9. Admin Product Management
void addProduct() {
    int id=readInt("New Product ID: ");
    if (id<=0 || findProduct(id)!=-1) { cout << "Invalid or duplicate ID.\n"; return; }
    string name=readText("Product name: "); double price=readPrice("Price: ");
    int stock=readInt("Stock quantity: ");
    if (stock<0) { cout << "Stock cannot be negative.\n"; return; }
    products.push_back({id,name,price,stock}); saveProducts();
    cout << "Product added successfully.\n";
}
void updateProduct() {
    int id=readInt("Product ID to update: "),i=findProduct(id);
    if (i<0) { cout << "Product not found.\n"; return; }
    string name=readText("New name: "); double price=readPrice("New price: ");
    int stock=readInt("New stock: ");
    if (stock<0) { cout << "Stock cannot be negative. Update cancelled.\n"; return; }
    products[i].name=name; products[i].price=price; products[i].stock=stock;
    saveProducts(); cout << "Product updated.\n";
}
void deleteProduct() {
    int id=readInt("Product ID to delete: "),i=findProduct(id);
    if (i<0) { cout << "Product not found.\n"; return; }
    for (const CartItem& c:cart) if (c.id==id) {
        cout << "Remove this item from cart before deleting it.\n"; return;
    }
    products.erase(products.begin()+i); saveProducts(); cout << "Product deleted.\n";
}
void clearInventory() {
    cout << "This permanently deletes all products and clears the cart.\n";
    if (readInt("Enter 1 to confirm, 2 to cancel: ")!=1) {
        cout << "Clear inventory cancelled.\n"; return;
    }
    products.clear(); cart.clear(); saveProducts();
    cout << "Inventory cleared successfully.\n";
}

// 10. Customer Shopping Cart
void browseProducts() {
    vector<Product> available;
    for (const Product& p:products) if (p.stock>0) available.push_back(p);
    cout << "Available products:\n"; displayProducts(available);
}
void addToCart() {
    browseProducts(); if (products.empty()) return;
    int id=readInt("Product ID to add: "),i=findProduct(id);
    if (i<0 || products[i].stock==0) { cout << "Product unavailable.\n"; return; }
    int qty=readInt("Quantity: "); if (qty<=0) { cout << "Quantity must be positive.\n"; return; }
    int ci=-1;
    for (int j=0;j<(int)cart.size();++j) if (cart[j].id==id) ci=j;
    int existing=ci<0?0:cart[ci].quantity;
    if (existing+qty>products[i].stock) { cout << "Insufficient stock.\n"; return; }
    if (ci<0) cart.push_back({id,qty}); else cart[ci].quantity+=qty;
    cout << "Added to cart.\n";
}
void viewCart() {
    if (cart.empty()) { cout << "Your cart is empty.\n"; return; }
    double total=0;
    cout << left << setw(25) << "Product" << right << setw(8) << "Qty"
         << setw(12) << "Price" << setw(12) << "Subtotal" << '\n';
    for (const CartItem& c:cart) {
        int i=findProduct(c.id); if (i<0) continue;
        double sub=products[i].price*c.quantity; total+=sub;
        cout << left << setw(25) << products[i].name.substr(0,23) << right
             << setw(8) << c.quantity << setw(12) << products[i].price
             << setw(12) << sub << '\n';
    }
    cout << "Total: " << fixed << setprecision(2) << total << '\n';
}

// 11. Checkout and Invoice
void checkout() {
    if (cart.empty()) { cout << "Cart is empty. Nothing to checkout.\n"; return; }
    viewCart();
    int confirm=readInt("Do you want to checkout? (1 = Yes, 2 = No): ");
    if (confirm!=1) { cout << "Checkout cancelled. Cart has been kept.\n"; return; }
    for (const CartItem& c:cart) {
        int i=findProduct(c.id);
        if (i<0 || c.quantity<=0 || products[i].stock<c.quantity) {
            cout << "Checkout failed: product missing or stock insufficient.\n"; return;
        }
    }
    cout << "\n========== PURCHASE INVOICE ==========\n"; double total=0;
    for (const CartItem& c:cart) {
        int i=findProduct(c.id); Product& p=products[i];
        double sub=p.price*c.quantity; total+=sub;
        cout << p.name << " x " << c.quantity << " = " << fixed << setprecision(2) << sub << '\n';
    }
    cout << "TOTAL: " << fixed << setprecision(2) << total << '\n';
    for (const CartItem& c:cart) products[findProduct(c.id)].stock-=c.quantity;
    cart.clear(); saveProducts(); cout << "Purchase successful. Stock updated.\n";
}

// 12. Admin and Customer Menus: every selected action gets its own heading
void adminMenu() {
    string password=readText("Enter admin password: ");
    if (password!=ADMIN_PASSWORD) { cout << "Incorrect password.\n"; return; }
    int choice;
    do {
        cout << "\n========== ADMIN PANEL ==========\n"
             << "1. Add Product\n2. View Products\n3. Update Product\n"
             << "4. Delete Product\n5. Clear Inventory\n6. Back\n";
        choice=readInt("Choose: ");
        switch(choice) {
            case 1: actionTitle("ADD PRODUCT"); addProduct(); break;
            case 2: actionTitle("VIEW ALL PRODUCTS"); displayProducts(products); break;
            case 3: actionTitle("UPDATE PRODUCT"); updateProduct(); break;
            case 4: actionTitle("DELETE PRODUCT"); deleteProduct(); break;
            case 5: actionTitle("CLEAR INVENTORY"); clearInventory(); break;
            case 6: break;
            default: cout << "Invalid menu choice.\n";
        }
    } while(choice!=6);
}
void customerMenu() {
    int choice;
    do {
        cout << "\n========== CUSTOMER PANEL ==========\n"
             << "1. Browse Products\n2. Search Product (Binary Search)\n"
             << "3. Sort Products by Price\n4. Add to Cart\n"
             << "5. View Cart\n6. Checkout\n7. Back\n";
        choice=readInt("Choose: ");
        switch(choice) {
            case 1: actionTitle("BROWSE PRODUCTS"); browseProducts(); break;
            case 2: actionTitle("SEARCH PRODUCT - BINARY SEARCH"); searchProduct(); break;
            case 3: {
                actionTitle("SORT PRODUCTS BY PRICE");
                cout << "1. Low to High\n2. High to Low\n";
                int order=readInt("Choose sorting order: ");
                if (order==1) sortByPrice(true);
                else if (order==2) sortByPrice(false);
                else cout << "Invalid sorting option.\n";
                break;
            }
            case 4: actionTitle("ADD TO CART"); addToCart(); break;
            case 5: actionTitle("VIEW SHOPPING CART"); viewCart(); break;
            case 6: actionTitle("CHECKOUT"); checkout(); break;
            case 7: break;
            default: cout << "Invalid menu choice.\n";
        }
    } while(choice!=7);
}

// 13. Main Function
int main() {
    loadProducts();
    cout << "Mini E-Commerce System | Products loaded: " << products.size() << '\n';
    int choice;
    do {
        cout << "\n========== MINI E-COMMERCE SYSTEM ==========\n"
             << "1. Customer Panel\n2. Admin Panel\n"
             << "3. Algorithm Comparison (Searching)\n4. Exit\n";
        choice=readInt("Choose: ");
        switch(choice) {
            case 1: customerMenu(); break;
            case 2: adminMenu(); break;
            case 3: actionTitle("SEARCHING ALGORITHM COMPARISON"); searchingComparison(); break;
            case 4: saveProducts(); cout << "Goodbye!\n"; break;
            default: cout << "Invalid menu choice.\n";
        }
    } while(choice!=4);
    return 0;
}

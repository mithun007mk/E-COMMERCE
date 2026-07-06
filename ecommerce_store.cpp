#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <numeric>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <limits>

using namespace std;

// ─────────────────────────────────────────────
//  Product struct
// ─────────────────────────────────────────────
struct Product {
    int    id;
    string name;
    double price;

    Product() : id(0), name(""), price(0.0) {}
    Product(int id, const string& name, double price)
        : id(id), name(name), price(price) {}
};

// ─────────────────────────────────────────────
//  ECommerceStore class
// ─────────────────────────────────────────────
class ECommerceStore {
private:
    unordered_map<int, Product> catalog;   // product database
    vector<Product>             cart;      // current shopping cart
    double                      totalRevenue   = 0.0;
    int                         productsSold   = 0;

    // ── helpers ──────────────────────────────
    void printSeparator(char ch = '-', int width = 60) const {
        cout << string(width, ch) << "\n";
    }

    void printHeader(const string& title) const {
        printSeparator('=');
        cout << "  " << title << "\n";
        printSeparator('=');
    }

    string formatCurrency(double amount) const {
        ostringstream oss;
        oss << fixed << setprecision(2) << "Rs." << amount;
        return oss.str();
    }

public:
    // ── 1. Add Product ───────────────────────
    void addProduct() {
        printHeader("ADD PRODUCT");
        int    id;
        string name;
        double price;

        cout << "  Enter Product ID   : ";
        cin  >> id;
        cin.ignore();

        if (catalog.count(id)) {
            cout << "  [!] Product ID " << id << " already exists.\n";
            return;
        }

        cout << "  Enter Product Name : ";
        getline(cin, name);

        cout << "  Enter Price (Rs.)  : ";
        cin  >> price;
        cin.ignore();

        if (price < 0) {
            cout << "  [!] Price cannot be negative.\n";
            return;
        }

        catalog[id] = Product(id, name, price);
        cout << "\n  [✓] Product \"" << name << "\" added successfully!\n";
    }

    // ── 2. Display Products ──────────────────
    void displayProducts() const {
        printHeader("PRODUCT CATALOG");

        if (catalog.empty()) {
            cout << "  No products available.\n";
            return;
        }

        cout << left
             << setw(8)  << "ID"
             << setw(30) << "Name"
             << setw(15) << "Price (Rs.)"
             << "\n";
        printSeparator();

        // Sort by ID for consistent display
        vector<const Product*> sorted;
        for (const auto& kv : catalog)
            sorted.push_back(&kv.second);
        sort(sorted.begin(), sorted.end(),
             [](const Product* a, const Product* b){ return a->id < b->id; });

        for (const Product* p : sorted) {
            cout << left
                 << setw(8)  << p->id
                 << setw(30) << p->name
                 << fixed << setprecision(2) << p->price
                 << "\n";
        }
        cout << "  Total Products : " << catalog.size() << "\n";
    }

    // ── 3. Search Product ────────────────────
    void searchProduct() const {
        printHeader("SEARCH PRODUCT");
        cout << "  Search by:\n"
             << "    1. Product ID\n"
             << "    2. Product Name\n"
             << "  Choice: ";
        int choice;
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            int id;
            cout << "  Enter Product ID: ";
            cin  >> id;
            cin.ignore();

            auto it = catalog.find(id);
            if (it != catalog.end()) {
                const Product& p = it->second;
                cout << "\n  Found:\n";
                cout << "    ID    : " << p.id    << "\n";
                cout << "    Name  : " << p.name  << "\n";
                cout << "    Price : " << formatCurrency(p.price) << "\n";
            } else {
                cout << "  [!] No product found with ID " << id << ".\n";
            }
        } else if (choice == 2) {
            string query;
            cout << "  Enter Product Name (partial): ";
            getline(cin, query);

            // Convert query to lowercase for case-insensitive search
            string lq = query;
            transform(lq.begin(), lq.end(), lq.begin(), ::tolower);

            bool found = false;
            for (const auto& kv : catalog) {
                string ln = kv.second.name;
                transform(ln.begin(), ln.end(), ln.begin(), ::tolower);
                if (ln.find(lq) != string::npos) {
                    if (!found) {
                        cout << "\n  Results:\n";
                        cout << left
                             << setw(8)  << "ID"
                             << setw(30) << "Name"
                             << "Price\n";
                        printSeparator();
                        found = true;
                    }
                    cout << left
                         << setw(8)  << kv.second.id
                         << setw(30) << kv.second.name
                         << formatCurrency(kv.second.price) << "\n";
                }
            }
            if (!found)
                cout << "  [!] No products matching \"" << query << "\".\n";
        } else {
            cout << "  [!] Invalid choice.\n";
        }
    }

    // ── 4. Add to Cart ───────────────────────
    void addToCart() {
        printHeader("ADD TO CART");
        int id;
        cout << "  Enter Product ID to add: ";
        cin  >> id;
        cin.ignore();

        auto it = catalog.find(id);
        if (it == catalog.end()) {
            cout << "  [!] Product not found.\n";
            return;
        }

        cart.push_back(it->second);
        cout << "  [✓] \"" << it->second.name << "\" added to cart.\n";
    }

    // ── 5. View Cart ─────────────────────────
    void viewCart() const {
        printHeader("SHOPPING CART");

        if (cart.empty()) {
            cout << "  Your cart is empty.\n";
            return;
        }

        cout << left
             << setw(8)  << "ID"
             << setw(30) << "Name"
             << "Price\n";
        printSeparator();

        double total = accumulate(cart.begin(), cart.end(), 0.0,
            [](double sum, const Product& p){ return sum + p.price; });

        for (const Product& p : cart) {
            cout << left
                 << setw(8)  << p.id
                 << setw(30) << p.name
                 << formatCurrency(p.price) << "\n";
        }
        printSeparator();
        cout << "  Items in Cart : " << cart.size() << "\n";
        cout << "  Cart Total    : " << formatCurrency(total) << "\n";
    }

    // ── 6. Checkout ──────────────────────────
    void checkout() {
        printHeader("CHECKOUT");

        if (cart.empty()) {
            cout << "  [!] Cart is empty. Add products before checkout.\n";
            return;
        }

        double total = accumulate(cart.begin(), cart.end(), 0.0,
            [](double sum, const Product& p){ return sum + p.price; });

        cout << "  Items:\n";
        for (const Product& p : cart)
            cout << "    - " << left << setw(28) << p.name
                 << formatCurrency(p.price) << "\n";

        printSeparator();
        cout << "  Total Amount  : " << formatCurrency(total) << "\n\n";
        cout << "  Confirm purchase? (y/n): ";
        char confirm;
        cin  >> confirm;
        cin.ignore();

        if (confirm == 'y' || confirm == 'Y') {
            totalRevenue += total;
            productsSold += static_cast<int>(cart.size());
            cart.clear();
            cout << "\n  [✓] Purchase successful! Thank you for shopping.\n";
            cout << "  Receipt sent to your registered email.\n";
        } else {
            cout << "  [!] Checkout cancelled.\n";
        }
    }

    // ── 7. View Sales Summary ────────────────
    void viewSalesSummary() const {
        printHeader("SALES SUMMARY");
        cout << "  Total Revenue      : " << formatCurrency(totalRevenue) << "\n";
        cout << "  Products Sold      : " << productsSold << "\n";
        cout << "  Products in Catalog: " << catalog.size() << "\n";
        cout << "  Items in Cart      : " << cart.size() << "\n";

        if (productsSold > 0)
            cout << "  Avg. Order Value   : "
                 << formatCurrency(totalRevenue / productsSold) << "\n";
    }
};

// ─────────────────────────────────────────────
//  Main menu
// ─────────────────────────────────────────────
void printMenu() {
    cout << "\n";
    cout << "  ╔══════════════════════════════════════╗\n";
    cout << "  ║       🛒  E-COMMERCE STORE  🛒        ║\n";
    cout << "  ╠══════════════════════════════════════╣\n";
    cout << "  ║  1. Add Product                      ║\n";
    cout << "  ║  2. Display Products                 ║\n";
    cout << "  ║  3. Search Product                   ║\n";
    cout << "  ║  4. Add to Cart                      ║\n";
    cout << "  ║  5. View Cart                        ║\n";
    cout << "  ║  6. Checkout                         ║\n";
    cout << "  ║  7. View Sales Summary               ║\n";
    cout << "  ║  0. Exit                             ║\n";
    cout << "  ╚══════════════════════════════════════╝\n";
    cout << "  Choice: ";
}

int main() {
    ECommerceStore store;

    // Pre-load a few sample products
    // (remove this block if you want a completely empty start)
    // store.addProduct() would be used interactively; here we prime the catalog directly
    // *** intentionally left empty so the user adds their own ***

    int choice;
    do {
        printMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }
        cin.ignore();

        switch (choice) {
            case 1: store.addProduct();       break;
            case 2: store.displayProducts();  break;
            case 3: store.searchProduct();    break;
            case 4: store.addToCart();        break;
            case 5: store.viewCart();         break;
            case 6: store.checkout();         break;
            case 7: store.viewSalesSummary(); break;
            case 0: cout << "\n  Goodbye! Happy Shopping! 👋\n\n"; break;
            default: cout << "  [!] Invalid option. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}

/*
    Smart Supermarket DSA System
    Console Based C++ Project

    Final Improved Version

    DSA Concepts Used:
    - Binary Search Tree for product inventory
    - Linked List for cart
    - Linked List for customer/session order history
    - Recursive tree traversal
    - Sorting using vector collection from BST
    - File handling for persistence

    Default Admin Login:
    Username: admin
    Password: admin123

    Compile:
    g++ -std=c++11 main.cpp -o supermarket.exe
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
#include <limits>
#include <iomanip>
#include <cctype>
#include <cstdlib>

using namespace std;

struct Product {
    int code;
    string name;
    double price;
    double discount;
    int stock;
    string category;
    Product* left;
    Product* right;

    Product() {
        code = 0;
        price = 0;
        discount = 0;
        stock = 0;
        left = nullptr;
        right = nullptr;
    }
};

struct CartItem {
    Product* product;
    int quantity;
    CartItem* next;

    CartItem() {
        product = nullptr;
        quantity = 0;
        next = nullptr;
    }
};

struct OrderItem {
    int productCode;
    string productName;
    int quantity;
    double totalCost;
    OrderItem* next;

    OrderItem() {
        productCode = 0;
        quantity = 0;
        totalCost = 0;
        next = nullptr;
    }
};

struct Customer {
    string username;
    string password;
    int loyaltyPoints;
    OrderItem* orderHistory;
    Customer* next;

    Customer() {
        loyaltyPoints = 0;
        orderHistory = nullptr;
        next = nullptr;
    }
};

class ShoppingSystem {
private:
    Product* productRoot;
    Customer* customerHead;
    CartItem* cartHead;
    Customer* currentCustomer;
    bool adminLoggedIn;

    const string dataDir = "data";
    const string customerDir = "data/customers";
    const string orderDir = "data/orders";
    const string logDir = "logs";
    const string productsFile = "data/products.txt";
    const string salesFile = "data/sales.txt";
    const string adminFile = "data/admin.txt";

public:
    ShoppingSystem() {
        productRoot = nullptr;
        customerHead = nullptr;
        cartHead = nullptr;
        currentCustomer = nullptr;
        adminLoggedIn = false;

        createRequiredFolders();
        createDefaultAdmin();
        createSampleProductsIfMissing();
    }

    ~ShoppingSystem() {
        saveProducts();
        destroyBST(productRoot);
        destroyCustomers(customerHead);
        clearCart();
    }

    void run() {
        loadProducts();
        mainMenu();
    }

private:
    // =========================
    // CONSOLE VISUAL HELPERS
    // =========================

    void line(char ch = '=', int length = 78) {
        cout << string(length, ch) << '\n';
    }

    void title(const string& text) {
        cout << "\n";
        line('=');
        cout << "  " << text << '\n';
        line('=');
    }

    void section(const string& text) {
        cout << "\n";
        line('-');
        cout << "  " << text << '\n';
        line('-');
    }

    // =========================
    // BASIC HELPERS
    // =========================

    void createRequiredFolders() {
#ifdef _WIN32
        system("if not exist data mkdir data");
        system("if not exist data\\customers mkdir data\\customers");
        system("if not exist data\\orders mkdir data\\orders");
        system("if not exist logs mkdir logs");
#else
        system("mkdir -p data/customers data/orders logs");
#endif
    }

    void createDefaultAdmin() {
        ifstream check(adminFile.c_str());
        if (check.good()) return;

        ofstream file(adminFile.c_str());
        file << "admin|admin123\n";
    }

    void createSampleProductsIfMissing() {
        ifstream check(productsFile.c_str());
        if (check.good()) return;

        ofstream file(productsFile.c_str());
        if (!file) return;

        file << "1001|Apple Juice|250.00|5.00|20|Beverages\n";
        file << "1002|Chocolate Biscuits|180.00|0.00|35|Snacks\n";
        file << "1003|Milk Pack|220.00|10.00|18|Dairy\n";
        file << "1004|Rice Bag 5KG|1650.00|3.00|12|Grocery\n";
        file << "1005|Shampoo Bottle|650.00|7.00|10|Personal Care\n";
    }

    string trim(const string& s) {
        size_t start = s.find_first_not_of(" \t\n\r");
        if (start == string::npos) return "";
        size_t end = s.find_last_not_of(" \t\n\r");
        return s.substr(start, end - start + 1);
    }

    string toLower(string text) {
        transform(text.begin(), text.end(), text.begin(), [](unsigned char c) {
            return static_cast<char>(tolower(c));
        });
        return text;
    }

    static string toLowerStatic(string text) {
        transform(text.begin(), text.end(), text.begin(), [](unsigned char c) {
            return static_cast<char>(tolower(c));
        });
        return text;
    }

    bool isYes(const string& input) {
        string value = toLower(trim(input));
        return value == "yes" || value == "y";
    }

    bool isNo(const string& input) {
        string value = toLower(trim(input));
        return value == "no" || value == "n";
    }

    string getYesNo(const string& prompt) {
        string input;
        while (true) {
            cout << prompt;
            getline(cin, input);
            input = trim(input);

            if (isYes(input) || isNo(input)) return toLower(input);

            cout << "Invalid choice. Please enter yes/y or no/n.\n";
        }
    }

    int getInt(const string& prompt, int minValue, int maxValue = numeric_limits<int>::max()) {
        int value;
        while (true) {
            cout << prompt;
            cin >> value;

            if (cin.fail()) {
                cout << "Invalid input. Please enter a valid number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            if (value < minValue || value > maxValue) {
                cout << "Value must be between " << minValue << " and " << maxValue << ".\n";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }

    double getDouble(const string& prompt, double minValue, double maxValue = numeric_limits<double>::max()) {
        double value;
        while (true) {
            cout << prompt;
            cin >> value;

            if (cin.fail()) {
                cout << "Invalid input. Please enter a valid number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            if (value < minValue || value > maxValue) {
                cout << "Value must be between " << minValue << " and " << maxValue << ".\n";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }

    string getLineRequired(const string& prompt) {
        string value;
        while (true) {
            cout << prompt;
            getline(cin, value);
            value = trim(value);

            if (!value.empty()) return value;

            cout << "Input cannot be empty. Try again.\n";
        }
    }

    string getLineOptional(const string& prompt) {
        string value;
        cout << prompt;
        getline(cin, value);
        return trim(value);
    }

    vector<string> split(const string& line, char delimiter) {
        vector<string> tokens;
        string token;
        stringstream ss(line);

        while (getline(ss, token, delimiter)) {
            tokens.push_back(token);
        }

        return tokens;
    }

    bool isValidUsername(const string& username) {
        if (username.empty()) return false;

        for (char c : username) {
            if (!isalnum(static_cast<unsigned char>(c)) && c != '_') {
                return false;
            }
        }

        return true;
    }

    string getValidUsername(const string& prompt) {
        string username;
        while (true) {
            username = getLineRequired(prompt);

            if (isValidUsername(username)) return username;

            cout << "Username can only contain letters, numbers, and underscore (_).\n";
        }
    }

    double discountedPrice(const Product* p) const {
        return p->price * (1.0 - p->discount / 100.0);
    }

    void logMessage(const string& filename, const string& message) {
        ofstream file((logDir + "/" + filename).c_str(), ios::app);
        if (file) file << message << '\n';
    }

    // =========================
    // MEMORY CLEANUP
    // =========================

    void destroyBST(Product* root) {
        if (!root) return;

        destroyBST(root->left);
        destroyBST(root->right);
        delete root;
    }

    void destroyOrders(OrderItem* head) {
        while (head) {
            OrderItem* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void destroyCustomers(Customer* head) {
        while (head) {
            Customer* temp = head;
            head = head->next;
            destroyOrders(temp->orderHistory);
            delete temp;
        }
    }

    void clearCart() {
        while (cartHead) {
            CartItem* temp = cartHead;
            cartHead = cartHead->next;
            delete temp;
        }
    }

    // =========================
    // BST OPERATIONS
    // =========================

    Product* findProduct(Product* root, int code) {
        if (!root || root->code == code) return root;

        if (code < root->code) return findProduct(root->left, code);

        return findProduct(root->right, code);
    }

    Product* insertProduct(Product* root, Product* product) {
        if (!root) return product;

        if (product->code < root->code) {
            root->left = insertProduct(root->left, product);
        } else if (product->code > root->code) {
            root->right = insertProduct(root->right, product);
        } else {
            delete product;
        }

        return root;
    }

    Product* findMin(Product* root) {
        while (root && root->left) root = root->left;
        return root;
    }

    Product* deleteProductFromBST(Product* root, int code) {
        if (!root) return nullptr;

        if (code < root->code) {
            root->left = deleteProductFromBST(root->left, code);
        } else if (code > root->code) {
            root->right = deleteProductFromBST(root->right, code);
        } else {
            if (!root->left) {
                Product* temp = root->right;
                delete root;
                return temp;
            }

            if (!root->right) {
                Product* temp = root->left;
                delete root;
                return temp;
            }

            Product* successor = findMin(root->right);
            root->code = successor->code;
            root->name = successor->name;
            root->price = successor->price;
            root->discount = successor->discount;
            root->stock = successor->stock;
            root->category = successor->category;
            root->right = deleteProductFromBST(root->right, successor->code);
        }

        return root;
    }

    void collectProducts(Product* root, vector<Product*>& products) {
        if (!root) return;

        collectProducts(root->left, products);
        products.push_back(root);
        collectProducts(root->right, products);
    }

    int getMaxProductCode(Product* root) {
        if (!root) return 1000;

        while (root->right) root = root->right;

        return root->code;
    }

    int generateNextProductCode() {
        return getMaxProductCode(productRoot) + 1;
    }

    bool productNameExists(const string& name) {
        vector<Product*> products;
        collectProducts(productRoot, products);

        for (Product* p : products) {
            if (toLower(p->name) == toLower(name)) return true;
        }

        return false;
    }

    void displayProductTable(const vector<Product*>& products) {
        if (products.empty()) {
            cout << "No products found.\n";
            return;
        }

        cout << left << setw(8) << "Code"
             << setw(24) << "Name"
             << setw(12) << "Price"
             << setw(12) << "Discount"
             << setw(10) << "Stock"
             << setw(18) << "Category" << '\n';

        line('-', 84);

        for (Product* p : products) {
            cout << left << setw(8) << p->code
                 << setw(24) << p->name.substr(0, 22)
                 << "$" << setw(11) << fixed << setprecision(2) << p->price
                 << setw(11) << (to_string((int)p->discount) + "%")
                 << setw(10) << p->stock
                 << setw(18) << p->category.substr(0, 16) << '\n';
        }
    }

    // =========================
    // FILE HANDLING
    // =========================

    void saveProductsRecursive(Product* root, ofstream& file) {
        if (!root) return;

        saveProductsRecursive(root->left, file);

        file << root->code << '|'
             << root->name << '|'
             << fixed << setprecision(2) << root->price << '|'
             << root->discount << '|'
             << root->stock << '|'
             << root->category << '\n';

        saveProductsRecursive(root->right, file);
    }

    void loadProducts() {
        ifstream file(productsFile.c_str());

        if (!file) {
            cout << "No product file found. Starting with empty inventory.\n";
            return;
        }

        string lineText;
        int loaded = 0;

        while (getline(file, lineText)) {
            lineText = trim(lineText);

            if (lineText.empty()) continue;

            vector<string> fields = split(lineText, '|');

            if (fields.size() != 6) continue;

            try {
                Product* p = new Product();

                p->code = stoi(fields[0]);
                p->name = trim(fields[1]);
                p->price = stod(fields[2]);
                p->discount = stod(fields[3]);
                p->stock = stoi(fields[4]);
                p->category = trim(fields[5]);

                if (p->code <= 0 || p->price < 0 || p->discount < 0 || p->discount > 100 || p->stock < 0 || p->name.empty() || p->category.empty()) {
                    delete p;
                    continue;
                }

                productRoot = insertProduct(productRoot, p);
                loaded++;
            } catch (...) {
                // Corrupted rows are skipped to prevent crashes.
            }
        }

        if (loaded > 0) {
            cout << loaded << " product(s) loaded successfully.\n";
        }
    }

    void saveProducts() {
        ofstream file(productsFile.c_str());

        if (!file) {
            cout << "Error: Unable to save products.\n";
            return;
        }

        saveProductsRecursive(productRoot, file);
    }

    // =========================
    // CUSTOMER AND LOGIN
    // =========================

    Customer* findCustomerInMemory(const string& username) {
        Customer* curr = customerHead;

        while (curr) {
            if (curr->username == username) return curr;
            curr = curr->next;
        }

        return nullptr;
    }

    Customer* addCustomerToMemory(const string& username, const string& password, int points) {
        Customer* existing = findCustomerInMemory(username);
        if (existing) return existing;

        Customer* customer = new Customer();
        customer->username = username;
        customer->password = password;
        customer->loyaltyPoints = points;
        customer->next = customerHead;
        customerHead = customer;

        return customer;
    }

    string customerFilePath(const string& username) {
        return customerDir + "/" + username + ".txt";
    }

    string orderFilePath(const string& username) {
        return orderDir + "/" + username + "_orders.txt";
    }

    string wishlistFilePath(const string& username) {
        return customerDir + "/" + username + "_wishlist.txt";
    }

    bool validateAdmin(const string& username, const string& password) {
        ifstream file(adminFile.c_str());

        string lineText;
        if (!getline(file, lineText)) return false;

        vector<string> fields = split(lineText, '|');

        return fields.size() == 2 && username == fields[0] && password == fields[1];
    }

    bool loadCustomerCredentials(const string& username, string& password, int& points) {
        ifstream file(customerFilePath(username).c_str());

        if (!file) return false;

        string lineText;
        if (!getline(file, lineText)) return false;

        vector<string> fields = split(lineText, '|');

        if (fields.size() != 2) return false;

        password = fields[0];

        try {
            points = stoi(fields[1]);
        } catch (...) {
            points = 0;
        }

        return true;
    }

    void saveCustomer(Customer* customer) {
        if (!customer) return;

        ofstream file(customerFilePath(customer->username).c_str());

        if (file) {
            file << customer->password << '|' << customer->loyaltyPoints << '\n';
        }
    }

    void loadOrderHistory(Customer* customer) {
        if (!customer || customer->orderHistory) return;

        ifstream file(orderFilePath(customer->username).c_str());
        if (!file) return;

        string lineText;

        while (getline(file, lineText)) {
            vector<string> fields = split(lineText, '|');

            if (fields.size() != 4) continue;

            try {
                OrderItem* item = new OrderItem();

                item->productCode = stoi(fields[0]);
                item->productName = fields[1];
                item->quantity = stoi(fields[2]);
                item->totalCost = stod(fields[3]);
                item->next = customer->orderHistory;
                customer->orderHistory = item;
            } catch (...) {
                // Bad order rows are skipped.
            }
        }
    }

    void login() {
        title("LOGIN");

        string username = getLineRequired("Username: ");
        string password = getLineRequired("Password: ");

        if (validateAdmin(username, password)) {
            adminLoggedIn = true;
            currentCustomer = nullptr;
            clearCart();

            cout << "Admin login successful.\n";
            adminMenu();
            return;
        }

        if (!isValidUsername(username)) {
            cout << "Invalid username format.\n";
            return;
        }

        string savedPassword;
        int points = 0;

        if (!loadCustomerCredentials(username, savedPassword, points) || savedPassword != password) {
            cout << "Invalid username or password.\n";
            return;
        }

        currentCustomer = addCustomerToMemory(username, password, points);
        loadOrderHistory(currentCustomer);
        adminLoggedIn = false;
        clearCart();

        cout << "Welcome, " << username << ".\n";
        customerMenu();
    }

    void registerCustomer() {
        title("CUSTOMER REGISTRATION");

        string username = getValidUsername("Choose username: ");

        if (toLower(username) == "admin") {
            cout << "This username is reserved.\n";
            return;
        }

        ifstream existing(customerFilePath(username).c_str());
        if (existing.good()) {
            cout << "Username already exists. Please login.\n";
            return;
        }

        string password = getLineRequired("Choose password: ");
        string confirm = getLineRequired("Confirm password: ");

        if (password != confirm) {
            cout << "Passwords do not match.\n";
            return;
        }

        Customer* customer = addCustomerToMemory(username, password, 0);
        saveCustomer(customer);

        currentCustomer = customer;
        adminLoggedIn = false;
        clearCart();

        cout << "Registration successful. Welcome, " << username << ".\n";
        customerMenu();
    }

    void logout() {
        if (currentCustomer) saveCustomer(currentCustomer);

        currentCustomer = nullptr;
        adminLoggedIn = false;
        clearCart();

        cout << "Logged out successfully.\n";
    }

    // =========================
    // ADMIN FEATURES
    // =========================

    void addProduct() {
        string again;

        do {
            title("ADD PRODUCT");

            int code = generateNextProductCode();
            cout << "Auto Generated Product Code: " << code << '\n';

            string name = getLineRequired("Product name: ");

            if (productNameExists(name)) {
                string proceed = getYesNo("A product with this name already exists. Continue anyway? (yes/no): ");
                if (isNo(proceed)) {
                    cout << "Product addition cancelled.\n";
                    again = getYesNo("Do you want to add another product? (yes/no): ");
                    continue;
                }
            }

            Product* p = new Product();

            p->code = code;
            p->name = name;
            p->price = getDouble("Price: ", 0.01);
            p->discount = getDouble("Discount percentage (0-100): ", 0, 100);
            p->stock = getInt("Stock quantity: ", 0);
            p->category = getLineRequired("Category: ");

            productRoot = insertProduct(productRoot, p);
            saveProducts();

            logMessage("product_log.txt", "ADD | " + to_string(code) + " | " + p->name);

            cout << "Product added successfully.\n";

            vector<Product*> one;
            one.push_back(p);
            displayProductTable(one);

            again = getYesNo("Do you want to add another product? (yes/no): ");

        } while (isYes(again));

        cout << "Returning to admin panel.\n";
    }

    void editProduct() {
        if (!productRoot) {
            cout << "No products available to edit.\n";
            return;
        }

        string again;

        do {
            title("EDIT PRODUCT");

            vector<Product*> allProducts;
            collectProducts(productRoot, allProducts);
            displayProductTable(allProducts);

            int code = getInt("Enter product code: ", 1);
            Product* p = findProduct(productRoot, code);

            if (!p) {
                cout << "Product not found.\n";
            } else {
                cout << "Current details:\n";

                vector<Product*> one;
                one.push_back(p);
                displayProductTable(one);

                string name = getLineOptional("New name (Enter to keep): ");
                if (!name.empty()) p->name = name;

                string priceInput = getLineOptional("New price (Enter to keep): ");
                if (!priceInput.empty()) {
                    try {
                        double price = stod(priceInput);
                        if (price > 0) p->price = price;
                        else cout << "Invalid price ignored.\n";
                    } catch (...) {
                        cout << "Invalid price ignored.\n";
                    }
                }

                string discountInput = getLineOptional("New discount 0-100 (Enter to keep): ");
                if (!discountInput.empty()) {
                    try {
                        double discount = stod(discountInput);
                        if (discount >= 0 && discount <= 100) p->discount = discount;
                        else cout << "Invalid discount ignored.\n";
                    } catch (...) {
                        cout << "Invalid discount ignored.\n";
                    }
                }

                string stockInput = getLineOptional("New stock (Enter to keep): ");
                if (!stockInput.empty()) {
                    try {
                        int stock = stoi(stockInput);
                        if (stock >= 0) p->stock = stock;
                        else cout << "Invalid stock ignored.\n";
                    } catch (...) {
                        cout << "Invalid stock ignored.\n";
                    }
                }

                string category = getLineOptional("New category (Enter to keep): ");
                if (!category.empty()) p->category = category;

                saveProducts();
                logMessage("product_log.txt", "EDIT | " + to_string(code) + " | " + p->name);

                cout << "Product updated successfully.\n";
            }

            again = getYesNo("Do you want to edit another product? (yes/no): ");

        } while (isYes(again));

        cout << "Returning to admin panel.\n";
    }

    void deleteProduct() {
        if (!productRoot) {
            cout << "No products available to delete.\n";
            return;
        }

        string again;

        do {
            title("DELETE PRODUCT");

            vector<Product*> products;
            collectProducts(productRoot, products);
            displayProductTable(products);

            int code = getInt("Enter product code to delete: ", 1);
            Product* p = findProduct(productRoot, code);

            if (!p) {
                cout << "Product not found.\n";
            } else {
                cout << "\nSelected Product:\n";

                vector<Product*> one;
                one.push_back(p);
                displayProductTable(one);

                string confirm = getYesNo("Are you sure you want to delete this product? (yes/no): ");

                if (isYes(confirm)) {
                    string deletedName = p->name;

                    productRoot = deleteProductFromBST(productRoot, code);
                    saveProducts();

                    logMessage("product_log.txt", "DELETE | " + to_string(code) + " | " + deletedName);

                    cout << "Product deleted successfully.\n";
                } else {
                    cout << "Product deletion cancelled.\n";
                }
            }

            if (!productRoot) {
                cout << "No more products left to delete.\n";
                break;
            }

            again = getYesNo("Do you want to delete another product? (yes/no): ");

        } while (isYes(again));

        cout << "Returning to admin panel.\n";
    }

    void listProducts() {
        title("ALL PRODUCTS");

        vector<Product*> products;
        collectProducts(productRoot, products);
        displayProductTable(products);
    }

    void listByCategory() {
        string category = getLineRequired("Enter category: ");

        vector<Product*> products;
        vector<Product*> filtered;

        collectProducts(productRoot, products);

        for (Product* p : products) {
            if (toLower(p->category) == toLower(category)) {
                filtered.push_back(p);
            }
        }

        title("PRODUCTS IN CATEGORY: " + category);
        displayProductTable(filtered);
    }

    void searchProducts() {
        title("SEARCH PRODUCTS");

        cout << "1. Search by name\n";
        cout << "2. Search by price range\n";

        int choice = getInt("Choice: ", 1, 2);

        vector<Product*> products;
        vector<Product*> result;

        collectProducts(productRoot, products);

        if (choice == 1) {
            string term = toLower(getLineRequired("Enter name or keyword: "));

            for (Product* p : products) {
                if (toLower(p->name).find(term) != string::npos) {
                    result.push_back(p);
                }
            }
        } else {
            double minPrice = getDouble("Minimum price: ", 0);
            double maxPrice = getDouble("Maximum price: ", minPrice);

            for (Product* p : products) {
                if (p->price >= minPrice && p->price <= maxPrice) {
                    result.push_back(p);
                }
            }
        }

        displayProductTable(result);
    }

    void lowStockAlert() {
        int threshold = getInt("Enter stock threshold: ", 1);

        vector<Product*> products;
        vector<Product*> result;

        collectProducts(productRoot, products);

        for (Product* p : products) {
            if (p->stock < threshold) {
                result.push_back(p);
            }
        }

        title("LOW STOCK PRODUCTS");
        displayProductTable(result);
    }

    void sortProducts() {
        vector<Product*> products;
        collectProducts(productRoot, products);

        if (products.empty()) {
            cout << "No products available.\n";
            return;
        }

        title("SORT PRODUCTS");

        cout << "1. By name\n";
        cout << "2. By price\n";
        cout << "3. By stock\n";

        int choice = getInt("Choice: ", 1, 3);

        if (choice == 1) {
            sort(products.begin(), products.end(), [](Product* a, Product* b) {
                return toLowerStatic(a->name) < toLowerStatic(b->name);
            });
        } else if (choice == 2) {
            sort(products.begin(), products.end(), [](Product* a, Product* b) {
                return a->price < b->price;
            });
        } else {
            sort(products.begin(), products.end(), [](Product* a, Product* b) {
                return a->stock < b->stock;
            });
        }

        displayProductTable(products);
    }

    void createPromotion() {
        vector<Product*> products;
        collectProducts(productRoot, products);

        if (products.empty()) {
            cout << "No products available.\n";
            return;
        }

        title("CREATE PROMOTION");

        cout << "1. Specific product\n";
        cout << "2. Category\n";
        cout << "3. All products\n";

        int choice = getInt("Choice: ", 1, 3);
        double discount = getDouble("Discount percentage: ", 0, 100);

        if (choice == 1) {
            int code = getInt("Product code: ", 1);
            Product* p = findProduct(productRoot, code);

            if (!p) {
                cout << "Product not found.\n";
                return;
            }

            p->discount = discount;
            cout << "Discount applied to " << p->name << ".\n";
        } else if (choice == 2) {
            string category = getLineRequired("Category: ");
            int count = 0;

            for (Product* p : products) {
                if (toLower(p->category) == toLower(category)) {
                    p->discount = discount;
                    count++;
                }
            }

            cout << "Discount applied to " << count << " product(s).\n";
        } else {
            for (Product* p : products) {
                p->discount = discount;
            }

            cout << "Discount applied to all products.\n";
        }

        saveProducts();
        logMessage("promotion_log.txt", "PROMOTION | " + to_string(discount) + "%");
    }

    void viewAnalytics() {
        vector<Product*> products;
        collectProducts(productRoot, products);

        int totalProducts = static_cast<int>(products.size());
        int lowStock = 0;
        double inventoryValue = 0;
        map<string, int> categoryCount;

        for (Product* p : products) {
            if (p->stock < 10) lowStock++;
            inventoryValue += discountedPrice(p) * p->stock;
            categoryCount[p->category]++;
        }

        title("INVENTORY ANALYTICS");

        cout << left << setw(30) << "Total products:" << totalProducts << '\n';
        cout << left << setw(30) << "Low stock products (<10):" << lowStock << '\n';
        cout << left << setw(30) << "Total inventory value:" << "$" << fixed << setprecision(2) << inventoryValue << '\n';

        section("CATEGORY-WISE COUNT");

        if (categoryCount.empty()) {
            cout << "No category data available.\n";
        } else {
            for (auto& item : categoryCount) {
                cout << "- " << item.first << ": " << item.second << '\n';
            }
        }
    }

    void salesReport() {
        ifstream file(salesFile.c_str());

        if (!file) {
            cout << "No sales data available yet.\n";
            return;
        }

        map<int, pair<int, double> > sales;
        map<int, string> productNames;

        string lineText;

        while (getline(file, lineText)) {
            vector<string> fields = split(lineText, '|');

            if (fields.size() != 4) continue;

            try {
                int code = stoi(fields[0]);
                string name = fields[1];
                int qty = stoi(fields[2]);
                double total = stod(fields[3]);

                sales[code].first += qty;
                sales[code].second += total;
                productNames[code] = name;
            } catch (...) {
                // Skip bad sales row.
            }
        }

        if (sales.empty()) {
            cout << "No valid sales data found.\n";
            return;
        }

        title("SALES REPORT");

        cout << left << setw(8) << "Code"
             << setw(24) << "Product"
             << setw(12) << "Quantity"
             << setw(12) << "Revenue" << '\n';

        line('-', 60);

        int totalQty = 0;
        double totalRevenue = 0;
        int bestCode = -1;
        int bestQty = -1;

        for (auto& item : sales) {
            int code = item.first;
            int qty = item.second.first;
            double revenue = item.second.second;

            cout << left << setw(8) << code
                 << setw(24) << productNames[code].substr(0, 22)
                 << setw(12) << qty
                 << "$" << fixed << setprecision(2) << revenue << '\n';

            totalQty += qty;
            totalRevenue += revenue;

            if (qty > bestQty) {
                bestQty = qty;
                bestCode = code;
            }
        }

        line('-', 60);

        cout << "Total items sold: " << totalQty << '\n';
        cout << "Total revenue: $" << fixed << setprecision(2) << totalRevenue << '\n';

        if (bestCode != -1) {
            cout << "Most sold product: " << productNames[bestCode] << " (" << bestQty << " sold)\n";
        }
    }

    // =========================
    // CUSTOMER FEATURES
    // =========================

    int quantityAlreadyInCart(Product* product) {
        int quantity = 0;

        CartItem* curr = cartHead;

        while (curr) {
            if (curr->product == product) {
                quantity += curr->quantity;
            }

            curr = curr->next;
        }

        return quantity;
    }

    void browseProducts() {
        title("AVAILABLE PRODUCTS");

        vector<Product*> products;
        collectProducts(productRoot, products);
        displayProductTable(products);
    }

    bool wishlistContains(int code) {
        if (!currentCustomer) return false;

        ifstream file(wishlistFilePath(currentCustomer->username).c_str());
        string lineText;

        while (getline(file, lineText)) {
            vector<string> fields = split(lineText, '|');

            if (fields.size() >= 1) {
                try {
                    if (stoi(fields[0]) == code) return true;
                } catch (...) {
                    // Ignore bad wishlist row.
                }
            }
        }

        return false;
    }

    void saveWishlistProduct(Product* p) {
        if (!currentCustomer || !p) return;

        if (wishlistContains(p->code)) {
            cout << "Product already exists in wishlist.\n";
            return;
        }

        ofstream file(wishlistFilePath(currentCustomer->username).c_str(), ios::app);

        if (!file) {
            cout << "Unable to save wishlist.\n";
            return;
        }

        file << p->code << '|' << p->name << '|' << fixed << setprecision(2) << p->price << '\n';

        cout << "Product added to wishlist.\n";
    }

    void addToCart() {
        if (!currentCustomer) {
            cout << "Login first.\n";
            return;
        }

        string again;

        do {
            browseProducts();

            vector<Product*> allProducts;
            collectProducts(productRoot, allProducts);

            if (allProducts.empty()) {
                cout << "No products available.\n";
                return;
            }

            int code = getInt("Enter product code: ", 1);
            Product* p = findProduct(productRoot, code);

            if (!p) {
                cout << "Product not found.\n";
            } else if (p->stock <= 0) {
                cout << "Product is currently out of stock.\n";

                string wishlistChoice = getYesNo("Do you want to add this product to wishlist? (yes/no): ");
                if (isYes(wishlistChoice)) {
                    saveWishlistProduct(p);
                }
            } else {
                int alreadyInCart = quantityAlreadyInCart(p);
                int available = p->stock - alreadyInCart;

                if (available <= 0) {
                    cout << "You already added all available stock of this product to cart.\n";

                    string wishlistChoice = getYesNo("Do you want to add it to wishlist for later? (yes/no): ");
                    if (isYes(wishlistChoice)) {
                        saveWishlistProduct(p);
                    }
                } else {
                    cout << "Selected Product: " << p->name << '\n';
                    cout << "Available quantity: " << available << '\n';

                    int quantity = getInt("Quantity: ", 1, available);

                    CartItem* curr = cartHead;
                    bool foundInCart = false;

                    while (curr) {
                        if (curr->product == p) {
                            curr->quantity += quantity;
                            foundInCart = true;
                            cout << "Cart quantity updated successfully.\n";
                            break;
                        }

                        curr = curr->next;
                    }

                    if (!foundInCart) {
                        CartItem* item = new CartItem();
                        item->product = p;
                        item->quantity = quantity;
                        item->next = cartHead;
                        cartHead = item;

                        cout << "Product added to cart successfully.\n";
                    }

                    viewCart();
                }
            }

            again = getYesNo("Do you want to add another item to cart? (yes/no): ");

        } while (isYes(again));

        cout << "Returning to customer panel.\n";
    }

    void viewCart() {
        if (!cartHead) {
            cout << "Cart is empty.\n";
            return;
        }

        title("SHOPPING CART");

        cout << left << setw(8) << "Code"
             << setw(24) << "Product"
             << setw(10) << "Qty"
             << setw(12) << "Price"
             << setw(12) << "Discount"
             << setw(12) << "Subtotal" << '\n';

        line('-', 78);

        double grandTotal = 0;

        CartItem* curr = cartHead;

        while (curr) {
            double priceAfterDiscount = discountedPrice(curr->product);
            double subtotal = priceAfterDiscount * curr->quantity;
            grandTotal += subtotal;

            cout << left << setw(8) << curr->product->code
                 << setw(24) << curr->product->name.substr(0, 22)
                 << setw(10) << curr->quantity
                 << "$" << setw(11) << fixed << setprecision(2) << curr->product->price
                 << setw(11) << (to_string((int)curr->product->discount) + "%")
                 << "$" << fixed << setprecision(2) << subtotal << '\n';

            curr = curr->next;
        }

        line('-', 78);
        cout << "Grand total: $" << fixed << setprecision(2) << grandTotal << '\n';
    }

    void modifyCart() {
        if (!cartHead) {
            cout << "Cart is empty.\n";
            return;
        }

        string again;

        do {
            viewCart();

            int code = getInt("Enter product code to modify: ", 1);

            CartItem* curr = cartHead;
            CartItem* prev = nullptr;

            while (curr && curr->product->code != code) {
                prev = curr;
                curr = curr->next;
            }

            if (!curr) {
                cout << "Product not found in cart.\n";
            } else {
                int newQty = getInt("New quantity (0 to remove): ", 0, curr->product->stock);

                if (newQty == 0) {
                    if (prev) prev->next = curr->next;
                    else cartHead = curr->next;

                    delete curr;
                    cout << "Product removed from cart.\n";
                } else {
                    curr->quantity = newQty;
                    cout << "Cart updated.\n";
                }
            }

            if (!cartHead) {
                cout << "Cart is now empty.\n";
                break;
            }

            again = getYesNo("Do you want to modify another cart item? (yes/no): ");

        } while (isYes(again));
    }

    void placeOrder() {
        if (!currentCustomer) {
            cout << "Login first.\n";
            return;
        }

        if (!cartHead) {
            cout << "Cart is empty.\n";
            return;
        }

        CartItem* check = cartHead;

        while (check) {
            if (check->quantity > check->product->stock) {
                cout << "Order cannot be placed. Stock changed for " << check->product->name << ".\n";
                return;
            }

            check = check->next;
        }

        viewCart();

        string confirm = getYesNo("Confirm order? (yes/no): ");

        if (isNo(confirm)) {
            cout << "Order cancelled.\n";
            return;
        }

        ofstream orderFile(orderFilePath(currentCustomer->username).c_str(), ios::app);
        ofstream saleFile(salesFile.c_str(), ios::app);

        double orderTotal = 0;

        CartItem* curr = cartHead;

        while (curr) {
            Product* p = curr->product;
            int qty = curr->quantity;
            double total = discountedPrice(p) * qty;

            p->stock -= qty;
            orderTotal += total;

            OrderItem* order = new OrderItem();
            order->productCode = p->code;
            order->productName = p->name;
            order->quantity = qty;
            order->totalCost = total;
            order->next = currentCustomer->orderHistory;
            currentCustomer->orderHistory = order;

            if (orderFile) {
                orderFile << p->code << '|' << p->name << '|' << qty << '|' << fixed << setprecision(2) << total << '\n';
            }

            if (saleFile) {
                saleFile << p->code << '|' << p->name << '|' << qty << '|' << fixed << setprecision(2) << total << '\n';
            }

            curr = curr->next;
        }

        int points = static_cast<int>(orderTotal / 10.0);
        currentCustomer->loyaltyPoints += points;

        saveCustomer(currentCustomer);
        saveProducts();
        clearCart();

        title("ORDER PLACED SUCCESSFULLY");

        cout << "Order total: $" << fixed << setprecision(2) << orderTotal << '\n';
        cout << "Loyalty points earned: " << points << '\n';
        cout << "Total loyalty points: " << currentCustomer->loyaltyPoints << '\n';
    }

    void viewOrderHistory() {
        if (!currentCustomer) {
            cout << "Login first.\n";
            return;
        }

        loadOrderHistory(currentCustomer);

        if (!currentCustomer->orderHistory) {
            cout << "No order history found.\n";
            return;
        }

        title("ORDER HISTORY");

        cout << left << setw(8) << "Code"
             << setw(24) << "Product"
             << setw(10) << "Qty"
             << setw(12) << "Total" << '\n';

        line('-', 54);

        double totalSpent = 0;

        OrderItem* curr = currentCustomer->orderHistory;

        while (curr) {
            cout << left << setw(8) << curr->productCode
                 << setw(24) << curr->productName.substr(0, 22)
                 << setw(10) << curr->quantity
                 << "$" << fixed << setprecision(2) << curr->totalCost << '\n';

            totalSpent += curr->totalCost;
            curr = curr->next;
        }

        line('-', 54);

        cout << "Total spent: $" << fixed << setprecision(2) << totalSpent << '\n';
        cout << "Loyalty points: " << currentCustomer->loyaltyPoints << '\n';
    }

    void addToWishlist() {
        if (!currentCustomer) {
            cout << "Login first.\n";
            return;
        }

        browseProducts();

        int code = getInt("Enter product code: ", 1);
        Product* p = findProduct(productRoot, code);

        if (!p) {
            cout << "Product not found.\n";
            return;
        }

        saveWishlistProduct(p);
    }

    void viewWishlist() {
        if (!currentCustomer) {
            cout << "Login first.\n";
            return;
        }

        ifstream file(wishlistFilePath(currentCustomer->username).c_str());

        if (!file) {
            cout << "Wishlist is empty.\n";
            return;
        }

        title("WISHLIST");

        cout << left << setw(8) << "Code"
             << setw(24) << "Product"
             << setw(12) << "Price" << '\n';

        line('-', 44);

        string lineText;
        bool found = false;

        while (getline(file, lineText)) {
            vector<string> fields = split(lineText, '|');

            if (fields.size() != 3) continue;

            cout << left << setw(8) << fields[0]
                 << setw(24) << fields[1].substr(0, 22)
                 << "$" << fields[2] << '\n';

            found = true;
        }

        if (!found) {
            cout << "Wishlist is empty.\n";
        }
    }

    // =========================
    // MENUS
    // =========================

    void mainMenu() {
        while (true) {
            title("SMART SUPERMARKET DSA SYSTEM");

            cout << "1. Login\n";
            cout << "2. Register as Customer\n";
            cout << "3. Exit\n";

            int choice = getInt("Enter choice: ", 1, 3);

            switch (choice) {
                case 1:
                    login();
                    break;

                case 2:
                    registerCustomer();
                    break;

                case 3:
                    saveProducts();
                    cout << "Data saved. Goodbye.\n";
                    return;
            }
        }
    }

    void adminMenu() {
        while (adminLoggedIn) {
            title("ADMIN PANEL");

            cout << "1. Add Product\n";
            cout << "2. Edit Product\n";
            cout << "3. Delete Product\n";
            cout << "4. List All Products\n";
            cout << "5. List Products by Category\n";
            cout << "6. Search Products\n";
            cout << "7. Low Stock Alert\n";
            cout << "8. Sort Products\n";
            cout << "9. Create Promotion\n";
            cout << "10. View Inventory Analytics\n";
            cout << "11. Generate Sales Report\n";
            cout << "12. Logout\n";

            int choice = getInt("Enter choice: ", 1, 12);

            switch (choice) {
                case 1:
                    addProduct();
                    break;

                case 2:
                    editProduct();
                    break;

                case 3:
                    deleteProduct();
                    break;

                case 4:
                    listProducts();
                    break;

                case 5:
                    listByCategory();
                    break;

                case 6:
                    searchProducts();
                    break;

                case 7:
                    lowStockAlert();
                    break;

                case 8:
                    sortProducts();
                    break;

                case 9:
                    createPromotion();
                    break;

                case 10:
                    viewAnalytics();
                    break;

                case 11:
                    salesReport();
                    break;

                case 12:
                    logout();
                    break;
            }
        }
    }

    void customerMenu() {
        while (currentCustomer) {
            title("CUSTOMER PANEL");

            cout << "Logged in as: " << currentCustomer->username
                 << " | Points: " << currentCustomer->loyaltyPoints << "\n\n";

            cout << "1. Browse Products\n";
            cout << "2. Search Products\n";
            cout << "3. Add Items to Cart\n";
            cout << "4. View Cart\n";
            cout << "5. Modify Cart\n";
            cout << "6. Place Order\n";
            cout << "7. View Order History\n";
            cout << "8. Add to Wishlist\n";
            cout << "9. View Wishlist\n";
            cout << "10. Logout\n";

            int choice = getInt("Enter choice: ", 1, 10);

            switch (choice) {
                case 1:
                    browseProducts();
                    break;

                case 2:
                    searchProducts();
                    break;

                case 3:
                    addToCart();
                    break;

                case 4:
                    viewCart();
                    break;

                case 5:
                    modifyCart();
                    break;

                case 6:
                    placeOrder();
                    break;

                case 7:
                    viewOrderHistory();
                    break;

                case 8:
                    addToWishlist();
                    break;

                case 9:
                    viewWishlist();
                    break;

                case 10:
                    logout();
                    break;
            }
        }
    }
};

int main() {
    ShoppingSystem app;
    app.run();
    return 0;
}

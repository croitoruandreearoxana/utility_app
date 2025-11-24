#include <iostream>
#include <string>
#include <map>
#include <iomanip>
#include <limits>
using namespace std;

class Item {
protected:
    string code;
    string name;
    string category;
    double price;
    int stock;

public:
    Item(string c, string n, string cat, double p, int s)
        : code(c), name(n), category(cat), price(p), stock(s) {}

    virtual ~Item() {}

    string getCode() { return code; }
    string getName() { return name; }
    string getCategory() { return category; }
    double getPrice() { return price; }
    int getStock() { return stock; }
    void reduceStock() { if (stock > 0) stock--; }
};

class Drink : public Item {
public:
    Drink(string c, string n, string cat, double p, int s)
        : Item(c, n, cat, p, s) {}
};

class Snack : public Item {
public:
    Snack(string c, string n, string cat, double p, int s)
        : Item(c, n, cat, p, s) {}
};

class Vending {
private:
    map<string, Item*> items;

public:
    Vending() {
        items["D01"] = new Drink("D01", "Black Coffee", "Hot Drinks", 1.95, 4);
        items["D02"] = new Drink("D02", "Green Tea", "Hot Drinks", 1.65, 4);
        items["D03"] = new Drink("D03", "Cola", "Cold Drinks", 1.30, 5);
        items["D04"] = new Drink("D04", "Apple Juice", "Cold Drinks", 1.50, 5);

        items["S01"] = new Snack("S01", "Caramel Biscuit", "Snacks", 1.00, 6);
        items["S02"] = new Snack("S02", "Salted Nuts", "Snacks", 1.20, 6);
        items["S03"] = new Snack("S03", "Energy Bites", "Snacks", 1.80, 4);
    }

    ~Vending() {
        for (auto &i : items) delete i.second;
    }

    void displayMenu() {
        cout << "\n======== SMART VENDING MACHINE ========\n";
        string lastCat = "";
        for (auto &pair : items) {
            Item* it = pair.second;
            if (it->getCategory() != lastCat) {
                lastCat = it->getCategory();
                cout << "\n-- " << lastCat << " --\n";
            }
            cout << it->getCode() << " : " << it->getName()
                 << " (£" << fixed << setprecision(2) << it->getPrice()
                 << ")  Stock: " << it->getStock() << "\n";
        }
        cout << "\nEnter item code (or X to exit): ";
    }

    bool exists(string code) {
        return items.find(code) != items.end();
    }

    bool hasStock(string code) {
        return items[code]->getStock() > 0;
    }

    double priceOf(string code) {
        return items[code]->getPrice();
    }

    string nameOf(string code) {
        return items[code]->getName();
    }

    void dispense(string code) {
        items[code]->reduceStock();
        cout << "\nDispensing: " << nameOf(code) << "\n";
    }

    string suggest(string code) {
        string c = items[code]->getCategory();
        if (c == "Hot Drinks") return "Suggestion: Salted Nuts (£1.20)";
        if (c == "Cold Drinks") return "Suggestion: Caramel Biscuit (£1.00)";
        if (c == "Snacks") return "Suggestion: Apple Juice (£1.50)";
        return "";
    }
};

string inputString() {
    string s;
    getline(cin, s);
    return s;
}

bool validDouble(const string& s, double &out) {
    try {
        size_t idx;
        out = stod(s, &idx);
        return idx == s.size() && out > 0;
    } catch (...) {
        return false;
    }
}

int main() {
    Vending vm;
    double balance = 0.0;

    cout << "Insert money (£): ";
    while (true) {
        string m = inputString();
        if (validDouble(m, balance)) break;
        cout << "Invalid amount. Insert money (£): ";
    }

    while (true) {
        vm.displayMenu();

        string code = inputString();
        if (code == "X" || code == "x") break;

        if (!vm.exists(code)) {
            cout << "Invalid selection.\n";
            continue;
        }

        if (!vm.hasStock(code)) {
            cout << "Item out of stock.\n";
            continue;
        }

        double price = vm.priceOf(code);
        if (balance < price) {
            cout << "Insufficient funds. You need £" << fixed << setprecision(2)
                 << price - balance << " more.\n";
            continue;
        }

        vm.dispense(code);
        balance -= price;

        cout << "Remaining balance: £" << fixed << setprecision(2) << balance << "\n";
        cout << vm.suggest(code) << "\n";

        cout << "Buy another item? (y/n): ";
        string more = inputString();
        if (more == "n" || more == "N") break;
    }

    cout << "\nReturning change: £" << fixed << setprecision(2) << balance << "\n";
    cout << "Thank you for using SmartVend.\n";
    return 0;
}

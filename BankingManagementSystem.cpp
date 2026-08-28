/*
 * Project: Banking Ledger & Fund Transfer System
 * Author: Muhammad Musa Qureshi
 * Tech: C++, Data Structures (Singly Linked List, Dynamic Node Allocation)
 */

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// 1. Account Entity
class Account {
private:
    int id;
    string title;
    double balance;

public:
    Account(int idd, const string& tit, double bala)
        : id(idd), title(tit), balance(bala) {}

    int get_id() const { return id; }
    void set_id(int idd) { id = idd; }

    string get_title() const { return title; }
    void setTitle(const string& tit) { title = tit; }

    double get_balance() const { return balance; }
    void set_balance(double bala) { balance = bala; }

    void displayDetails() const {
        cout << " Account ID: " << setw(6) << left << id
             << " | Title: " << setw(20) << left << title
             << " | Balance: Rs. " << fixed << setprecision(2) << balance << endl;
    }
};

// 2. Singly Linked List Node
class Node {
private:
    Account data;
    Node* next;

public:
    Node(const Account& d) : data(d), next(nullptr) {}

    Account& get_data_ref() { return data; }
    const Account& get_data() const { return data; }
    void set_data(const Account& d) { data = d; }

    Node* get_next() const { return next; }
    void set_next(Node* n) { next = n; }
};

// 3. Business Ledger Controller
class BusinessSystem {
private:
    Node* start;

public:
    BusinessSystem() : start(nullptr) {}

    ~BusinessSystem() {
        Node* current = start;
        while (current != nullptr) {
            Node* temp = current;
            current = current->get_next();
            delete temp;
        }
        start = nullptr;
    }

    void addAccount(int id, const string& title, double balance) {
        Node* x = start;
        while (x != nullptr) {
            if (x->get_data().get_id() == id) {
                cout << "\n❌ Error: Account with ID " << id << " already exists in the ledger.\n";
                return;
            }
            x = x->get_next();
        }

        Node* n = new Node(Account(id, title, balance));
        n->set_next(start);
        start = n;
        cout << "\n✅ Account [" << title << "] created successfully!\n";
    }

    void displayAllAccounts() const {
        if (start == nullptr) {
            cout << "\nℹ️ Ledger is empty. No accounts registered.\n";
            return;
        }

        cout << "\n==================== REGISTERED ACCOUNTS ====================\n";
        Node* x = start;
        while (x != nullptr) {
            x->get_data().displayDetails();
            x = x->get_next();
        }
        cout << "============================================================\n";
    }

    Account* findAccount(int id) {
        Node* x = start;
        while (x != nullptr) {
            if (x->get_data().get_id() == id) {
                return &(x->get_data_ref());
            }
            x = x->get_next();
        }
        return nullptr;
    }

    void Transfer() {
        int from, to;
        string description;
        double amount;

        cout << "\n================ TRANSACTION PORTAL ================\n";
        cout << "Enter Sender Account ID   : ";
        if (!(cin >> from)) { cin.clear(); cin.ignore(1000, '\n'); return; }
        
        cout << "Enter Receiver Account ID : ";
        if (!(cin >> to)) { cin.clear(); cin.ignore(1000, '\n'); return; }

        if (from == to) {
            cout << "\n❌ Error: Cannot transfer funds to the same account ID!\n";
            return;
        }

        cout << "Enter Transfer Amount (Rs): ";
        if (!(cin >> amount) || amount <= 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\n❌ Error: Invalid transfer amount.\n";
            return;
        }

        cout << "Enter Reference / Memo    : ";
        cin.ignore(1000, '\n');
        getline(cin, description);

        Account* fromAccount = findAccount(from);
        Account* toAccount = findAccount(to);

        if (fromAccount == nullptr) {
            cout << "\n❌ Transfer Failed: Sender Account ID [" << from << "] not found.\n";
            return;
        }
        if (toAccount == nullptr) {
            cout << "\n❌ Transfer Failed: Receiver Account ID [" << to << "] not found.\n";
            return;
        }
        if (fromAccount->get_balance() < amount) {
            cout << "\n❌ Transfer Failed: Insufficient funds in sender account.\n";
            return;
        }

        // Atomic Balance Update
        fromAccount->set_balance(fromAccount->get_balance() - amount);
        toAccount->set_balance(toAccount->get_balance() + amount);

        cout << "\n====================================================\n";
        cout << "             TRANSACTION RECEIPT                    \n";
        cout << "====================================================\n";
        cout << "Status         : SUCCESSFUL\n";
        cout << "Sender         : " << fromAccount->get_title() << " (" << from << ")\n";
        cout << "Receiver       : " << toAccount->get_title() << " (" << to << ")\n";
        cout << "Amount Debited : Rs. " << fixed << setprecision(2) << amount << "\n";
        cout << "Reference Memo : " << description << "\n";
        cout << "Sender Balance : Rs. " << fixed << setprecision(2) << fromAccount->get_balance() << "\n";
        cout << "====================================================\n";
    }
};

int main() {
    cout << "====================================================\n";
    cout << "         BANKING LEDGER & TRANSACTION SYSTEM        \n";
    cout << "====================================================\n";

    BusinessSystem system;

    // Default seed accounts
    system.addAccount(101, "Musa Qureshi", 75000.00);
    system.addAccount(102, "Operational Account", 250000.00);

    int choice = 0;
    while (choice != 4) {
        cout << "\n--- MAIN CONTROL PANEL ---\n";
        cout << "1. Open New Account\n";
        cout << "2. View Ledger Summary\n";
        cout << "3. Transfer Funds\n";
        cout << "4. Exit System\n";
        cout << "Enter operation (1-4): ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a valid number.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                int id;
                string title;
                double balance;

                cout << "Enter Account ID: ";
                cin >> id;
                cout << "Enter Account Holder Title: ";
                cin.ignore(1000, '\n');
                getline(cin, title);
                cout << "Enter Opening Balance: ";
                cin >> balance;

                system.addAccount(id, title, balance);
                break;
            }
            case 2:
                system.displayAllAccounts();
                break;
            case 3:
                system.Transfer();
                break;
            case 4:
                cout << "\nTerminating session. Securely clearing ledger memory.\n";
                break;
            default:
                cout << "Invalid option! Please enter between 1 and 4.\n";
        }
    }

    return 0;
}
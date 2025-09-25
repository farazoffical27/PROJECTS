#include <iostream>
#include <fstream>
#include <string>
#include <functional>
#include <sstream>

using namespace std;

template <typename T>
struct Node {
    T data;
    Node* next;
    Node(T val) : data(val), next(nullptr) {}
};

template <typename T>
class Stack {
private:
    Node<T>* topNode;

public:
    Stack() : topNode(nullptr) {}

    bool empty() const {
        return topNode == nullptr;
    }

    void push(const T& value) {
        Node<T>* newNode = new Node<T>(value);
        newNode->next = topNode;
        topNode = newNode;
    }

    void pop() {
        if (topNode) {
            Node<T>* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
    }

    T& peek() {
        if (topNode) {
            return topNode->data;
        }
        throw runtime_error("stack is empty");
    }

    ~Stack() {
        while (topNode) {
            pop();
        }
    }
};

template <typename T>
class Queue {
private:
    Node<T>* frontNode;
    Node<T>* backNode;

public:
    Queue() : frontNode(nullptr), backNode(nullptr) {}

    bool empty() const {
        return frontNode == nullptr;
    }

    void enqueue(const T& value) {
        Node<T>* newNode = new Node<T>(value);
        if (backNode) {
            backNode->next = newNode;
        }
        else {
            frontNode = newNode;
        }
        backNode = newNode;
    }

    void dequeue() {
        if (frontNode) {
            Node<T>* temp = frontNode;
            frontNode = frontNode->next;
            if (!frontNode) {
                backNode = nullptr;
            }
            delete temp;
        }
    }

    T& front() {
        if (frontNode) {
            return frontNode->data;
        }
        throw runtime_error("queue is empty");
    }

    ~Queue() {
        while (frontNode) {
            dequeue();
        }
    }
};

template <typename K, typename V>
class HashMap {
private:
    static const int tableSize = 10;
    Node<pair<K, V>>* table[tableSize];

    size_t hash(K key) const {
        return std::hash<K>{}(key) % tableSize;
    }

public:
    HashMap() {
        for (int i = 0; i < tableSize; ++i) {
            table[i] = nullptr;
        }
    }

    void insert(K key, V value) {
        size_t index = hash(key);
        Node<pair<K, V>>* newNode = new Node<pair<K, V>>({ key, value });
        newNode->next = table[index];
        table[index] = newNode;
    }

    V& get(K key) {
        size_t index = hash(key);
        Node<pair<K, V>>* temp = table[index];
        while (temp != nullptr) {
            if (temp->data.first == key) {
                return temp->data.second;
            }
            temp = temp->next;
        }
        throw runtime_error("key not found");
    }

    bool contains(K key) {
        size_t index = hash(key);
        Node<pair<K, V>>* temp = table[index];
        while (temp != nullptr) {
            if (temp->data.first == key) {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    Node<pair<K, V>>** getTable() {
        return table;
    }

    ~HashMap() {
        for (int i = 0; i < tableSize; ++i) {
            while (table[i] != nullptr) {
                Node<pair<K, V>>* temp = table[i];
                table[i] = table[i]->next;
                delete temp;
            }
        }
    }
};

class Account {
public:
    int accountNumber;
    float balance;
    string password;
    Queue<string> transactionHistory;

    Account() : accountNumber(0), balance(0.0), password("") {}

    void printTransactionHistory() {
        cout << "\nTRANSACTION HISTORY FOR ACCOUNT " << accountNumber << ":\n";
        if (transactionHistory.empty()) {
            cout << "No transactions available.\n";
        }
        else {
            Queue<string> tempHistory = transactionHistory;
            while (!tempHistory.empty()) {
                cout << tempHistory.front() << endl;
                tempHistory.dequeue();
            }
        }
    }

    void addTransaction(const string& transaction) {
        transactionHistory.enqueue(transaction);
    }

    void displayCurrentBalance() {
        cout << "\nCurrent Balance: " << balance << endl;
    }

    // Save account data to file
    void saveToFile(ofstream& file) {
        file << accountNumber << " " << password << " " << balance << endl;
        Queue<string> tempHistory = transactionHistory;
        while (!tempHistory.empty()) {
            file << tempHistory.front() << endl;
            tempHistory.dequeue();
        }
        file << "---" << endl; // Separator
    }

    // Load account data from file
    void loadFromFile(ifstream& file) {
        file >> accountNumber >> password >> balance;
        string transaction;
        while (getline(file, transaction)) {
            if (transaction == "---") break; // End of this account's transactions
            if (!transaction.empty()) {
                transactionHistory.enqueue(transaction);
            }
        }
    }
};

class BankSystem {
private:
    HashMap<int, Account> accounts;
    Stack<pair<int, float>> undoStack;

public:
    BankSystem() {}

    Account* findAccount(int accNumber) {
        if (accounts.contains(accNumber)) {
            return &accounts.get(accNumber);
        }
        return nullptr;
    }

    void undoLastTransaction() {
        if (undoStack.empty()) {
            cout << "\nNo transactions to undo.\n";
        }
        else {
            auto lastTransaction = undoStack.peek();
            undoStack.pop();
            Account* account = findAccount(lastTransaction.first);
            if (account) {
                account->balance = lastTransaction.second;
                cout << "\nLast transaction undone. New balance: " << account->balance << endl;
            }
        }
    }

    void end() {
        cout << "\n\nThank you for your transaction\n";
    }

    void currentBalance(Account* currentAccount) {
        currentAccount->displayCurrentBalance();
        end();
    }

    void withdrawal(float& bal, Account& acc) {
        float amo;
        cout << "\n\nEnter the amount you want to withdraw: ";
        cin >> amo;
        if (amo < bal) {
            undoStack.push({ acc.accountNumber, bal });
            bal = bal - amo;
            acc.addTransaction("Withdrawal: -" + to_string(amo) + " | Balance: " + to_string(bal));
            cout << "\nWithdrawal successful\n";
        }
        else {
            cout << "\nEntered amount is greater than current balance ";
        }

        cout << "\n\nRemaining balance: " << bal;
        end();
    }

    void deposit(float& bal, Account& acc) {
        float amo;
        cout << "\n\nEnter the amount you want to deposit: ";
        cin >> amo;
        undoStack.push({ acc.accountNumber, bal });
        bal = bal + amo;
        acc.addTransaction("Deposit: +" + to_string(amo) + " | Balance: " + to_string(bal));
        cout << "\nDeposit successful\n";
        cout << "\n\nNew balance: " << bal;
        end();
    }

    void transfer(float& bal, Account& acc) {
        int accNumber;
        float amo;
        cout << "\n\nEnter the 9-digit account number for transfer: ";
        cin >> accNumber;

        if (accounts.contains(accNumber)) {
            Account& receiver = accounts.get(accNumber);
            cout << "\n\nEnter the amount you want to transfer: ";
            cin >> amo;
            if (amo <= bal) {
                bal -= amo;
                receiver.balance += amo;
                acc.addTransaction("Transfer to account " + to_string(accNumber) + ": -" + to_string(amo) + " | Balance: " + to_string(bal));
                receiver.addTransaction("Transfer from account " + to_string(acc.accountNumber) + ": +" + to_string(amo) + " | Balance: " + to_string(receiver.balance));
                cout << "\nTransfer successful\n";
                cout << "\n\nNew balance: " << bal;
            }
            else {
                cout << "\nInsufficient funds for transfer";
            }
        }
        else {
            cout << "\nError: Entered account number is not in our database";
        }
        end();
    }

    void createAccount() {
        Account newAccount;
        string password;
        cout << "\n\nCreate Account\n";
        cout << "Enter new account number (9 digits): ";
        cin >> newAccount.accountNumber;

        if (accounts.contains(newAccount.accountNumber)) {
            cout << "\nError: Account number already exists\n";
            return;
        }

        cout << "Enter initial balance: ";
        cin >> newAccount.balance;

        cout << "Enter password: ";
        cin >> password;
        newAccount.password = password;

        accounts.insert(newAccount.accountNumber, newAccount);
        cout << "\nAccount created successfully\n";
        end();
    }

    bool validatePassword(Account* currentAccount) {
        string enteredPassword;
        cout << "\nEnter password: ";
        cin >> enteredPassword;
        if (currentAccount->password == enteredPassword) {
            return true;
        }
        else {
            cout << "\nPassword did not match. Exiting...\n";
            return false;
        }
    }

    void saveAccountsToFile(const string& filename) {
        ofstream file(filename);
        if (file.is_open()) {
            Node<pair<int, Account>>** table = accounts.getTable();
            for (int i = 0; i < 10; ++i) {
                Node<pair<int, Account>>* current = table[i];
                while (current) {
                    current->data.second.saveToFile(file);
                    cout << "Saved account: " << current->data.first << endl;
                    current = current->next;
                }
            }
            file.close();
            cout << "Accounts saved successfully to " << filename << endl;
        }
        else {
            cout << "Error: Unable to open file for saving." << endl;
        }
    }

    void loadAccountsFromFile(const string& filename) {
        ifstream file(filename);
        if (file.is_open()) {
            while (!file.eof()) {
                Account account;
                account.loadFromFile(file);
                if (file.eof()) break;
                accounts.insert(account.accountNumber, account);
                cout << "Loaded account: " << account.accountNumber << endl;
            }
            file.close();
            cout << "Accounts loaded successfully from " << filename << endl;
        }
        else {
            cout << "Error: Unable to open file for loading." << endl;
        }
    }
};

int main() {
    BankSystem bank;
    bank.loadAccountsFromFile("accounts.txt");

    int choice;
    do {
        cout << "\n--- Banking System Menu ---\n";
        cout << "1. Create Account\n";
        cout << "2. Access Account\n";
        cout << "3. Save and Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            bank.createAccount();
            break;

        case 2: {
            int accNumber;
            cout << "Enter account number: ";
            cin >> accNumber;

            Account* acc = bank.findAccount(accNumber);
            if (acc && bank.validatePassword(acc)) {
                int subChoice;
                do {
                    cout << "\n--- Account Menu ---\n";
                    cout << "1. Deposit\n";
                    cout << "2. Withdraw\n";
                    cout << "3. Transfer\n";
                    cout << "4. View Balance\n";
                    cout << "5. View Transactions\n";
                    cout << "6. Undo Last Transaction\n";
                    cout << "7. Exit to Main Menu\n";
                    cout << "Enter your choice: ";
                    cin >> subChoice;

                    switch (subChoice) {
                    case 1:
                        bank.deposit(acc->balance, *acc);
                        break;

                    case 2:
                        bank.withdrawal(acc->balance, *acc);
                        break;

                    case 3:
                        bank.transfer(acc->balance, *acc);
                        break;

                    case 4:
                        bank.currentBalance(acc);
                        break;

                    case 5:
                        acc->printTransactionHistory();
                        break;

                    case 6:
                        bank.undoLastTransaction();
                        break;

                    case 7:
                        cout << "Returning to Main Menu.\n";
                        break;

                    default:
                        cout << "Invalid choice, please try again.\n";
                    }
                } while (subChoice != 7);
            }
            else {
                cout << "Account not found or password invalid.\n";
            }
            break;
        }

        case 3:
            bank.saveAccountsToFile("accounts.txt");
            cout << "Exiting system. Goodbye!\n";
            break;

        default:
            cout << "Invalid choice, please try again.\n";
        }
    } while (choice != 3);

    return 0;
}

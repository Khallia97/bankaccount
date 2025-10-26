#include <iostream>
#include <iomanip>
using namespace std;

class Account {
private:
    int accNbr;
    double balance;

public:
    Account(int number, double bal) {
        accNbr = number;
        balance = bal;
    }

    int getAccNbr() const {
        return accNbr;
    }

    double getBalance() const {
        return balance;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;     //adds to balance
            cout << "Deposited $" << fixed << setprecision(2) << amount << endl;   //control decimal places and notation
        } else {
            cout << "Invalid deposit amount.\n";
        }
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "Invalid withdrawal amount.\n";
        } else if (balance - amount < 1.0) {
            cout << "Cannot withdraw. $1 must remain in account.\n";
        } else {
            balance -= amount;    // subtracts from balance
            cout << "Withdraw $" << fixed << setprecision(2) << amount << endl;  
        }
    }

    void display() const {
        cout << "Account #" << accNbr << " Balance: $" 
             << fixed << setprecision(2) << balance << endl;
    }
};

class Bank {
private:
    Account** accounts;     // dynamic array of pointers of type Account
    int numAccounts;        // number of active accounts
    int capacity;           // current array capacity
    Account* currentAccount;

public:
    Bank() {
        capacity = 2;
        numAccounts = 0;
        accounts = new Account*[capacity];
        currentAccount = nullptr;
    }

    ~Bank() {
        deleteObjects();
        delete[] accounts;
    }

    void bankMenu() {
        char choice;
        do {
            printMenu();
            cout << "Select choice: ";
            cin >> choice;
            choice = toupper(choice);    //to recognize upper and lowercase selections

            switch (choice) {
                case 'O': openAcc(); break;
                case 'S': selectAcc(); break;
                case 'D': deposit(); break;
                case 'W': withdraw(); break;
                case 'C': closeAcc(); break;
                case 'L': listAccounts(); break;
                case 'Q': cout << "Exiting program...\n"; break;
                default: cout << "Invalid selection.\n";
            }

        } while (choice != 'Q');
        deleteObjects();
    }

    void printMenu() {
        cout << "\n *-* BANK MENU *-*\n";
        cout << "[O] Open Account\n";
        cout << "[S] Select Account\n";
        cout << "[D] Deposit\n";
        cout << "[W] Withdraw\n";
        cout << "[C] Close Account\n";
        cout << "[L] List Accounts\n";
        cout << "[Q] Quit\n";
        if (currentAccount != nullptr) {
            cout << "\nCurrent Account: #" << currentAccount->getAccNbr()
                 << " | Balance: $" << fixed << setprecision(2)
                 << currentAccount->getBalance() << "\n";
        } else {
            cout << "\nNo account selected.\n";
    }

    void openAcc() {
        int number;
        double balance;
        cout << "Enter a new account number: ";
        cin >> number;

        if (findAccount(number) != -1) {     //-1 flags account number as used or unused
            cout << "Account already exists!\n";
            return;
        }

        cout << "Enter starting balance: ";
        cin >> balance;
        if (balance < 1) {
            cout << "Minimum of $1 is required to open a new account.\n";
            return;
        }

        if (numAccounts == capacity) {
            resizeArray();
        }

        accounts[numAccounts++] = new Account(number, balance);
        currentAccount = accounts[numAccounts - 1];
        cout << "Account #" << number << " opened successfully.\n";
    }

    void selectAcc() {
        int number;
        cout << "Enter account number to select: ";
        cin >> number;

        int index = findAccount(number);
        if (index == -1) {
            cout << "Account not found.\n";
            return;
        }
        currentAccount = accounts[index];
        cout << "Account #" << number << " selected.\n";
    }

    void deposit() {
        if (!isAccountSelected()) return;
        double amount;
        cout << "Enter deposit amount: ";
        cin >> amount;
        currentAccount->deposit(amount);
    }

    void withdraw() {
        if (!isAccountSelected()) return;
        double amount;
        cout << "Enter withdrawal amount: ";
        cin >> amount;
        currentAccount->withdraw(amount);
    }

    void closeAcc() {
        if (!isAccountSelected()) return;
        int accNum = currentAccount->getAccNbr();

        for (int i = 0; i < numAccounts; i++) {
            if (accounts[i]->getAccNbr() == accNum) {
                delete accounts[i];
                accounts[i] = accounts[numAccounts - 1];
                numAccounts--;
                cout << "Account #" << accNum << " closed.\n";
                currentAccount = nullptr;
                return;
            }
        }
        cout << "Account not found.\n";
    }

    void listAccounts() {
        if (numAccounts == 0) {
            cout << "No accounts to list.\n";
            return;
        }

        double total = 0;
        cout << "\n*-* List of Accounts *-*\n";
        for (int i = 0; i < numAccounts; i++) {
            accounts[i]->display();
            total += accounts[i]->getBalance();
        }
        cout << "\n";
        cout << "Total Assets: $" << fixed << setprecision(2) << total << endl;
    }

    void deleteObjects() {
        for (int i = 0; i < numAccounts; i++) {
            delete accounts[i];
        }
        numAccounts = 0;
        currentAccount = nullptr;
    }

private:
    int findAccount(int number) {
        for (int i = 0; i < numAccounts; i++) {
            if (accounts[i]->getAccNbr() == number)
                return i;
        }
        return -1;
    }

    void resizeArray() {
        int newCapacity = capacity * 2;
        Account** newArray = new Account*[newCapacity];  //using new keyword to allocate separate space for 'alias' that is now twice as big
        for (int i = 0; i < numAccounts; i++) {
            newArray[i] = accounts[i];
        }
        delete[] accounts;
        accounts = newArray;
        capacity = newCapacity;  
        cout << "Array size doubled to " << capacity << " accounts.\n";
    }

    bool isAccountSelected() {
        if (currentAccount == nullptr) {
            cout << "No account selected.\n";
            return false;
        }
        return true;
    }
};

int main() {
    Bank b;
    b.bankMenu();
    return 0;
}

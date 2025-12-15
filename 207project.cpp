#include <iostream>
#include <stack>
#include <queue>
using namespace std;

class Account {
public:
    int accNo;
    double balance;
    Account *left, *right;

    Account(int a) {
        accNo = a;
        balance = 0;
        left = right = NULL;
    }
};


class Bank {
    Account* root;
    stack<int> accStack;
    stack<double> amtStack;
    stack<int> typeStack;
    queue<int> fraudAcc;
    queue<double> fraudAmt;

public:
    Bank() {
        root = NULL;
    }


    Account* insert(Account* node, int accNo) {
        if (node == NULL) return new Account(accNo);
        if (accNo < node->accNo)
            node->left = insert(node->left, accNo);
        else
            node->right = insert(node->right, accNo);
        return node;
    }

    void addAccount() {
        int acc;
        cout << "Enter Account Number: ";
        cin >> acc;
        root = insert(root, acc);
        cout << "Account Added\n";
    }


    Account* search(Account* node, int accNo) {
        if (node == NULL || node->accNo == accNo)
            return node;
        if (accNo < node->accNo)
            return search(node->left, accNo);
        return search(node->right, accNo);
    }


    void deposit() {
        int acc; double amt;
        cout << "Account No: ";
        cin >> acc;
        cout << "Amount: ";
        cin >> amt;

        Account* a = search(root, acc);
        if (a == NULL) {
            cout << "Account Not Found\n";
            return;
        }

        a->balance += amt;

        accStack.push(acc);
        amtStack.push(amt);
        typeStack.push(1);

        if (amt > 10000) {
            fraudAcc.push(acc);
            fraudAmt.push(amt);
        }

        cout << "Deposit Done\n";
    }

    /* Withdraw */
    void withdraw() {
        int acc; double amt;
        cout << "Account No: ";
        cin >> acc;
        cout << "Amount: ";
        cin >> amt;

        Account* a = search(root, acc);
        if (a == NULL || a->balance < amt) {
            cout << "Invalid Withdrawal\n";
            return;
        }

        a->balance -= amt;

        accStack.push(acc);
        amtStack.push(amt);
        typeStack.push(2);

        if (amt > 10000) {
            fraudAcc.push(acc);
            fraudAmt.push(amt);
        }

        cout << "Withdraw Done\n";
    }


    void undo() {
        if (accStack.empty()) {
            cout << "Nothing to Undo\n";
            return;
        }

        int acc = accStack.top(); accStack.pop();
        double amt = amtStack.top(); amtStack.pop();
        int type = typeStack.top(); typeStack.pop();

        Account* a = search(root, acc);
        if (type == 1)
            a->balance -= amt;
        else
            a->balance += amt;

        cout << "Last Transaction Undone\n";
    }


    void show(Account* node) {
        if (node == NULL) return;
        show(node->left);
        cout << "Account: " << node->accNo
             << " Balance: " << node->balance << endl;
        show(node->right);
    }

    void showAccounts() {
        show(root);
    }

    /* Show Fraud */
    void showFraud() {
        if (fraudAcc.empty()) {
            cout << "No Fraud Transactions\n";
            return;
        }

        cout << "Fraud Transactions:\n";
        while (!fraudAcc.empty()) {
            cout << "Account: " << fraudAcc.front()
                 << " Amount: " << fraudAmt.front() << endl;
            fraudAcc.pop();
            fraudAmt.pop();
        }
    }
};


int main() {
    Bank bank;
    int choice;

    do{
        cout << "\n1. Add Account";
        cout << "\n2. Deposit";
        cout << "\n3. Withdraw";
        cout << "\n4. Undo Last Transaction";
        cout << "\n5. Show All Accounts";
        cout << "\n6. Show Fraud Transactions";
        cout << "\n0. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice) {
        case 1: bank.addAccount(); break;
        case 2: bank.deposit(); break;
        case 3: bank.withdraw(); break;
        case 4: bank.undo(); break;
        case 5: bank.showAccounts(); break;
        case 6: bank.showFraud(); break;
        case 0: cout << "Program Ended\n"; break;
        default: cout << "Invalid Choice\n";
        }
    } while (choice != 0);

    return 0;
}




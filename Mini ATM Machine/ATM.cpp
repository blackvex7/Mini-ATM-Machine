#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

// simple atm system
// features: create account, deposit, withdraw, balance check, mini statement

struct account {
    int accno;
    string name;
    string pin;
    double balance;
};

// helper to check if account exists and return its index
int findacc(account accs[], int n, int accno) {
    for (int i = 0; i < n; i++) {
        if (accs[i].accno == accno) return i;
    }
    return -1;
}

// load all accounts from file into array
int loadaccs(account accs[], int max) {
    ifstream fin("accounts.txt");
    int n = 0;
    if (!fin) return 0;

    while (fin >> accs[n].accno >> accs[n].name >> accs[n].pin >> accs[n].balance) {
        n++;
        if (n >= max) break;
    }
    fin.close();
    return n;
}

// save all accounts back to file
void saveaccs(account accs[], int n) {
    ofstream fout("accounts.txt");
    for (int i = 0; i < n; i++) {
        fout << accs[i].accno << " " << accs[i].name << " "
            << accs[i].pin << " " << accs[i].balance << "\n";
    }
    fout.close();
}

// append one line to transaction log
void logtxn(int accno, string type, double amt, double bal) {
    ofstream fout("transactions.txt", ios::app);
    fout << accno << " " << type << " " << amt << " " << bal << "\n";
    fout.close();
}

// show all transactions for one account
void ministatement(int accno) {
    ifstream fin("transactions.txt");
    string type;
    double amt, bal;
    int id;
    bool found = false;

    cout << "\n--- mini statement ---\n";
    while (fin >> id >> type >> amt >> bal) {
        if (id == accno) {
            cout << type << " | amt: " << amt << " | bal: " << bal << "\n";
            found = true;
        }
    }
    if (!found) cout << "no transactions yet\n";
    fin.close();
}

// create a new account
void createacc(account accs[], int& n) {
    cout << "\nenter account number: ";
    cin >> accs[n].accno;

    // check duplicate account number
    if (findacc(accs, n, accs[n].accno) != -1) {
        cout << "account number already exists\n";
        return;
    }

    cout << "enter name (no spaces): ";
    cin >> accs[n].name;
    cout << "set 4 digit pin: ";
    cin >> accs[n].pin;
    cout << "enter initial deposit: ";
    cin >> accs[n].balance;

    if (accs[n].balance < 0) {
        cout << "invalid amount\n";
        return;
    }

    logtxn(accs[n].accno, "open", accs[n].balance, accs[n].balance);
    n++;
    saveaccs(accs, n);
    cout << "account created successfully\n";
}

// login and return index, or -1 on fail
int login(account accs[], int n) {
    int accno;
    string pin;
    cout << "\nenter account number: ";
    cin >> accno;
    cout << "enter pin: ";
    cin >> pin;

    int i = findacc(accs, n, accno);
    if (i == -1 || accs[i].pin != pin) {
        cout << "invalid account or pin\n";
        return -1;
    }
    return i;
}

// deposit money
void deposit(account accs[], int i) {
    double amt;
    cout << "enter amount to deposit: ";
    cin >> amt;
    if (amt <= 0) {
        cout << "invalid amount\n";
        return;
    }
    accs[i].balance += amt;
    logtxn(accs[i].accno, "deposit", amt, accs[i].balance);
    cout << "deposited. new balance: " << accs[i].balance << "\n";
}

// withdraw money with balance check
void withdraw(account accs[], int i) {
    double amt;
    cout << "enter amount to withdraw: ";
    cin >> amt;
    if (amt <= 0) {
        cout << "invalid amount\n";
        return;
    }
    if (amt > accs[i].balance) {
        cout << "insufficient balance\n";
        return;
    }
    accs[i].balance -= amt;
    logtxn(accs[i].accno, "withdraw", amt, accs[i].balance);
    cout << "withdrawn. new balance: " << accs[i].balance << "\n";
}

// show current balance
void showbalance(account accs[], int i) {
    cout << "current balance: " << accs[i].balance << "\n";
}

// menu shown after login
void usermenu(account accs[], int& n, int i) {
    int ch;
    do {
        cout << "\n1 deposit\n2 withdraw\n3 balance\n4 mini statement\n5 logout\n";
        cout << "choice: ";
        cin >> ch;

        if (ch == 1) deposit(accs, i);
        else if (ch == 2) withdraw(accs, i);
        else if (ch == 3) showbalance(accs, i);
        else if (ch == 4) ministatement(accs[i].accno);
        else if (ch == 5) cout << "logged out\n";
        else cout << "invalid choice\n";

    } while (ch != 5);

    saveaccs(accs, n);
}

int main() {
    account accs[100];
    int n = loadaccs(accs, 100);
    int ch;

    do {
        cout << "\n===== mini atm =====\n";
        cout << "1 create account\n2 login\n3 exit\n";
        cout << "choice: ";
        cin >> ch;

        if (ch == 1) {
            createacc(accs, n);
        }
        else if (ch == 2) {
            int i = login(accs, n);
            if (i != -1) {
                cout << "welcome " << accs[i].name << "\n";
                usermenu(accs, n, i);
            }
        }
        else if (ch == 3) {
            cout << "bye\n";
        }
        else {
            cout << "invalid choice\n";
        }
    } while (ch != 3);

    return 0;
}
#include <bits/stdc++.h>
using namespace std;
class User;
class Account;
class Loan;

class Account{
protected:
    string password;
    void change_pass(string new_pass){
        this->password=new_pass;
    }
public:
    int account_num;
    string account_type;
    int min_balance;
    long bank_balance=0;
    User* user;
    vector<string>history;
    Account(int acc_num,string acc_ty,int min_bl,string pass,User* usr){
        this->account_num=acc_num;
        this->account_type=acc_ty;
        this->min_balance=min_bl;
        this->password=pass;
        this->user=usr;
    }
    virtual ~Account() {}  // Virtual destructor for proper cleanup
    void deposit(long ammount);
    void withdraw(long ammount);
    void t_hist(){
        for(auto i : this->history){
            cout<<i<<endl;
        }
    }
    bool verify_password(const string& pass) {
        return this->password == pass;
    }
    void check_balance(){
        cout<<"Current Balance: "<<this->bank_balance<<endl;
    }
};

class User{
public:
    string name;
    long phone_number;
    int age;
    long aadhar_num;
    vector<Account*>accounts;
    int cibil_score=100;
    User(string name,int age,long phone_number,long aadhar_num){
        this->name=name;
        this->age=age;
        this->phone_number=phone_number;
        this->aadhar_num=aadhar_num;
    }
    void inc_score(){
        this->cibil_score++;
    }
    void dec_score(){
        this->cibil_score-=5;
    }
    void check_score(){
        cout<<"Your CIBIL Score: "<<this->cibil_score<<endl;
        cout<<"\n";
    }
    void add_account(Account * acc){
        accounts.push_back(acc);
    }
    void display_account(){
        for(auto i : accounts){
            cout<<"Account Number: "<<i->account_num<<endl;
            cout<<"Account Type: "<<i->account_type<<endl;
            cout<<"Minimum Balance: "<<i->min_balance<<endl;
            cout<<"\n";
        }
    }
    void user_info(){
        cout<<"Name: "<<name<<endl;
        cout<<"Age: "<<age<<endl;
        cout<<"Phone Number: "<<phone_number<<endl;
        cout<<"Aadhar Number: "<<aadhar_num<<endl;
    }
};

class Bank{
public:
    vector<User*>users;
    User* create_user(string name,int age,long p,long a){
        User* u= new User(name,age,p,a);
        users.push_back(u);
        return u;
    }
    User* login(long phone){
        for(auto i : users){
            if(i->phone_number==phone)
                return i;
        }
        return nullptr;
    }
};

void Account::deposit(long ammount){
    this->bank_balance+=ammount;
    this->user->inc_score();
    this->history.push_back("+"+to_string(ammount));
}

void Account::withdraw(long ammount){
    if(this->bank_balance>=ammount){
        this->bank_balance-=ammount;
        this->user->inc_score();
        this->history.push_back("-"+to_string(ammount));
    }
    else {
        cout<<"Not enough money to withdraw\n";
        return;  // Exit early if insufficient balance
    }
    if(this->bank_balance<this->min_balance){
        this->user->dec_score();
    }
}

class Loan: public Account{
public:
    Loan(int acc_num, string acc_ty, int min_bl, string pass, User* usr)
        : Account(acc_num, acc_ty, min_bl, pass, usr) {}
    bool status=false;
    void take_loan(long loan_ammount){
        if(this->user->cibil_score>=500){
            this->status=true;
            this->deposit(loan_ammount);
            this->user->cibil_score-=100;
        }
        else{
            cout<<"You didn't reach minimum CIBIL Score to take loan"<<endl;
            cout<<"You still need "<<500-this->user->cibil_score<<" points"<<endl;
        }
    }
    void repay_loan(long loan_ammount){
        this->withdraw(loan_ammount);
        this->status=false;
        this->user->cibil_score+=100;
    }
};

int main(){
    Bank bank;
    cout<<"Welcome to Terminal Bank!\n"<<"Select an option to continue\n";

    while(true){
        cout<<"\n==== MAIN MENU ====\n";
        cout<<"1. Create a User\n2. Login\n3. Exit\n";
        cout<<"Enter choice: ";
        int option;
        cin>>option;

        if(option == 1){
            string name;
            int age;
            long p_num, a_num;
            cout<<"\n--- User Registration ---\n";
            cout<<"Enter Your Name: ";
            cin.ignore();  // Clear the newline from previous input
            getline(cin, name);  // Read full name with spaces
            cout<<"Enter your Age: ";
            cin>>age;
            cout<<"Enter your Phone Number: ";
            cin>>p_num;
            cout<<"Enter your Aadhar Number: ";
            cin>>a_num;
            User* u = bank.create_user(name, age, p_num, a_num);
            cout<<"User created successfully! Welcome "<<u->name<<"!\n";
        }

        else if(option == 2){
            cout<<"\n--- User Login ---\n";
            cout<<"Enter Your mobile number to login: ";
            long t_p;
            cin>>t_p;
            User* loggedin = bank.login(t_p);

            if(!loggedin){
                cout<<"User not found! Please create an account first.\n";
                continue;
            }
            cout<<"Welcome "<<loggedin->name<<"!\n";
            // Inner loop for logged-in user operations
            while(true){
                cout<<"\n==== USER MENU ====\n";
                cout<<"1. Create a Bank Account\n2. Access Existing Account\n3. View All Accounts\n4. Check CIBIL Score\n5. Logout\n";
                cout<<"Enter choice: ";
                int inner;
                cin>>inner;
                if(inner == 1){
                    // Create new account
                    int acc_num, min_bal = 0;
                    string a_t, pass;
                    cout<<"\n--- Create Bank Account ---\n";
                    cout<<"Enter your Account Number: ";
                    cin>>acc_num;
                    cout<<"Enter Type of account (current/savings/loan): ";
                    cin>>a_t;
                    if(a_t == "current")
                        min_bal = 1000;
                    cout<<"Set password for your account: ";
                    cin>>pass;
                    Account* acc;
                    if(a_t == "loan")
                        acc = new Loan(acc_num, a_t, min_bal, pass, loggedin);
                    else
                        acc = new Account(acc_num, a_t, min_bal, pass, loggedin);
                    loggedin->add_account(acc);
                    cout<<"Account created successfully!\n";
                }
                
                else if(inner == 2){
                    // Access existing account
                    if(loggedin->accounts.empty()){
                        cout<<"No accounts found! Please create an account first.\n";
                        continue;
                    }
                    
                    cout<<"\n--- Account Login ---\n";
                    cout<<"Enter Your account number: ";
                    Account* active = nullptr;
                    long a_cc;
                    cin>>a_cc;
                    
                    for(auto i : loggedin->accounts){
                        if(i->account_num == a_cc){
                            active = i;
                            break;
                        }
                    }
                    
                    if(!active){
                        cout<<"Account not found!\n";
                        continue;
                    }
                    
                    string enter_pass;
                    cout<<"Enter password: ";
                    cin>>enter_pass;
                    
                    if(!active->verify_password(enter_pass)){
                        cout<<"Incorrect password!\n";
                        continue;
                    }
                    
                    cout<<"Login successful!\n";
                    
                    // Account operations loop
                    while(true){
                        cout<<"\n==== ACCOUNT MENU ====\n";
                        cout<<"1. Deposit\n2. Withdraw\n3. Check Balance\n4. Transaction History\n5. Back to User Menu\n";
                        cout<<"Enter choice: ";
                        int ch;
                        cin>>ch;
                        
                        if(ch == 1){
                            cout<<"Enter Amount to deposit: ";
                            long ammount;
                            cin>>ammount;
                            active->deposit(ammount);
                            cout<<"Successfully deposited "<<ammount<<" Rs\n";
                        }
                        else if(ch == 2){
                            cout<<"Enter Amount to withdraw: ";
                            long ammount;
                            cin>>ammount;
                            active->withdraw(ammount);
                        }
                        else if(ch == 3){
                            active->check_balance();
                        }
                        else if(ch == 4){
                            cout<<"Your transaction history:\n";
                            if(active->history.empty()){
                                cout<<"No transactions yet.\n";
                            }
                            else{
                                for(auto i : active->history){
                                    cout<<i<<endl;
                                }
                            }
                        }
                        else if(ch == 5){
                            break;  // Go back to user menu
                        }
                        else{
                            cout<<"Invalid option!\n";
                        }
                    }
                }
                
                else if(inner == 3){
                    // View all accounts
                    cout<<"\n--- Your Accounts ---\n";
                    if(loggedin->accounts.empty()){
                        cout<<"No accounts found!\n";
                    }
                    else{
                        loggedin->display_account();
                    }
                }
                
                else if(inner == 4){
                    // Check CIBIL score
                    loggedin->check_score();
                }
                
                else if(inner == 5){
                    // Logout
                    cout<<"Logging out...\n";
                    break;
                }
                
                else{
                    cout<<"Invalid option!\n";
                }
            }
        }
        
        else if(option == 3){
            cout<<"Thank you for using Terminal Bank!\n";
            break;
        }
        
        else{
            cout<<"Please select a correct option!\n";
        }
    }
    
    return 0;
}

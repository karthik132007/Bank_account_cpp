
# Terminal Bank System

A command-line banking application built in C++ that simulates a complete banking system with user management, multiple account types, transactions, and a CIBIL score system. This project demonstrates core object-oriented programming principles through a real-world banking scenario.

## What Does This Code Do?

This program creates a fully functional terminal-based banking system where users can:

- Register as new customers with personal details
- Login using their phone number
- Create multiple bank accounts (Savings, Current, or Loan accounts)
- Perform banking operations (deposit, withdraw, check balance)
- Track transaction history for each account
- Manage CIBIL scores that change based on banking behaviour
- Take loans if eligible based on credit score
- Secure accounts with password protection

The entire system runs in a loop with nested menus, allowing users to navigate through different banking operations until they choose to exit.

## Object-Oriented Architecture

### Class Relationships

```
┌─────────────────────────────────────────────────────┐
│                      Bank                            │
│  - Manages all users                                │
│  - Handles user creation and login                  │
└──────────────────┬──────────────────────────────────┘
                   │
                   │ HAS-MANY (Composition)
                   ↓
┌─────────────────────────────────────────────────────┐
│                      User                            │
│  - Stores personal information                      │
│  - Manages CIBIL score                              │
│  - Owns multiple accounts                           │
└──────────────────┬──────────────────────────────────┘
                   │
                   │ HAS-MANY (Composition)
                   ↓
┌─────────────────────────────────────────────────────┐
│                   Account (Base)                     │
│  - Handles deposits and withdrawals                 │
│  - Maintains balance and transaction history        │
│  - Password protected                               │
└──────────────────┬──────────────────────────────────┘
                   │
                   │ IS-A (Inheritance)
                   ↓
┌─────────────────────────────────────────────────────┐
│                      Loan                            │
│  - Specialized account for loans                    │
│  - CIBIL score requirements                         │
│  - Loan disbursement and repayment                  │
└─────────────────────────────────────────────────────┘
```

### Detailed Class Diagram

```
╔═══════════════════════════════════════════════════════════╗
║                         Bank                              ║
╠═══════════════════════════════════════════════════════════╣
║ Attributes:                                               ║
║  + vector<User*> users                                    ║
╠═══════════════════════════════════════════════════════════╣
║ Methods:                                                  ║
║  + create_user(name, age, phone, aadhar) : User*          ║
║  + login(phone) : User*                                   ║
╚═══════════════════════════════════════════════════════════╝
                           │
                           │ manages
                           ↓
╔═══════════════════════════════════════════════════════════╗
║                         User                              ║
╠═══════════════════════════════════════════════════════════╣
║ Attributes:                                               ║
║  + string name                                            ║
║  + long phone_number                                      ║
║  + int age                                                ║
║  + long aadhar_num                                        ║
║  + int cibil_score                                        ║
║  + vector<Account*> accounts                              ║
╠═══════════════════════════════════════════════════════════╣
║ Methods:                                                  ║
║  + inc_score()                                            ║
║  + dec_score()                                            ║
║  + check_score()                                          ║
║  + add_account(Account*)                                  ║
║  + display_account()                                      ║
║  + user_info()                                            ║
╚═══════════════════════════════════════════════════════════╝
                           │
                           │ owns
                           ↓
╔═══════════════════════════════════════════════════════════╗
║                      Account                              ║
╠═══════════════════════════════════════════════════════════╣
║ Attributes:                                               ║
║  # string password         (protected)                    ║
║  + int account_num                                        ║
║  + string account_type                                    ║
║  + int min_balance                                        ║
║  + long bank_balance                                      ║
║  + User* user              (back-reference)               ║
║  + vector<string> history                                 ║
╠═══════════════════════════════════════════════════════════╣
║ Methods:                                                  ║
║  # change_pass(new_pass)   (protected)                    ║
║  + deposit(amount)                                        ║
║  + withdraw(amount)                                       ║
║  + t_hist()                                               ║
║  + verify_password(pass) : bool                           ║
║  + check_balance()                                        ║
║  + virtual ~Account()      (virtual destructor)           ║
╚═══════════════════════════════════════════════════════════╝
                           △
                           │
                           │ inherits
                           │
╔═══════════════════════════════════════════════════════════╗
║                        Loan                               ║
╠═══════════════════════════════════════════════════════════╣
║ Attributes:                                               ║
║  + bool status                                            ║
╠═══════════════════════════════════════════════════════════╣
║ Methods:                                                  ║
║  + take_loan(loan_amount)                                 ║
║  + repay_loan(loan_amount)                                ║
╚═══════════════════════════════════════════════════════════╝
```

## OOP Principles Demonstrated

### 1. Encapsulation

**Password Protection:**
```cpp
class Account {
protected:
    string password;  // Hidden from direct access
public:
    bool verify_password(const string& pass) {
        return this->password == pass;  // Controlled access
    }
};
```

The password is protected and can only be verified through the `verify_password()` method, not directly accessed or modified from outside.

### 2. Inheritance

**Loan extends Account:**
```cpp
class Loan : public Account {
public:
    Loan(int acc_num, string acc_ty, int min_bl, string pass, User* usr)
        : Account(acc_num, acc_ty, min_bl, pass, usr) {}
    
    // Inherits: deposit(), withdraw(), check_balance()
    // Adds: take_loan(), repay_loan()
};
```

Loan inherits all functionality from Account (deposit, withdraw, balance checking) and adds loan-specific features.

### 3. Polymorphism

**Virtual Destructor:**
```cpp
class Account {
    virtual ~Account() {}  // Enables proper cleanup in derived classes
};
```

This allows proper cleanup when deleting Account pointers that might actually point to Loan objects.


## Data Flow Example

**Deposit Operation:**
```
User → Account.deposit(1000)
  ↓
Account.bank_balance += 1000
  ↓
Account.history.push_back("+1000")
  ↓
Account.user→inc_score()  [Uses back-reference]
  ↓
User.cibil_score++
```

**Withdraw Operation:**
```
User → Account.withdraw(500)
  ↓
Check: bank_balance >= 500?
  ↓
Account.bank_balance -= 500
  ↓
Account.history.push_back("-500")
  ↓
Account.user→inc_score()
  ↓
Check: bank_balance < min_balance?
  ↓
If yes: Account.user→dec_score()  [CIBIL penalty]
```

## Relationship Types

### 1. **Bank → User** (One-to-Many Composition)
- Bank creates and owns users
- Bank manages user lifecycle
- When bank is destroyed, users should be destroyed

### 2. **User → Account** (One-to-Many Composition)
- User creates and owns accounts
- One user can have multiple accounts
- When user is destroyed, accounts should be destroyed

### 3. **Account → User** (Association/Back-reference)
- Account knows its owner
- Used to update CIBIL score
- Account doesn't own the user

### 4. **Account → Loan** (Inheritance/IS-A)
- Loan IS-A special type of Account
- Inherits all Account behaviors
- Adds loan-specific functionality





```

---

**Key Takeaway**: This project demonstrates how OOP principles (encapsulation, inheritance, polymorphism, composition) work together to create a maintainable and extensible banking system.

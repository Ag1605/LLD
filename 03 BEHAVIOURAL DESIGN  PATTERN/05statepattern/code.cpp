
#include <iostream>
using namespace std;

// Forward declaration
class ATM;

// Forward declarations of concrete states
class NoCardState;
class CardInsertedState;
class PinVerifiedState;

// ==========================================
// 1. STATE INTERFACE
// ==========================================

class ATMState {
public:
    // Every state must implement these operations.
    virtual void insertCard(ATM& atm) = 0;
    virtual void enterPin(ATM& atm) = 0;
    virtual void withdraw(ATM& atm, double amount) = 0;
    virtual void ejectCard(ATM& atm) = 0;

    // Virtual destructor for proper polymorphic cleanup.
    virtual ~ATMState() {}
};

// ==========================================
// 2. CONTEXT
// ==========================================

class ATM {
private:
    // Pointer to the current state.
    ATMState* currentState;

    // ATM account balance.
    double balance;

public:
    // Initialize ATM with a state and balance.
    ATM(ATMState* initialState, double initialBalance) {
        currentState = initialState;
        balance = initialBalance;
    }

    // Change the current state.
    void setState(ATMState* newState) {
        currentState = newState;
    }

    // Delegate operations to the current state.
    void insertCard() {
        currentState->insertCard(*this);
    }

    void enterPin() {
        currentState->enterPin(*this);
    }

    void withdraw(double amount) {
        currentState->withdraw(*this, amount);
    }

    void ejectCard() {
        currentState->ejectCard(*this);
    }

    // Actual cash withdrawal logic.
    void dispenseCash(double amount) {
        if (amount <= 0) {
            cout << "Invalid withdrawal amount" << endl;
            return;
        }

        if (amount > balance) {
            cout << "Insufficient balance" << endl;
            return;
        }

        balance -= amount;

        cout << "Please collect your cash: Rs. "
             << amount << endl;

        cout << "Remaining balance: Rs. "
             << balance << endl;
    }
};

// ==========================================
// 3. CONCRETE STATE: NO CARD
// ==========================================

class NoCardState : public ATMState {
public:
    void insertCard(ATM& atm) override;
    void enterPin(ATM& atm) override;
    void withdraw(ATM& atm, double amount) override;
    void ejectCard(ATM& atm) override;
};

// ==========================================
// 4. CONCRETE STATE: CARD INSERTED
// ==========================================

class CardInsertedState : public ATMState {
public:
    void insertCard(ATM& atm) override;
    void enterPin(ATM& atm) override;
    void withdraw(ATM& atm, double amount) override;
    void ejectCard(ATM& atm) override;
};

// ==========================================
// 5. CONCRETE STATE: PIN VERIFIED
// ==========================================

class PinVerifiedState : public ATMState {
public:
    void insertCard(ATM& atm) override;
    void enterPin(ATM& atm) override;
    void withdraw(ATM& atm, double amount) override;
    void ejectCard(ATM& atm) override;
};

// ==========================================
// 6. NO CARD STATE IMPLEMENTATION
// ==========================================

void NoCardState::insertCard(ATM& atm) {
    cout << "Card inserted successfully" << endl;

    // Move to CardInsertedState.
    atm.setState(new CardInsertedState());
}

void NoCardState::enterPin(ATM& atm) {
    cout << "Please insert your card first" << endl;
}

void NoCardState::withdraw(ATM& atm, double amount) {
    cout << "Please insert your card first" << endl;
}

void NoCardState::ejectCard(ATM& atm) {
    cout << "No card is inserted" << endl;
}

// ==========================================
// 7. CARD INSERTED STATE IMPLEMENTATION
// ==========================================

void CardInsertedState::insertCard(ATM& atm) {
    cout << "Card is already inserted" << endl;
}

void CardInsertedState::enterPin(ATM& atm) {
    cout << "PIN verified successfully" << endl;

    // Move to PinVerifiedState.
    atm.setState(new PinVerifiedState());
}

void CardInsertedState::withdraw(ATM& atm, double amount) {
    cout << "Please verify your PIN first" << endl;
}

void CardInsertedState::ejectCard(ATM& atm) {
    cout << "Card ejected successfully" << endl;

    // Return to NoCardState.
    atm.setState(new NoCardState());
}

// ==========================================
// 8. PIN VERIFIED STATE IMPLEMENTATION
// ==========================================

void PinVerifiedState::insertCard(ATM& atm) {
    cout << "A card is already inserted" << endl;
}

void PinVerifiedState::enterPin(ATM& atm) {
    cout << "PIN is already verified" << endl;
}

void PinVerifiedState::withdraw(ATM& atm, double amount) {
    // Withdrawal is allowed in this state.
    atm.dispenseCash(amount);
}

void PinVerifiedState::ejectCard(ATM& atm) {
    cout << "Card ejected successfully" << endl;

    // Return to NoCardState.
    atm.setState(new NoCardState());
}

// ==========================================
// 9. MAIN FUNCTION
// ==========================================

int main() {
    // Create the initial state.
    NoCardState noCard;

    // Create ATM with initial state and balance.
    ATM atm(&noCard, 5000);

    // Try withdrawing without inserting a card.
    atm.withdraw(1000);

    // Insert card.
    atm.insertCard();

    // Try withdrawing before PIN verification.
    atm.withdraw(1000);

    // Verify PIN.
    atm.enterPin();

    // Withdraw money.
    atm.withdraw(1500);

    // Eject card.
    atm.ejectCard();

    // Try withdrawing after card is ejected.
    atm.withdraw(500);

    return 0;
}

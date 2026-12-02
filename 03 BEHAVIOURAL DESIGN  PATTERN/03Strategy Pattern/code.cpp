
#include <iostream>
#include <string>

using namespace std;

// Strategy Interface
// Every payment method must implement the pay() function.
class PaymentStrategy {
public:
    virtual void pay(double amount) = 0;

    // Virtual destructor for proper cleanup through base pointer.
    virtual ~PaymentStrategy() {}
};

// Concrete Strategy 1: UPI Payment
class UPIPayment : public PaymentStrategy {
public:
    void pay(double amount) override {
        cout << "Paid Rs. " << amount
             << " using UPI" << endl;
    }
};

// Concrete Strategy 2: Credit Card Payment
class CreditCardPayment : public PaymentStrategy {
public:
    void pay(double amount) override {
        cout << "Paid Rs. " << amount
             << " using Credit Card" << endl;
    }
};

// Concrete Strategy 3: PayPal Payment
class PayPalPayment : public PaymentStrategy {
public:
    void pay(double amount) override {
        cout << "Paid Rs. " << amount
             << " using PayPal" << endl;
    }
};

// Context
// ShoppingCart uses the selected payment strategy.
class ShoppingCart {
private:
    PaymentStrategy* paymentStrategy;

public:
    // Initially, no payment strategy is selected.
    ShoppingCart() {
        paymentStrategy = nullptr;
    }

    // Set or change the payment strategy.
    void setPaymentStrategy(PaymentStrategy* strategy) {
        paymentStrategy = strategy;
    }

    // Checkout using the selected strategy.
    void checkout(double amount) {

        // Check whether a payment method was selected.
        if (paymentStrategy == nullptr) {
            cout << "Please select a payment method"
                 << endl;
            return;
        }

        // Delegate payment processing to the strategy.
        paymentStrategy->pay(amount);
    }
};

int main() {

    // Create the shopping cart.
    ShoppingCart cart;

    // Create different payment strategies.
    UPIPayment upi;
    CreditCardPayment card;
    PayPalPayment paypal;

    // Select UPI payment.
    cart.setPaymentStrategy(&upi);
    cart.checkout(1500);

    // Change strategy to Credit Card.
    cart.setPaymentStrategy(&card);
    cart.checkout(2500);

    // Change strategy to PayPal.
    cart.setPaymentStrategy(&paypal);
    cart.checkout(3500);

    return 0;
}

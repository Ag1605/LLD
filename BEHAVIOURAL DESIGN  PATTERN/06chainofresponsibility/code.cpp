
#include <iostream>
using namespace std;

// ==========================================
// 1. HANDLER INTERFACE
// ==========================================

class Approver {
protected:
    // Pointer to the next approver in the chain.
    Approver* nextApprover;

public:
    // Initialize the next approver as nullptr.
    Approver() {
        nextApprover = nullptr;
    }

    // Connect this approver to the next approver.
    void setNext(Approver* next) {
        nextApprover = next;
    }

    // Every approver must implement this function.
    virtual void approve(int leaveDays) = 0;

    virtual ~Approver() {}
};

// ==========================================
// 2. CONCRETE HANDLER: TEAM LEADER
// ==========================================

class TeamLeader : public Approver {
public:
    void approve(int leaveDays) override {

        // Team Leader can approve up to 2 days.
        if (leaveDays <= 2) {
            cout << "Team Leader approved "
                 << leaveDays << " days of leave"
                 << endl;
        }
        else {
            // Forward request to the next handler.
            cout << "Team Leader cannot approve "
                 << leaveDays << " days"
                 << endl;

            if (nextApprover != nullptr) {
                nextApprover->approve(leaveDays);
            }
            else {
                cout << "Request could not be approved"
                     << endl;
            }
        }
    }
};

// ==========================================
// 3. CONCRETE HANDLER: MANAGER
// ==========================================

class Manager : public Approver {
public:
    void approve(int leaveDays) override {

        // Manager can approve up to 5 days.
        if (leaveDays <= 5) {
            cout << "Manager approved "
                 << leaveDays << " days of leave"
                 << endl;
        }
        else {
            // Forward request to the next handler.
            cout << "Manager cannot approve "
                 << leaveDays << " days"
                 << endl;

            if (nextApprover != nullptr) {
                nextApprover->approve(leaveDays);
            }
            else {
                cout << "Request could not be approved"
                     << endl;
            }
        }
    }
};

// ==========================================
// 4. CONCRETE HANDLER: DIRECTOR
// ==========================================

class Director : public Approver {
public:
    void approve(int leaveDays) override {

        // Director handles requests above 5 days.
        if (leaveDays > 5) {
            cout << "Director approved "
                 << leaveDays << " days of leave"
                 << endl;
        }
        else {
            cout << "Director does not need to approve "
                 << leaveDays << " days"
                 << endl;
        }
    }
};

// ==========================================
// 5. MAIN FUNCTION
// ==========================================

int main() {

    // Create approver objects.
    TeamLeader teamLeader;
    Manager manager;
    Director director;

    // Build the chain:
    // TeamLeader -> Manager -> Director
    teamLeader.setNext(&manager);
    manager.setNext(&director);

    // Submit different leave requests.
    cout << "Request 1: 2 days" << endl;
    teamLeader.approve(2);

    cout << "\nRequest 2: 4 days" << endl;
    teamLeader.approve(4);

    cout << "\nRequest 3: 8 days" << endl;
    teamLeader.approve(8);

    return 0;
}

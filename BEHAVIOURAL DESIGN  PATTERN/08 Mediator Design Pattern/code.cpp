
#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Forward declaration
class User;

// Mediator Interface
// It defines the communication method.
class ChatMediator {
public:
    virtual void sendMessage(string message, User* sender) = 0;

    virtual void addUser(User* user) = 0;

    virtual ~ChatMediator() {}
};

// Colleague: User
// Every user communicates through the mediator.
class User {
protected:
    string name;

    // User stores a reference to the mediator,
    // not to other users.
    ChatMediator* mediator;

public:
    User(string name, ChatMediator* mediator) {
        this->name = name;
        this->mediator = mediator;
    }

    // Send a message through the mediator.
    void send(string message) {
        cout << name << " sends: " << message << endl;

        // The user does not directly contact other users.
        mediator->sendMessage(message, this);
    }

    // Receive a message from the mediator.
    virtual void receive(string message) {
        cout << name << " receives: " << message << endl;
    }

    string getName() {
        return name;
    }

    virtual ~User() {}
};

// Concrete Mediator
// It manages communication between users.
class ChatRoom : public ChatMediator {
private:
    vector<User*> users;

public:
    // Register a user in the chat room.
    void addUser(User* user) override {
        users.push_back(user);
    }

    // Deliver the message to all users
    // except the person who sent it.
    void sendMessage(string message, User* sender) override {
        for (int i = 0; i < users.size(); i++) {

            // Do not send the message back to the sender.
            if (users[i] != sender) {
                users[i]->receive(message);
            }
        }
    }
};

int main() {
    // Create the mediator.
    ChatRoom chatRoom;

    // Create users and connect them to the mediator.
    User user1("Akash", &chatRoom);
    User user2("Rahul", &chatRoom);
    User user3("Aman", &chatRoom);

    // Register all users with the chat room.
    chatRoom.addUser(&user1);
    chatRoom.addUser(&user2);
    chatRoom.addUser(&user3);

    // Users send messages through the mediator.
    user1.send("Hello everyone!");

    cout << endl;

    user2.send("Hi Akash!");

    return 0;
}

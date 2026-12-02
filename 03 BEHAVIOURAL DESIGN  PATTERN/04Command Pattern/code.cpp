
#include <iostream>
using namespace std;

// Command Interface
// Every command must implement the execute() function.
class Command {
public:
    virtual void execute() = 0;

    virtual ~Command() {}
};

// Receiver
// The TV performs the actual operations.
class TV {
public:
    void turnOn() {
        cout << "TV is turned ON" << endl;
    }

    void turnOff() {
        cout << "TV is turned OFF" << endl;
    }

    void increaseVolume() {
        cout << "TV volume increased" << endl;
    }
};

// Concrete Command 1: Turn ON TV
class TurnOnCommand : public Command {
private:
    TV* tv;

public:
    // Command receives the TV object.
    TurnOnCommand(TV* receiver) {
        tv = receiver;
    }

    // Execute the command.
    void execute() override {
        tv->turnOn();
    }
};

// Concrete Command 2: Turn OFF TV
class TurnOffCommand : public Command {
private:
    TV* tv;

public:
    TurnOffCommand(TV* receiver) {
        tv = receiver;
    }

    void execute() override {
        tv->turnOff();
    }
};

// Concrete Command 3: Increase Volume
class VolumeUpCommand : public Command {
private:
    TV* tv;

public:
    VolumeUpCommand(TV* receiver) {
        tv = receiver;
    }

    void execute() override {
        tv->increaseVolume();
    }
};

// Invoker
// Remote control triggers commands.
class Remote {
private:
    Command* command;

public:
    Remote() {
        command = nullptr;
    }

    // Assign a command to the remote.
    void setCommand(Command* newCommand) {
        command = newCommand;
    }

    // Press the remote button.
    void pressButton() {
        if (command == nullptr) {
            cout << "No command assigned" << endl;
            return;
        }

        command->execute();
    }
};

int main() {

    // Create the Receiver.
    TV tv;

    // Create Concrete Commands.
    TurnOnCommand turnOn(&tv);
    TurnOffCommand turnOff(&tv);
    VolumeUpCommand volumeUp(&tv);

    // Create the Invoker.
    Remote remote;

    // Assign Turn ON command.
    remote.setCommand(&turnOn);
    remote.pressButton();

    // Assign Volume UP command.
    remote.setCommand(&volumeUp);
    remote.pressButton();

    // Assign Turn OFF command.
    remote.setCommand(&turnOff);
    remote.pressButton();

    return 0;
}

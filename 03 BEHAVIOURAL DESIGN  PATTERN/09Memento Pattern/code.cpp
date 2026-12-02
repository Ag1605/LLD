
#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Memento
// Stores a snapshot of the TextEditor's state.
class EditorMemento {
private:
    string savedText;

public:
    // Constructor saves the current text.
    EditorMemento(string text) {
        savedText = text;
    }

    // Returns the saved state.
    string getSavedText() {
        return savedText;
    }
};

// Originator
// This is the object whose state we want to save and restore.
class TextEditor {
private:
    string text;

public:
    // Add new text to the editor.
    void write(string newText) {
        text += newText;
    }

    // Display the current text.
    void showText() {
        cout << "Current Text: " << text << endl;
    }

    // Save the current state.
    // A Memento object is created containing the current text.
    EditorMemento saveState() {
        return EditorMemento(text);
    }

    // Restore the editor's state from a Memento.
    void restoreState(EditorMemento memento) {
        text = memento.getSavedText();
    }
};

// Caretaker
// Stores the history of saved states.
// It does not modify the saved state directly.
class History {
private:
    vector<EditorMemento> history;

public:
    // Save a snapshot in the history.
    void save(EditorMemento memento) {
        history.push_back(memento);
    }

    // Return the most recently saved snapshot.
    EditorMemento undo() {
        if (history.empty()) {
            cout << "No previous state available!" << endl;

            // Return an empty snapshot if history is empty.
            return EditorMemento("");
        }

        // Get the latest saved state.
        EditorMemento lastState = history.back();

        // Remove that snapshot from history.
        history.pop_back();

        return lastState;
    }

    // Check whether history contains a saved state.
    bool hasHistory() {
        return !history.empty();
    }
};

int main() {
    // Create the TextEditor.
    TextEditor editor;

    // Create the Caretaker.
    History history;

    // Write the initial text.
    editor.write("Hello");

    // Save the initial state.
    history.save(editor.saveState());

    editor.showText();

    // Add more text.
    editor.write(" World");

    // Save the updated state.
    history.save(editor.saveState());

    editor.showText();

    // Add some more text.
    editor.write(" C++");

    editor.showText();

    cout << "\nUndo Operation 1" << endl;

    // Restore the most recently saved state.
    if (history.hasHistory()) {
        editor.restoreState(history.undo());
    }

    editor.showText();

    cout << "\nUndo Operation 2" << endl;

    // Restore the previous saved state.
    if (history.hasHistory()) {
        editor.restoreState(history.undo());
    }

    editor.showText();

    return 0;
}

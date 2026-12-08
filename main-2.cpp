#include <iostream>
#include <sstream>
#include <string>
#include "EventManager.h"

using namespace std;

// Ask a question and read a full line of input
string ask(const string& question) {
    string answer;
    cout << question;
    getline(cin, answer);
    return answer;
}

// Print the main menu options
void showMenu() {
    cout << "\n===== Event Tracker =====" << endl;
    cout << "1. Add login event" << endl;
    cout << "2. Add error event" << endl;
    cout << "3. Show all events" << endl;
    cout << "4. Search by user" << endl;
    cout << "5. Show summary" << endl;
    cout << "6. Save to file" << endl;
    cout << "0. Save and exit" << endl;
}

int main() {
    EventManager manager;
    string filename = "events.txt";

    // Try loading saved events when the program starts
    if (!manager.loadFromFile(filename)) {
        cout << "Could not open " << filename << ". Starting with an empty list." << endl;
    } else {
        cout << "Events loaded from " << filename << endl;
    }

    bool running = true;
    while (running && cin) {
        showMenu();
        string input = ask("Choose an option: ");
        istringstream iss(input);
        int choice = 0;

        // Make sure the menu choice is a valid number
        if (!(iss >> choice)) {
            cout << "Please type a number." << endl;
        } else if (choice == 1) {
            // Get login event details and add it
            string date = ask("Date (MM/DD/YYYY): ");
            string user = ask("User: ");
            string message = ask("Message: ");
            string result = ask("Result (SUCCESS or FAILED): ");
            manager.addLogin(date, user, message, result);
        } else if (choice == 2) {
            // Get error event details and check that error code is a number
            string date = ask("Date (MM/DD/YYYY): ");
            string user = ask("User: ");
            string message = ask("Message: ");
            string codeInput = ask("Error code: ");
            istringstream codeStream(codeInput);
            int code = 0;

            if (!(codeStream >> code)) {
                cout << "Please type a number." << endl;
            } else {
                manager.addError(date, user, message, code);
            }
        } else if (choice == 3) {
            // Show all stored events
            manager.displayAll();
        } else if (choice == 4) {
            // Search events for a specific user
            manager.searchByUser(ask("User to search for: "));
        } else if (choice == 5) {
            // Show total, login, and error counts
            manager.showSummary();
        } else if (choice == 6) {
            // Save current events to the file
            manager.saveToFile(filename);
            cout << "Saved." << endl;
        } else if (choice == 0) {
            // Save and stop the menu loop
            manager.saveToFile(filename);
            cout << "Saved. Goodbye." << endl;
            running = false;
        } else {
            cout << "Please choose a number from the menu." << endl;
        }
    }

    return 0;
}
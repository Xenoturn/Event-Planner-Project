// ErrorEvent.cpp Ramel Miles
#include <iostream>
#include <string>
#include "ErrorEvent.h"

using namespace std;

// Save the error code in this object and pass shared fields to Event
ErrorEvent::ErrorEvent(int id, const string& date, const string& user,
                       const string& message, int errorCode)
    : Event(id, date, user, message) {
    this->errorCode = errorCode;
}

// Return the event type label for this class
string ErrorEvent::getType() const {
    return "ERROR";
}

// Convert the error code to text for file saving
string ErrorEvent::getExtra() const {
    return to_string(errorCode);
}

// Print the error event details to the console
void ErrorEvent::display() const {
    cout << "[ERROR] " << *this << " | Code: " << errorCode << endl;
}
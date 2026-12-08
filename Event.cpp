// Event.cpp - Ramel Miles
#include <iostream>
#include "Event.h"

using namespace std;

// Replace commas with semicolons so commas do not break the save file
string removeCommas(string text) {
    for (size_t i = 0; i < text.length(); i++) {
        if (text[i] == ',') {
            text[i] = ';';
        }
    }
    return text;
}

// Set the base event fields and clean commas from user and message
Event::Event(int id, const string& date, const string& user, const string& message) {
    this->id = id;
    this->date = date;
    this->user = removeCommas(user);
    this->message = removeCommas(message);
}

// Empty destructor for base class cleanup
Event::~Event() {
}

// Default type label (overridden by child classes)
string Event::getType() const {
    return "EVENT";
}

// Default extra field (overridden by child classes)
string Event::getExtra() const {
    return "";
}

// Print this event using the overloaded << operator
void Event::display() const {
    cout << "[EVENT] " << *this << endl;
}

// Return the event ID
int Event::getId() const {
    return id;
}

// Return the event date
string Event::getDate() const {
    return date;
}

// Return the username
string Event::getUser() const {
    return user;
}

// Return the event message
string Event::getMessage() const {
    return message;
}

// Format the event fields when printing with <<
ostream& operator<<(ostream& os, const Event& e) {
    os << "ID: " << e.id << " | " << e.date << " | " << e.user << " | " << e.message;
    return os;
}
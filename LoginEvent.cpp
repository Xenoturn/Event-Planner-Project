// LoginEvent.cpp
#include "LoginEvent.h"
#include <iostream>

using namespace std;

// ": Event(id, date, user, message)" hands the shared data to the parent's constructor
LoginEvent::LoginEvent(int id, const string& date, const string& user,
                       const string& message, const string& result)
    : Event(id, date, user, message){ //the parent builds the id, date, user and message first
    this->result = result; //then this class stores its own data, this-> separates the member from the parameter with the same name
}

string LoginEvent::getType() const{
    return "LOGIN"; //saveToFile and showSummary use this to tell the event types apart
}

string LoginEvent::getExtra() const{
    return result; //saveToFile writes this as the last field on the line
}

void LoginEvent::display() const{
    cout << "[LOGIN] " << *this << " | Result: " << result << endl; //*this is the event itself, so the overloaded << from Event prints the shared fields, then we add the result
}

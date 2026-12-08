#include "LoginEvent.h"
#include <iostream>

using namespace std;

LoginEvent::LoginEvent(int id, const string& date, const string& user, const string& message, const string& result) : Event (id, date, user, message){
    // The parent Event class stores what every Event has into it
    
    this->result = result; //stores the classes data, seperates the member from the parameter that has the same name before
    
}

string LoginEvent::getType() const{
    return "LOGIN"; //saveToFile and showsummary will use this to tell the event types apart when needed
    
}

string LoginEvent::getExtra() const{
    return result; //saveToFile writes this later
}

void LoginEvent::display() const{
    cout << "[LOGIN] " << *this << " | Result: " << result << endl;
    
    //*this is a point to the event itself, and the operator overloading from Events prints the shared categories with the result included
}


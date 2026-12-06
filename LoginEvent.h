// LoginEvent.h  -  CHILD class: someone tried to log in
#ifndef LOGINEVENT_H
#define LOGINEVENT_H

#include "Event.h"

using namespace std;

class LoginEvent : public Event{   // ": public Event" means LoginEvent inherits everything from Event
private: //keeps the result hidden so only this class can change it (encapsulation)
    string result;             // "SUCCESS" or "FAILED"

public:
    LoginEvent(int id, const string& date, const string& user,
               const string& message, const string& result); //parameterized constructor, takes the shared event data plus the login result

    // these replace the versions in Event
    virtual string getType() const; //returns the type name for this child
    virtual string getExtra() const; //returns the extra info, which is the login result here
    virtual void display() const; //prints a login event its own way
};

#endif

#ifndef LOGINEVENT_H
#define LOGINEVENT_H

#include "Event.h"

using namespace std;

class LoginEvent : public Event{ //LoginEvent is a derived class from Event using hierachial with ErrorEvent inheritence, it obtains everything from event
    
    private: //kept private for same reason, to keep it from being unnecessarily modified
    
    string result; //either Success or failed
    
    public: 
    
    LoginEvent(int id, const string& date, const string& user, const string& message, const string& result); //parameterized constructor that takes the event data
    
    virtual string getType() const; //returns the type name
    virtual string getExtra() const; //returns the extra info which is the login result
    
    virtual void display() const; //prints the login event
};
    
#endif
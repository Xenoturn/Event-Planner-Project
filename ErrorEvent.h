// ErrorEvent.h  -  CHILD class: something went wrong
// Author: Ramel Miles (Person A)
#ifndef ERROREVENT_H
#define ERROREVENT_H

#include "Event.h"

using namespace std;

// Child class of Event for tracking error events
class ErrorEvent : public Event {
private:
    // Numeric code describing the error
    int errorCode;

public:
    // Initialize base Event fields and this error event's code
    ErrorEvent(int id, const string& date, const string& user,
               const string& message, int errorCode);

    // Return "ERROR" as the event type
    virtual string getType() const;

    // Return errorCode as text for file saving
    virtual string getExtra() const;

    // Print error event details to the console
    virtual void display() const;
};

#endif
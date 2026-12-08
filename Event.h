// Event.h - Ramel Miles
#ifndef EVENT_H
#define EVENT_H

#include <iostream>
#include <string>

using namespace std;

// Base class holding fields shared by all event types
class Event {
protected:
    int id;
    string date;
    string user;
    string message;

public:
    // Set the shared event fields
    Event(int id, const string& date, const string& user, const string& message);

    // Virtual functions so child classes can use their own versions
    virtual ~Event();
    virtual string getType() const;
    virtual string getExtra() const;
    virtual void display() const;

    // Getters for each shared field
    int getId() const;
    string getDate() const;
    string getUser() const;
    string getMessage() const;

    // Allow printing an Event directly with cout <<
    friend ostream& operator<<(ostream& os, const Event& e);
};

#endif
// EventManager.h  -  keeps ALL the events in one vector and does the searching and file work
#ifndef EVENTMANAGER_H
#define EVENTMANAGER_H

#include <string>
#include <vector>
#include "Event.h"

using namespace std;

// TEMPLATE (Lesson 2): works for any vector whose items have a display() function.
// A template has to live in the header file.
template <typename T>
void showAll(const vector<T>& items){ //T is whatever type the vector holds, here it is Event*
    for (size_t i = 0; i < items.size(); i++){ //goes through every item in the vector
        items[i]->display();     // items are Event pointers, so each event prints itself its own way
    }
}

class EventManager{
private: //keeps the vector hidden so only EventManager can change it (encapsulation)
    vector<Event*> events;    // pointers to Event: can point at a LoginEvent OR an ErrorEvent

public:
    EventManager(); //default constructor
    ~EventManager();               // frees the events we created with new (Lesson 8, slide 11)

    void addLogin(const string& date, const string& user,
                  const string& message, const string& result); //builds a LoginEvent and stores it
    void addError(const string& date, const string& user,
                  const string& message, int errorCode); //builds an ErrorEvent and stores it

    void displayAll() const; //prints every event using the template
    void searchByUser(const string& user) const; //prints only the events for one user
    void showSummary() const; //prints the total, login and error counts

    void saveToFile(const string& filename) const; //const because saving does not change the events
    void loadFromFile(const string& filename); //not const because loading replaces the events vector
};

#endif

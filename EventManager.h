#ifndef EVENTMANAGER_H //checks if header is defined
#define EVENTMANAGER_H //defines header

#include <string>
#include <vector>
#include "Event.h"

using namespace std;

template <typename T>

void showAll (const vector<T>& items){ //template centered around displaying which ever type the vector holds, T represents that
for (size_t i = 0; i < items.size(); i++){ //index based loop to go through all the items
    items[i]->display(); // items are Event pointers, so each events prints itself in it's own variation
}
}

class EventManager{
    private:
    vector<Event*> events; // we made this private so EventManager doesn't mess up pointers outside of the code
    
    public: 
    EventManager(); //constructor
    
    void addLogin (const string& date, const string& user, const string& message, const string& result); //builds a LoginEvent and stores it
    void addError(const string& date, const string& user, const string& message, int errorCode); //same function as the code line before, just this is centered around ErrorEvent

    void displayAll() const; //prints all the events
    void searchByUser (const string& user) const; //prints only the events for one user
    void showSummary() const; //prints the total, login and error counts for the events
    
    void saveToFile(const string& filename) const;
    bool loadFromFile(const string& filename); 
    
    //we kept everything const because they are only meant to read events, not change them, we didn't want any unwanted modifications happening
    
    ~EventManager(); //deallocates the memory
};

#endif //stops the compiler
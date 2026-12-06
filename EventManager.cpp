// EventManager.cpp   (Person B)   Jayden Beckford
#include "EventManager.h"
#include "LoginEvent.h"
#include "ErrorEvent.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

// GIVEN
EventManager::EventManager(){ //nothing to set up, the events vector starts out empty
}

void EventManager::addLogin(const string& date, const string& user,
                            const string& message, const string& result){
    int newId = events.size() + 1; //the new id is how many events exist plus one, so ids go 1, 2, 3...
    events.push_back(new LoginEvent(newId, date, user, message, result)); //new builds the LoginEvent in memory, push_back stores its pointer in the vector
}

// STEP 2
void EventManager::addError(const string& date, const string& user,
                            const string& message, int errorCode){
    int newId = events.size() + 1; //same id idea as addLogin
    events.push_back(new ErrorEvent(newId, date, user, message, errorCode)); //an ErrorEvent IS an Event, so its pointer fits in a vector of Event pointers
}

// STEP 3: show everything
void EventManager::displayAll() const{
    if (events.empty()){ //first check if there is anything to show
        cout << "No events yet." << endl; //tells the user instead of printing nothing
        return; //leaves the function early since there is nothing left to do
    }
    showAll(events); //template from EventManager.h, it loops through and calls display() on every pointer
}

// STEP 4: search
void EventManager::searchByUser(const string& user) const{
    int found = 0; //counts the matches so we know if nothing was found at the end
    for (size_t i = 0; i < events.size(); i++){ //goes through every event one by one
        if (events[i]->getUser() == user){ //-> because events[i] is a pointer, this checks if the event belongs to that user
            events[i]->display(); //polymorphism, this runs the LoginEvent or ErrorEvent version depending on what the pointer really points at
            found++; //adds one to the match count
        }
    }
    if (found == 0){ //after the loop, no matches means the user has no events
        cout << "No events found for user: " << user << endl;
    }
}

// STEP 5: summary
void EventManager::showSummary() const{
    int logins = 0; //one counter for each type of event
    int errors = 0;
    for (size_t i = 0; i < events.size(); i++){ //goes through every event
        if (events[i]->getType() == "LOGIN"){ //getType() tells us which kind of event it is
            logins++;
        } else if (events[i]->getType() == "ERROR"){
            errors++;
        }
    }
    cout << "Total events: " << events.size() << endl; //total is just the size of the vector
    cout << "Logins: " << logins << endl;
    cout << "Errors: " << errors << endl;
}

// STEP 6: save to file.  One event per line:   type,id,date,user,message,extra
void EventManager::saveToFile(const string& filename) const{
    ofstream outFile(filename); //opens the file for writing, an old file with the same name gets replaced
    if (!outFile){ //if the file could not be opened
        throw runtime_error("Could not open file for saving: " + filename); //throw an error, main catches it so the program does not crash
    }
    for (size_t i = 0; i < events.size(); i++){ //one line per event
        outFile << events[i]->getType() << "," << events[i]->getId() << ","
                << events[i]->getDate() << "," << events[i]->getUser() << ","
                << events[i]->getMessage() << "," << events[i]->getExtra() << endl; //commas separate the fields so we can split them back apart when loading
    }
}

// STEP 7: load from file
void EventManager::loadFromFile(const string& filename){
    ifstream inFile(filename); //opens the file for reading
    if (!inFile){ //if the file could not be opened, like on the first run when it does not exist yet
        throw runtime_error("Could not open file: " + filename); //same idea as saving, main catches it
    }

    for (size_t i = 0; i < events.size(); i++){ //empties the list first so loading twice does not duplicate events
        delete events[i]; //frees the memory for each event
    }
    events.clear(); //then removes the leftover pointers from the vector

    string line;
    while (getline(inFile, line)){ //reads the file one full line at a time until there are no lines left
        if (line.empty()){ //skips blank lines
            continue;
        }

        stringstream ss(line); //puts the line in a stringstream so we can split it at the commas
        string type, idText, date, user, message, extra;
        getline(ss, type, ','); //the first five getlines stop at a comma
        getline(ss, idText, ','); //the id is still text at this point
        getline(ss, date, ',');
        getline(ss, user, ',');
        getline(ss, message, ',');
        getline(ss, extra); //the last one takes the rest of the line since there is no comma after it

        int id = 0; //starts at 0 so it always has a value
        stringstream idStream(idText); //second stringstream to turn the id text into a number
        if (!(idStream >> id)){ //>> reads the number out, if that fails the text was not a number
            cout << "Skipping bad line: " << line << endl; //so we warn the user and skip the line instead of crashing
            continue;
        }

        if (type == "LOGIN"){ //type decides which kind of object to build
            events.push_back(new LoginEvent(id, date, user, message, extra)); //for a login, extra is the result text
        } else if (type == "ERROR"){
            int errorCode = 0;
            stringstream codeStream(extra); //for an error, extra is the error code so it also has to become a number
            if (!(codeStream >> errorCode)){ //same check as the id
                cout << "Skipping bad line: " << line << endl;
                continue;
            }
            events.push_back(new ErrorEvent(id, date, user, message, errorCode)); //builds the ErrorEvent and stores its pointer
        }
    }
}

// STEP 1: clean up memory (every "new" needs a "delete")
EventManager::~EventManager(){ //destructor runs automatically when the EventManager goes out of scope
    for (size_t i = 0; i < events.size(); i++){
        delete events[i]; //every event was made with new, so each one has to be deleted to avoid a memory leak
    }
}

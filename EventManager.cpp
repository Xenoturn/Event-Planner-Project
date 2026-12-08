#include "EventManager.h"
#include "LoginEvent.h"
#include "ErrorEvent.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

EventManager::EventManager(){ 
}

//scope resolution operator was used throughout each to specify the function belongs to EventManager

void EventManager::addLogin(const string& date, const string& user, const string& message, const string& result){
    
    int newID = events.size() + 1; //the new id is how many events exist plus one
    
    events.push_back(new LoginEvent(newID, date, user, message, result)); //push_back stores its pointer in the vector
    
}

void EventManager::addError(const string& date, const string& user, const string& message, int errorCode){
    int newID = events.size() + 1; //same function as before with addLogin
    
    events.push_back (new ErrorEvent(newID, date, user, message, errorCode));
}



void EventManager::displayAll() const{
    if (events.empty()){
        cout << "No events yet to display" << endl; //states that there is nothing in Events yet
    } else {
        showAll(events); //from header, it does the loop to show all events
    }
}

void EventManager::searchByUser (const string& user) const{
    int found = 0; //integer to count the amount of matches for user
    
    for (size_t i = 0; i < events.size(); i++){ //loop to go through each event
        if (events[i]->getUser() == user) { //checks if event belongs to the user
            events[i]->display(); //this is where we incorporated polymorphism in having it either run LoginEvent or Error based on what the pointer points what
            
            found++;
        }
    }

if (found == 0){ //checks if anything was found, if not, outputs below
    cout << "No events found for user: " << user << endl; 
}

}

void EventManager::showSummary() const{
    int logins = 0;
    int errors = 0;
    
    //both meant to be used as counters like how found was used as one
    
    for (size_t i = 0; i < events.size(); i++){
        if (events[i]->getType() == "LOGIN"){ //getType is meant to figure out which type of event it is
            logins++;
        } else if (events[i]->getType() == "ERROR"){
            errors++;
        }
    }

cout << "Total events: " << events.size() << endl; // outputs the amount of events
cout << "Logins: " << logins << endl;
cout << "Errors: " << errors << endl;
}


void EventManager::saveToFile (const string& filename) const{


ofstream outFile(filename); //opens the file for writing

if(!outFile){ //if the file can't be opened
    cerr << "File could not be opened for saving" << endl;
    return;
}


for (size_t i = 0; i < events.size(); i++){ // loop for saving events 

outFile << events[i]->getType() << "," << events[i]->getId() << "," << events[i]->getDate() << "," << events[i]->getUser() << "," << events[i]->getMessage() << "," << events[i]->getExtra() << endl;


//commas are used to seperate each category
}
}

bool EventManager::loadFromFile (const string& filename){
    ifstream inFile(filename); //opens the file for reading
    if (!inFile){ //same function as before in checking if it can be opened
        cerr << "File could not be opened" << endl;
        return false;
    }

for (size_t i = 0; i < events.size(); i++){
    delete events[i]; //frees memory since every event was created with new, it stops a memory leak from happening
    
}

events.clear(); //gets rid of unnecessary pointers that we in the vector still, basically cleans the vector

string line; //placeholder to use when getting whats in the file

while (getline(inFile, line)){ //reads every line and doesn't skip the whitespace

  if (!line.empty()){ // puts the placeholder line into string stream so it can be used to present and split up the categories we use
      istringstream ss(line);
      
      
      string type, idText, date, user, message, extra;
      
      getline (ss, type, ','); //getline that doesn't skip whitespace
      
      getline (ss, idText, ',');
      
      getline (ss, date, ',');
      
      getline (ss, user, ',');
      
      getline (ss, message, ','); //commas used once again for presentation and spacing
      
      getline (ss, extra); //takes the rest of the line in case there is anything extra
      
int id = 0; //creates a int for id
istringstream idStream(idText); //this stringstream will turn the idtext into a number

if (idStream >> id){
    
    if (type == "LOGIN") { //type basically checks if it's LOGIN or ERROR event
        events.push_back (new LoginEvent(id, date, user, message, extra)); //pushes the info to the back of events
            
        } else if (type == "ERROR"){
            int errorCode = 0;
            istringstream codeStream(extra); //made to place extra in error
            
            codeStream >> errorCode;
            
             events.push_back(new ErrorEvent(id, date, user, message, errorCode)); //builds the ErrorEvent and stores
        }

}
}
}
    return true;
}
EventManager::~EventManager(){ //destructor runs automatically when anything is out of scope
    for (size_t i = 0; i < events.size(); i++){
        delete events[i]; // as stated previously, since events were made with new, it needs to be deleted
    }
}
    
    
    
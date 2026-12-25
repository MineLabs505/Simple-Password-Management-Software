#include "../Headers/password.h"

Password::Password(std::string newId, std::string newTitle, std::string newUsername, std::string newPassword, std::string newDateAdded, std::string newWebsite, std::string newNotes){
    id = newId;
    title = newTitle;
    username = newUsername;
    password = newPassword;
    dateAdded = newDateAdded;
    website = newWebsite;
    notes = newNotes;
}

Password::Password(){
    id = "-1";
    title = "noName";
    username = "none";
    password = "none";
    dateAdded = "none";
    website = "none";
    notes = "none";
}
//Getters
std::string Password::getId() const{return id;}
std::string Password::getTitle() const{return title;}
std::string Password::getUsername() const{return username;}
std::string Password::getPassword() const{return password;}
std::string Password::getDateAdded() const{return dateAdded;}
std::string Password::getWebsite() const{return website;}
std::string Password::getNotes() const{return notes;}

//Setters
void Password::setId(std::string newId){id = newId;}
void Password::setTitle(std::string newTitle){title = newTitle;}
void Password::setUsername(std::string newUsername){username = newUsername;}
void Password::setPassword(std::string newPassword){password = newPassword;}
void Password::setDateAdded(std::string newDateAdded){dateAdded = newDateAdded;}
void Password::setWebsite(std::string newWebiste){website = newWebiste;}
void Password::setNotes(std::string newNotes){notes = newNotes;}
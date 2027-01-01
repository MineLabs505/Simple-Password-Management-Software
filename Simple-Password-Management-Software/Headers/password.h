#ifndef PASSWORD_H
#define PASSWORD_H

#include <string>
#include <vector>

class Password{
    //Private includes: id, title, username, password, date added, site, notes
    private:
    std::string id;
    std::string title;
    std::string username;
    std::string password;
    std::string dateAdded;
    std::string website;
    std::string notes;

    public:
    Password(std::string newId, std::string newTitle, std::string newUsername, std::string newPassword, std::string newDateAdded, std::string newWebsite, std::string newNotes);
    Password();
    //Each private data member will have dedicated getters and setters.
    std::string getId() const;
    std::string getTitle() const;
    std::string getUsername() const;
    std::string getPassword() const;
    std::string getDateAdded() const;
    std::string getWebsite() const;
    std::string getNotes() const;

    void setId(std::string newId);
    void setTitle(std::string newTitle);
    void setUsername(std::string newUsername);
    void setPassword(std::string newPassword);
    void setDateAdded(std::string newDateAdded);
    void setWebsite(std::string newWebsite);
    void setNotes(std::string newNotes);
};
#endif
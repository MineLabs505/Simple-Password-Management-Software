#ifndef DATABASE_H
#define DATABASE_H

#include <vector>
#include <fstream>
#include <nlohmann/json.hpp>
#include <boost/uuid/random_generator.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <filesystem>
#include <memory>
#include <ctime>
#include "password.h"
#include "encryption.h"

class Database{
    private:
    std::vector<Password> passwordObjectVector;
    std::vector<std::string> matchedPasswords;
    std::unique_ptr<Encryption> encryptor;
    std::ifstream readInDatabase;
    std::ofstream writeOutDatabase;
    size_t const bufferSize = 1024;
    char buffer[1024];
    size_t totalBytesWritten = 0;
    size_t totalBytesToWrite;
    size_t bytesToWrite;
    std::string encryptedData;
    std::string decryptedData;
    nlohmann::json serializedData;
    void loadDataFromFile(std::string& filePath);
    std::string currentDatabaseFilePath;
    Password currPasswordObject;
    std::string currId;
    std::string currTitle;
    std::string currUsername;
    std::string currPassword;
    std::string currDateAdded;
    std::string currWebsite;
    std::string currNotes;
    boost::uuids::uuid randomUuid;
    boost::uuids::random_generator uuidGenerator;
    bool isNewDatabase;
    void merge(int i, int j, int k, bool uuidMode);
    void mergeSort(int i, int k, bool uuidMode);
    int databaseSize();
    bool incorrectPassword;
    public:
    Database(std::string masterPassword, std::string databaseFilePath);
    void createPassword(std::string title, std::string username, std::string password, std::string dateAdded, std::string website, std::string notes);
    std::vector<std::string> readPassword(bool all, std::string titleToFind = "");
    void updatePassword(std::string id, std::string newTitle, std::string newUsername, std::string newPassword, std::string newDateAdded, std::string newWebsite, std::string newNotes);
    void deletePassword(std::string id);
    void encryptAndSaveToFile(bool saveDatabase);
    std::string passwordQuery(char field, std::string uuid);
    bool getIsIncorrectPassword() const;
};
#endif
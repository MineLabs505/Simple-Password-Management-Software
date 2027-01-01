#include "../Headers/database.h"

//A private helper function loadDataFromFile will load encrypted data from a bin file
void Database::loadDataFromFile(std::string& filePath){
    std::string stringPath = std::filesystem::current_path().string();
    //If the filePath is the default dir, no file, its a new database to be created in the default path
    std::filesystem::path CWD = std::filesystem::current_path();
    std::filesystem::path defaultDir = CWD / "databases";
    if (defaultDir == filePath){
        //Make a file called database.bin in the default dir
        defaultDir /= "database";
        //Database name is in format: database(timestamp).bin
        time_t currentTime;
        time(&currentTime);
        char timeBuffer[32];
        struct tm* timeInfo = localtime(&currentTime);
        strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d_%H-%M-%S", timeInfo);
        std::string fileName = defaultDir.string();
        fileName.append("(");
        fileName.append(timeBuffer);
        fileName.append(").bin");
        std::ofstream newDatabase(fileName);
        newDatabase.close();
        //Close newly created file
        currentDatabaseFilePath = fileName;
        //Set isNewDatabase to true
        isNewDatabase = true;
        //No encrypted data set
    }
    //If the filepath isn't the CWD no file, it must be a filpath to an existing database
    else{
        //Attempt to open
        readInDatabase.open(filePath, std::ios::in | std::ios::binary);
        //Read in binary using a buffer in chunks
        if (readInDatabase.is_open()){
            while (readInDatabase.read(buffer, sizeof(buffer))){
                encryptedData.append(buffer, readInDatabase.gcount());
            }
            //Read in the last partial chunck size
            if (readInDatabase.gcount() > 0){
                encryptedData.append(buffer, readInDatabase.gcount());
            }
            readInDatabase.close();
            currentDatabaseFilePath = filePath;
            //Set isNewDatabase to false
            isNewDatabase = false;
        }
    }
}

Database::Database(std::string masterPassword, std::string databaseFilePath){

    //Load Data, set the encryptor object with the password and data
    loadDataFromFile(databaseFilePath);
    encryptor = std::make_unique<Encryption>(masterPassword, encryptedData);
    incorrectPassword = false;

    //Constructor instructions only if an old database
    if (!isNewDatabase){
        //Decrypt database
        decryptedData = encryptor->decryptDatabase();
        //If an error (wrong password, decryption error) happens:
        if (decryptedData == ""){
            //We entered in the wrong password
            incorrectPassword = true;
        }
        //Correct password
        else{
            incorrectPassword = false;
            //Serialize
            serializedData = nlohmann::json::parse(decryptedData);
            //The json for the database is constructed as follows: "database": {"uuid": {"key": value}}, with multiple uuid objects and multiple key: value pairs within them.
            //First, get the uuid of the password
            for (auto& [passwordUuid, passwordData ] : serializedData["database"].items()){
                currId = passwordUuid;
                //Now, get the data nested within the uuid
                currTitle = passwordData["title"].get<std::string>();
                currUsername = passwordData["username"].get<std::string>();
                currPassword = passwordData["password"].get<std::string>();
                currDateAdded = passwordData["dateAdded"].get<std::string>();
                currWebsite = passwordData["website"].get<std::string>();
                currNotes = passwordData["notes"].get<std::string>();

                //Set the values of the password object
                currPasswordObject.setId(currId);
                currPasswordObject.setTitle(currTitle);
                currPasswordObject.setUsername(currUsername);
                currPasswordObject.setPassword(currPassword);
                currPasswordObject.setDateAdded(currDateAdded);
                currPasswordObject.setWebsite(currWebsite);
                currPasswordObject.setNotes(currNotes);

                //Finally, append the password object to the databases password object array
                passwordObjectVector.push_back(currPasswordObject);
            }
        }
    }
}

//Saves and writes database to an encrypted bin file. No arguments are needed as the database object is already set with all the data it needs.
void Database::encryptAndSaveToFile(bool saveDatabase){
    //Erase all data on our JSON object
    serializedData.clear();
    std::string topKey = "database";
    //If we want to save our database to file
    if (saveDatabase){
        //For every password
        for (auto& object : passwordObjectVector){
            //Add a key corresponding to the password object's UUID to the "database" key in our JSON object
            //And add password information to the UUID as key value pairs
            currId = object.getId();
            currTitle = object.getTitle();
            currUsername = object.getUsername();
            currPassword = object.getPassword();
            currDateAdded = object.getDateAdded();
            currWebsite = object.getWebsite();
            currNotes = object.getNotes();
            serializedData["database"][currId] = {{"title", currTitle}, {"username", currUsername}, {"password", currPassword}, {"dateAdded", currDateAdded}, {"website", currWebsite}, {"notes", currNotes}};
        }

        //Now that the data is serialized, we can further format it...
        decryptedData = serializedData.dump(4);
        //...encrypt it...
        encryptedData = encryptor->encryptDatabase(decryptedData);
        //...and write it to a bin file
        totalBytesToWrite = encryptedData.size();
        writeOutDatabase.open(currentDatabaseFilePath, std::ios::trunc | std::ios::out | std::ios::binary);
        if (writeOutDatabase.is_open()){
            //While all bytes aren't written to the file...
            totalBytesWritten = 0;
            while (totalBytesWritten < encryptedData.size()){
                //Calculate how many bytes we can write in this iteration (either 1024 or <1024)
                bytesToWrite = std::min(bufferSize, totalBytesToWrite - totalBytesWritten);
                //Write the <=1024 byte buffer to the file
                writeOutDatabase.write(encryptedData.data() + totalBytesWritten, bytesToWrite);
                //Increment the total bytes written by the bytes we wrote in this iteration
                totalBytesWritten += bytesToWrite;
            }
            writeOutDatabase.close();
        }
    }
    //If we don't want to save the database
    else if (!saveDatabase){
        //Write in some default, encrypted data along with the salt + iv
        serializedData["database"] = {};
        decryptedData = serializedData.dump(4);
        encryptedData = encryptor->encryptDatabase(decryptedData);
        totalBytesToWrite = encryptedData.size();
        //Checks if the database is empty (new file)
        readInDatabase.open(currentDatabaseFilePath, std::ios::in | std::ios::binary);
        if (readInDatabase.is_open()){
            //If brand new file / empty
            if (readInDatabase.peek() == std::ostream::traits_type::eof()){
                readInDatabase.close();
                //Write in the default encryption data
                writeOutDatabase.open(currentDatabaseFilePath, std::ios::trunc | std::ios::out | std::ios::binary);
                if (writeOutDatabase.is_open()){
                    //While all bytes aren't written to the file...
                    totalBytesWritten = 0;
                    while (totalBytesWritten < encryptedData.size()){
                        //Calculate how many bytes we can write in this iteration (either 1024 or <1024)
                        bytesToWrite = std::min(bufferSize, totalBytesToWrite - totalBytesWritten);
                        //Write the <=1024 byte buffer to the file
                        writeOutDatabase.write(encryptedData.data() + totalBytesWritten, bytesToWrite);
                        //Increment the total bytes written by the bytes we wrote in this iteration
                        totalBytesWritten += bytesToWrite;
                    }
                    writeOutDatabase.close();
                }
            }
            //If not brand new, don't touch the file contents
            else{
                readInDatabase.close();
            }
        }
    }
}

//Creates a new password object and appends it the passwordObject vector
//NOTE: The chances of generating a duplicate UUID is VERY low, in relation to the scale of this program, we don't need to worry about duplicates
void Database::createPassword(std::string title, std::string username, std::string password, std::string dateAdded, std::string website, std::string notes){
    //Generate a random UUID
    randomUuid = uuidGenerator();
    //Convert it to a string
    currId = boost::uuids::to_string(randomUuid);
    //Set the rest of the data
    currTitle = title;
    currUsername = username;
    currPassword = password;
    currDateAdded = dateAdded;
    currWebsite = website;
    currNotes = notes;
    //Set the password object with the data and append it to our vector
    currPasswordObject.setId(currId);
    currPasswordObject.setTitle(currTitle);
    currPasswordObject.setUsername(currUsername);
    currPasswordObject.setPassword(currPassword);
    currPasswordObject.setDateAdded(currDateAdded);
    currPasswordObject.setWebsite(currWebsite);
    currPasswordObject.setNotes(currNotes);
    passwordObjectVector.push_back(currPasswordObject);
}

//Reads password objects from the passwordObject vector either via an id or a title
std::vector<std::string> Database::readPassword(bool all, std::string titleToFind){
    //Ensure the matchedPasswords vector is empty
    matchedPasswords.clear();
    //If a title argument is passed...
    if (!all){
        //Sort our vector first before searching
        mergeSort(0, databaseSize() - 1, false);
        //We'll use a binary search to search for matching passwords the fastest
        int mid = 0;
        int low = 0;
        int high = databaseSize() - 1;
        while (high >= low){
            mid = (high + low) / 2;
            std::transform(titleToFind.begin(), titleToFind.end(), titleToFind.begin(), ::tolower);
            std::string lowerObjectTitle = passwordObjectVector.at(mid).getTitle();
            std::transform(lowerObjectTitle.begin(), lowerObjectTitle.end(), lowerObjectTitle.begin(), ::tolower);
            if (lowerObjectTitle < titleToFind){
                low = mid + 1;
            }
            else if (lowerObjectTitle > titleToFind){
                high = mid - 1;
            }
            else{
                matchedPasswords.push_back(passwordObjectVector.at(mid).getId());
                int oldMid = mid;
                while ((mid + 1) <= (databaseSize() - 1)){
                    lowerObjectTitle = passwordObjectVector.at(mid + 1).getTitle();
                    std::transform(lowerObjectTitle.begin(), lowerObjectTitle.end(), lowerObjectTitle.begin(), ::tolower);
                    if (lowerObjectTitle == titleToFind){
                        matchedPasswords.push_back(passwordObjectVector.at(mid + 1).getId());
                        mid += 1;
                    }
                    else{
                        break;
                    }
                }
                mid = oldMid;
                while ((mid - 1) >= 0){
                    lowerObjectTitle = passwordObjectVector.at(mid - 1).getTitle();
                    std::transform(lowerObjectTitle.begin(), lowerObjectTitle.end(), lowerObjectTitle.begin(), ::tolower);
                    if (lowerObjectTitle == titleToFind){
                        matchedPasswords.insert(matchedPasswords.begin() + 0, passwordObjectVector.at(mid - 1).getId());
                        mid -= 1;
                    }
                    else{
                        break;
                    }
                }
                break;
            }
        }
        return matchedPasswords;
    }
    //Else if all is set to true
    else{
        //Return the entire database
        mergeSort(0, databaseSize() - 1, false);
        for (auto& object : passwordObjectVector){
            matchedPasswords.push_back(object.getId());
        }
        return matchedPasswords;
    }
}

//Updates password object's data from the passwordObject vector
void Database::updatePassword(std::string id, std::string newTitle, std::string newUsername, std::string newPassword, std::string newDateAdded, std::string newWebsite, std::string newNotes){
    //Look for the password object with the matching UUID using a binary search
    mergeSort(0, databaseSize() - 1, true);
    int mid = 0;
    int low = 0;
    int high = databaseSize() - 1;
    while (high >= low){
        mid = (high + low) / 2;
        if (passwordObjectVector.at(mid).getId() < id){
            low = mid + 1;
        }
        else if (passwordObjectVector.at(mid).getId() > id){
            high = mid - 1;
        }
        else{
            //Update with the new info
            passwordObjectVector.at(mid).setTitle(newTitle);
            passwordObjectVector.at(mid).setUsername(newUsername);
            passwordObjectVector.at(mid).setPassword(newPassword);
            passwordObjectVector.at(mid).setDateAdded(newDateAdded);
            passwordObjectVector.at(mid).setWebsite(newWebsite);
            passwordObjectVector.at(mid).setNotes(newNotes);
            break;
        }
    }
}

//Deletes password objects from the passwordObject vector
void Database::deletePassword(std::string id){
    //Find the object to delete using binary search
    mergeSort(0, databaseSize() - 1, true);
    int mid = 0;
    int low = 0;
    int high = databaseSize() - 1;
    while (high >= low){
        mid = (high + low) / 2;
        if (passwordObjectVector.at(mid).getId() < id){
            low = mid + 1;
        }
        else if (passwordObjectVector.at(mid).getId() > id){
            high = mid - 1;
        }
        else{
            //Delete on match
            passwordObjectVector.erase(passwordObjectVector.begin() + mid);
            break;
        }
    }
}

//This function returns the attribute of a specified password object
std::string Database::passwordQuery(char field, std::string uuid){
    //Use the binary search algorithm to find the uuid
    mergeSort(0, databaseSize() - 1, true);
    int mid = 0;
    int low = 0;
    int high = databaseSize() - 1;
    while (high >= low){
        mid = (high + low) / 2;
        if (passwordObjectVector.at(mid).getId() < uuid){
            low = mid + 1;
        }
        else if (passwordObjectVector.at(mid).getId() > uuid){
            high = mid - 1;
        }
        else{
            //Switch to decide update branch
            switch (field){
                case 'i':
                    return passwordObjectVector.at(mid).getId();
                    break;
                case 't':
                    return passwordObjectVector.at(mid).getTitle();
                    break;
                case 'u':
                    return passwordObjectVector.at(mid).getUsername();
                    break;
                case 'p':
                    return passwordObjectVector.at(mid).getPassword();
                    break;
                case 'd':
                    return passwordObjectVector.at(mid).getDateAdded();
                    break;
                case 'w':
                    return passwordObjectVector.at(mid).getWebsite();
                    break;
                case 'n':
                    return passwordObjectVector.at(mid).getNotes();
                    break;
                //Default case returns the ID
                default:
                    return passwordObjectVector.at(mid).getId();
                    break;
            }
        }
    }
    //Compiler warning against control flow issues, base case returns a blank string
    return "";
}

//Simple function that returns the database's size
int Database::databaseSize(){
    return passwordObjectVector.size();
}

//Private helper function for the mergeSort algorithm
void Database::merge(int i, int j, int k, bool uuidMode){
    //If we want to sort by title
    if (!uuidMode){
        int mergedSize = k - i + 1;
        int mergePos = 0;
        int leftPos = 0;
        int rightPos = 0;
        std::vector<Password> mergedPasswords(mergedSize);

        leftPos = i;
        rightPos = j + 1;

        std::string lowerTitleLeft;
        std::string lowerTitleRight;

        while (leftPos <= j && rightPos <= k){
            lowerTitleLeft = passwordObjectVector.at(leftPos).getTitle();
            std::transform(lowerTitleLeft.begin(), lowerTitleLeft.end(), lowerTitleLeft.begin(), ::tolower);
            lowerTitleRight = passwordObjectVector.at(rightPos).getTitle();
            std::transform(lowerTitleRight.begin(), lowerTitleRight.end(), lowerTitleRight.begin(), ::tolower);
            if (lowerTitleLeft <= lowerTitleRight){
                mergedPasswords.at(mergePos) = passwordObjectVector.at(leftPos);
                ++leftPos;
            }
            else{
                mergedPasswords.at(mergePos) = passwordObjectVector.at(rightPos);
                ++rightPos;
            }
            ++mergePos;
        }

        while(leftPos <= j){
            mergedPasswords.at(mergePos) = passwordObjectVector.at(leftPos);
            ++leftPos;
            ++mergePos;
        }

        while(rightPos <= k){
            mergedPasswords.at(mergePos) = passwordObjectVector.at(rightPos);
            ++rightPos;
            ++mergePos;
        }

        for (mergePos = 0; mergePos < mergedSize; ++mergePos){
            passwordObjectVector.at(i + mergePos) = mergedPasswords.at(mergePos);
        }
    }
    //If we want to sort by uuid
    else if (uuidMode){
        int mergedSize = k - i + 1;
        int mergePos = 0;
        int leftPos = 0;
        int rightPos = 0;
        std::vector<Password> mergedPasswords(mergedSize);

        leftPos = i;
        rightPos = j + 1;

        while (leftPos <= j && rightPos <= k){
            if (passwordObjectVector.at(leftPos).getId() <= passwordObjectVector.at(rightPos).getId()){
                mergedPasswords.at(mergePos) = passwordObjectVector.at(leftPos);
                ++leftPos;
            }
            else{
                mergedPasswords.at(mergePos) = passwordObjectVector.at(rightPos);
                ++rightPos;
            }
            ++mergePos;
        }

        while(leftPos <= j){
            mergedPasswords.at(mergePos) = passwordObjectVector.at(leftPos);
            ++leftPos;
            ++mergePos;
        }

        while(rightPos <= k){
            mergedPasswords.at(mergePos) = passwordObjectVector.at(rightPos);
            ++rightPos;
            ++mergePos;
        }

        for (mergePos = 0; mergePos < mergedSize; ++mergePos){
            passwordObjectVector.at(i + mergePos) = mergedPasswords.at(mergePos);
        }

    }
}

//For the database class, i've implemented a merge sort algorithm that sorts all passwords by title OR uuid
void Database::mergeSort(int i, int k, bool uuidMode){
    int j = 0;

    if (i < k){
        j = (i + k) / 2;
        mergeSort(i, j, uuidMode);
        mergeSort(j + 1, k, uuidMode);
        merge(i, j, k, uuidMode);
    }
}

//Boolean to determine if the password is incorrect
bool Database::getIsIncorrectPassword() const{return incorrectPassword;}
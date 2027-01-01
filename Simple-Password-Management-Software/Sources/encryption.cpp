#include "../Headers/encryption.h"
#include <iostream>

//When an old database is opened, constructor sets the derived key to the old key from database using its masterPassword.
//When a new database is opened, we set only new encryption keys / salt/ iv with not encrypted data
Encryption::Encryption(std::string masterPassword, std::string encryptedBinary){
    //New database
    if (encryptedBinary == ""){
        //Resize all vectors for proper use.
        salt.resize(saltSize);
        iv.resize(ivSize);
        derivedKey.resize(derivedKeySize);
        oldSalt.resize(oldSaltSize);
        oldIv.resize(oldIvSize);
        oldDerivedKey.resize(oldDerivedKeySize);

        //Generate a random salt and iv for encrypting
        CryptoPP::AutoSeededRandomPool prng;
        prng.GenerateBlock(iv.data(), ivSize);
        prng.GenerateBlock(salt.data(), saltSize);

        //Now we can generate our AES256 key
        if (!Encryption::setDerivedKey(masterPassword, salt.data(), saltSize, derivedKey.data(), derivedKeySize)){
            std::cerr << "Argon2 key derivation failed!" << std::endl;
        }
    }
    //Old Database
    else{
        salt.resize(saltSize);
        iv.resize(ivSize);
        derivedKey.resize(derivedKeySize);
        oldSalt.resize(oldSaltSize);
        oldIv.resize(oldIvSize);
        oldDerivedKey.resize(oldDerivedKeySize);

        //We need to re-read in the salt and IV embedded in the encryptedBinary
        //Order = salt + iv + data
        std::memcpy(oldSalt.data(), encryptedBinary.data(), oldSaltSize);
        std::memcpy(oldIv.data(), encryptedBinary.data() + oldSaltSize, oldIvSize);
        oldEncryptedDatabase.resize(encryptedBinary.size() - oldSaltSize - oldIvSize);
        std::memcpy(oldEncryptedDatabase.data(), encryptedBinary.data() + oldSaltSize + oldIvSize, encryptedBinary.size() - oldIvSize - oldSaltSize);
        
        //We're going to have to derive the OLD key from the binary file (file will still be encrypted with a new IV + salt when program saves to file again)
        if (!Encryption::setDerivedKey(masterPassword, oldSalt.data(), oldSaltSize, oldDerivedKey.data(), oldDerivedKeySize)){
            std::cerr << "Argon2 key derivation failed!" << std::endl;
        }

        CryptoPP::AutoSeededRandomPool prng;
        prng.GenerateBlock(iv.data(), ivSize);
        prng.GenerateBlock(salt.data(), saltSize);

        if (!Encryption::setDerivedKey(masterPassword, salt.data(), saltSize, derivedKey.data(), derivedKeySize)){
            std::cerr << "Argon2 key derivation failed!" << std::endl;
        }
    }
}

//Derives a key and puts the result in outputKey, it returns a boolean value to assert whether the key was created successfully.
bool Encryption::setDerivedKey(std::string masterPassword, unsigned char* salt, size_t saltLen, unsigned char* outputKey, size_t keyLen){
    uint32_t timeCost = 3;
    uint32_t memoryCost = 1 << 16;
    uint32_t parallelism = 1;

    int result = argon2id_hash_raw(timeCost, memoryCost, parallelism, masterPassword.data(), masterPassword.size(), salt, saltLen, outputKey, keyLen);
    return result == ARGON2_OK;
}

//Encrypts the serialized json string and returns it
std::string Encryption::encryptDatabase(std::string serializedData){
    encryptedBinary.clear();
    newEncryptedDatabase.clear();
    encryptor.SetKeyWithIV(derivedKey.data(), derivedKeySize, iv.data(), ivSize);
    CryptoPP::StringSource(serializedData, true, new CryptoPP::AuthenticatedEncryptionFilter(encryptor, new CryptoPP::StringSink(newEncryptedDatabase)));
    //Order = salt + iv + data
    encryptedBinary.append(reinterpret_cast<char*>(salt.data()), saltSize);
    encryptedBinary.append(reinterpret_cast<char*>(iv.data()), ivSize);
    encryptedBinary.append(newEncryptedDatabase);
    return encryptedBinary;
}

//Decrypts the serialized json string and returns it. In case of an error during decryption (incorrect master password provided, etc.) return a blank string.
std::string Encryption::decryptDatabase(){
    try{
        decryptor.SetKeyWithIV(oldDerivedKey.data(), oldDerivedKeySize, oldIv.data(), oldIvSize);
        CryptoPP::StringSource(oldEncryptedDatabase.data(), oldEncryptedDatabase.size(), true, new CryptoPP::AuthenticatedDecryptionFilter(decryptor, new CryptoPP::StringSink(serializedData)));
        return serializedData;
    }
    catch (const CryptoPP::Exception& e){\
        return "";
    }
}
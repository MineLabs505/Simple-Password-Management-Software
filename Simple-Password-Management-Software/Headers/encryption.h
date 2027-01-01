#ifndef ENCRYPTION_H
#define ENCRYPTION_H

#include <string>
#include <vector>
#include <argon2.h>
#include <iostream>
#include <cryptopp/osrng.h>
#include <cryptopp/aes.h>
#include <cryptopp/gcm.h>

class Encryption{
    private:
    const int ivSize = 12;
    std::vector<CryptoPP::byte> iv;
    size_t saltSize = 16;
    std::vector<unsigned char> salt;
    const size_t derivedKeySize = 32;
    std::vector<unsigned char> derivedKey;
    const int oldIvSize = 12;
    std::vector<CryptoPP::byte> oldIv;
    size_t oldSaltSize = 16;
    std::vector<unsigned char> oldSalt;
    const size_t oldDerivedKeySize = 32;
    std::vector<unsigned char> oldDerivedKey;
    std::vector<unsigned char> oldEncryptedDatabase;
    std::string newEncryptedDatabase;
    std::string encryptedBinary;
    std::string serializedData;
    CryptoPP::GCM<CryptoPP::AES>::Encryption encryptor;
    CryptoPP::GCM<CryptoPP::AES>::Decryption decryptor;
    bool setDerivedKey(std::string masterPassword, unsigned char* salt, size_t saltLen, unsigned char* outputKey, size_t keyLen);
    public:
    Encryption(std::string masterPassword, std::string encryptedBinary);
    std::string encryptDatabase(std::string serializedData);
    std::string decryptDatabase();
};
#endif
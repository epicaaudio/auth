#include <string>
#include <cstdlib>
#include "./XOR.h"
#include "../epicalib/Logger.h"

std::string XOR::encrypt(std::string stringToEncrypt) {
    EpicaLib::Logger::debug("encrypting with key: " + std::string(XOR_KEY));
    for (int i = 0; i < stringToEncrypt.size(); i++) {
        for (int j = 0; j < std::string(XOR_KEY).size(); j++) {
            stringToEncrypt[i] = static_cast<char>(static_cast<int>(stringToEncrypt[i]) ^ static_cast<int>(std::string(XOR_KEY)[j]));
        }
    }

    return stringToEncrypt;
}

std::string XOR::decrypt(char* dataToDecrypt, size_t size) {
    EpicaLib::Logger::debug("decrypting with key: " + std::string(XOR_KEY));
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < std::string(XOR_KEY).size(); j++) {
            dataToDecrypt[i] = static_cast<char>(
                static_cast<int>(dataToDecrypt[i]) ^ static_cast<int>(std::string(XOR_KEY)[j]));
        }
    }

    return std::string(dataToDecrypt);
}

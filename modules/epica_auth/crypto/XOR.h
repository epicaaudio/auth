#pragma once

#include <string>
#include <cstddef>

class XOR {
    public:
        std::string encrypt(std::string stringToEncrypt);
        std::string decrypt(char* dataToDecrypt, size_t size);
};

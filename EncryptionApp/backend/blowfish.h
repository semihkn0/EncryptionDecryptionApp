#pragma once
#include <cstdint>
#include <vector>

class Blowfish {
public:
    Blowfish(const unsigned char* key, int keyLen);
    void EncryptBlock(uint32_t* left, uint32_t* right);
    void DecryptBlock(uint32_t* left, uint32_t* right);

private:
    uint32_t P[18];
    uint32_t S[4][256];

    uint32_t F(uint32_t x);
    void SetKey(const unsigned char* key, int keyLen);
};

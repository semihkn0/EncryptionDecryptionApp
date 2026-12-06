#ifndef DES_H
#define DES_H

#include <cstdint>

// DES blok şifresi (FIPS 46-3): 64 bit blok, 56 bit etkin anahtar, 16 turlu Feistel ağı.
// Tek başına DES artık güvenli sayılmaz; burada 3DES'in yapı taşı olarak kullanılır.
class Des
{
public:
    // key: 8 bayt (her baytın en düşük biti parite bitidir, DES onu yok sayar)
    explicit Des(const unsigned char key[8]);

    uint64_t EncryptBlock(uint64_t block) const;
    uint64_t DecryptBlock(uint64_t block) const;

private:
    uint64_t Crypt(uint64_t block, bool decrypt) const;

    uint64_t m_subkeys[16]; // tur anahtarları, her biri 48 bit
};

// 3DES / TDEA, EDE düzeni (NIST SP 800-67): 24 baytlık anahtar = K1 | K2 | K3
//   şifreleme: C = E_K3( D_K2( E_K1(P) ) )
//   çözme:     P = D_K1( E_K2( D_K3(C) ) )
// Ortadaki adımın "çözme" olması geriye uyum içindir: K1 = K2 = K3 ise sonuç tek DES'e eşit olur.
class TripleDes
{
public:
    explicit TripleDes(const unsigned char key[24]);

    // block: 8 bayt, yerinde şifrelenir/çözülür
    void EncryptBlock(unsigned char block[8]) const;
    void DecryptBlock(unsigned char block[8]) const;

private:
    Des m_k1;
    Des m_k2;
    Des m_k3;
};

#endif // DES_H

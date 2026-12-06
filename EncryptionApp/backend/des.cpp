#include "des.h"

// Tablolar FIPS 46-3'ten alınmıştır. Bit numaraları standarttaki gibi 1'den başlar
// ve en soldaki (en anlamlı) bit 1 numaralıdır.
namespace {

// Başlangıç permütasyonu (IP)
const uint8_t kIP[64] = {
    58, 50, 42, 34, 26, 18, 10, 2,
    60, 52, 44, 36, 28, 20, 12, 4,
    62, 54, 46, 38, 30, 22, 14, 6,
    64, 56, 48, 40, 32, 24, 16, 8,
    57, 49, 41, 33, 25, 17,  9, 1,
    59, 51, 43, 35, 27, 19, 11, 3,
    61, 53, 45, 37, 29, 21, 13, 5,
    63, 55, 47, 39, 31, 23, 15, 7,
};

// Son permütasyon (IP'nin tersi)
const uint8_t kFP[64] = {
    40, 8, 48, 16, 56, 24, 64, 32,
    39, 7, 47, 15, 55, 23, 63, 31,
    38, 6, 46, 14, 54, 22, 62, 30,
    37, 5, 45, 13, 53, 21, 61, 29,
    36, 4, 44, 12, 52, 20, 60, 28,
    35, 3, 43, 11, 51, 19, 59, 27,
    34, 2, 42, 10, 50, 18, 58, 26,
    33, 1, 41,  9, 49, 17, 57, 25,
};

// Genişletme (E): 32 bitlik yarım blok -> 48 bit
const uint8_t kE[48] = {
    32,  1,  2,  3,  4,  5,
     4,  5,  6,  7,  8,  9,
     8,  9, 10, 11, 12, 13,
    12, 13, 14, 15, 16, 17,
    16, 17, 18, 19, 20, 21,
    20, 21, 22, 23, 24, 25,
    24, 25, 26, 27, 28, 29,
    28, 29, 30, 31, 32,  1,
};

// S-kutularından sonraki permütasyon (P)
const uint8_t kP[32] = {
    16,  7, 20, 21, 29, 12, 28, 17,
     1, 15, 23, 26,  5, 18, 31, 10,
     2,  8, 24, 14, 32, 27,  3,  9,
    19, 13, 30,  6, 22, 11,  4, 25,
};

// Anahtar seçimi 1 (PC-1): 64 bit anahtar -> 56 bit (parite bitleri atılır)
const uint8_t kPC1[56] = {
    57, 49, 41, 33, 25, 17,  9,
     1, 58, 50, 42, 34, 26, 18,
    10,  2, 59, 51, 43, 35, 27,
    19, 11,  3, 60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15,
     7, 62, 54, 46, 38, 30, 22,
    14,  6, 61, 53, 45, 37, 29,
    21, 13,  5, 28, 20, 12,  4,
};

// Anahtar seçimi 2 (PC-2): 56 bit -> 48 bitlik tur anahtarı
const uint8_t kPC2[48] = {
    14, 17, 11, 24,  1,  5,
     3, 28, 15,  6, 21, 10,
    23, 19, 12,  4, 26,  8,
    16,  7, 27, 20, 13,  2,
    41, 52, 31, 37, 47, 55,
    30, 40, 51, 45, 33, 48,
    44, 49, 39, 56, 34, 53,
    46, 42, 50, 36, 29, 32,
};

// Her turda C ve D yarılarının kaç bit sola döndürüleceği
const uint8_t kShifts[16] = {1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1};

// S-kutuları: 6 bit girdi -> 4 bit çıktı. DES'in doğrusal olmayan tek parçası.
// Satır = girdinin ilk ve son biti, sütun = ortadaki 4 bit.
const uint8_t kS[8][64] = {
    {14,  4, 13,  1,  2, 15, 11,  8,  3, 10,  6, 12,  5,  9,  0,  7,
      0, 15,  7,  4, 14,  2, 13,  1, 10,  6, 12, 11,  9,  5,  3,  8,
      4,  1, 14,  8, 13,  6,  2, 11, 15, 12,  9,  7,  3, 10,  5,  0,
     15, 12,  8,  2,  4,  9,  1,  7,  5, 11,  3, 14, 10,  0,  6, 13},
    {15,  1,  8, 14,  6, 11,  3,  4,  9,  7,  2, 13, 12,  0,  5, 10,
      3, 13,  4,  7, 15,  2,  8, 14, 12,  0,  1, 10,  6,  9, 11,  5,
      0, 14,  7, 11, 10,  4, 13,  1,  5,  8, 12,  6,  9,  3,  2, 15,
     13,  8, 10,  1,  3, 15,  4,  2, 11,  6,  7, 12,  0,  5, 14,  9},
    {10,  0,  9, 14,  6,  3, 15,  5,  1, 13, 12,  7, 11,  4,  2,  8,
     13,  7,  0,  9,  3,  4,  6, 10,  2,  8,  5, 14, 12, 11, 15,  1,
     13,  6,  4,  9,  8, 15,  3,  0, 11,  1,  2, 12,  5, 10, 14,  7,
      1, 10, 13,  0,  6,  9,  8,  7,  4, 15, 14,  3, 11,  5,  2, 12},
    { 7, 13, 14,  3,  0,  6,  9, 10,  1,  2,  8,  5, 11, 12,  4, 15,
     13,  8, 11,  5,  6, 15,  0,  3,  4,  7,  2, 12,  1, 10, 14,  9,
     10,  6,  9,  0, 12, 11,  7, 13, 15,  1,  3, 14,  5,  2,  8,  4,
      3, 15,  0,  6, 10,  1, 13,  8,  9,  4,  5, 11, 12,  7,  2, 14},
    { 2, 12,  4,  1,  7, 10, 11,  6,  8,  5,  3, 15, 13,  0, 14,  9,
     14, 11,  2, 12,  4,  7, 13,  1,  5,  0, 15, 10,  3,  9,  8,  6,
      4,  2,  1, 11, 10, 13,  7,  8, 15,  9, 12,  5,  6,  3,  0, 14,
     11,  8, 12,  7,  1, 14,  2, 13,  6, 15,  0,  9, 10,  4,  5,  3},
    {12,  1, 10, 15,  9,  2,  6,  8,  0, 13,  3,  4, 14,  7,  5, 11,
     10, 15,  4,  2,  7, 12,  9,  5,  6,  1, 13, 14,  0, 11,  3,  8,
      9, 14, 15,  5,  2,  8, 12,  3,  7,  0,  4, 10,  1, 13, 11,  6,
      4,  3,  2, 12,  9,  5, 15, 10, 11, 14,  1,  7,  6,  0,  8, 13},
    { 4, 11,  2, 14, 15,  0,  8, 13,  3, 12,  9,  7,  5, 10,  6,  1,
     13,  0, 11,  7,  4,  9,  1, 10, 14,  3,  5, 12,  2, 15,  8,  6,
      1,  4, 11, 13, 12,  3,  7, 14, 10, 15,  6,  8,  0,  5,  9,  2,
      6, 11, 13,  8,  1,  4, 10,  7,  9,  5,  0, 15, 14,  2,  3, 12},
    {13,  2,  8,  4,  6, 15, 11,  1, 10,  9,  3, 14,  5,  0, 12,  7,
      1, 15, 13,  8, 10,  3,  7,  4, 12,  5,  6, 11,  0, 14,  9,  2,
      7, 11,  4,  1,  9, 12, 14,  2,  0,  6, 10, 13, 15,  3,  5,  8,
      2,  1, 14,  7,  4, 10,  8, 13, 15, 12,  9,  0,  3,  5,  6, 11},
};

// Genel permütasyon: inBits bitlik girdiden tablonun gösterdiği bitleri sırayla seçer.
// Tablodaki n değeri "girdinin soldan n'inci biti" demektir.
uint64_t permute(uint64_t in, int inBits, const uint8_t *table, int outBits)
{
    uint64_t out = 0;
    for (int i = 0; i < outBits; ++i)
        out = (out << 1) | ((in >> (inBits - table[i])) & 1);
    return out;
}

// 28 bitlik yarıyı sola döndürür (anahtar planında kullanılır)
uint32_t rotate28(uint32_t half, int n)
{
    return ((half << n) | (half >> (28 - n))) & 0x0FFFFFFF;
}

// --- Hızlandırma ---
// permute() her bit için bir döngü adımı harcar; dosya şifrelerken bu çok yavaştır.
// Permütasyon her bit için bağımsız olduğundan, girdiyi baytlara bölüp her baytın
// 256 olası değerinin sonucunu önceden hesaplayabiliriz. Sonra permütasyon = 8 tablo
// okuması + OR. Tablolar yukarıdaki FIPS tablolarından açılışta üretilir; sonuç aynıdır.
template <int InBits>
struct FastPermutation
{
    uint64_t lut[InBits / 8][256];

    FastPermutation(const uint8_t *table, int outBits)
    {
        for (int b = 0; b < InBits / 8; ++b)
            for (int v = 0; v < 256; ++v)
                lut[b][v] = permute(uint64_t(v) << (InBits - 8 * (b + 1)), InBits, table, outBits);
    }

    uint64_t operator()(uint64_t in) const
    {
        uint64_t out = 0;
        for (int b = 0; b < InBits / 8; ++b)
            out |= lut[b][(in >> (InBits - 8 * (b + 1))) & 0xFF];
        return out;
    }
};

struct DesTables
{
    FastPermutation<64> ip{kIP, 64};
    FastPermutation<64> fp{kFP, 64};
    FastPermutation<32> e{kE, 48};
    // S-kutusu + P birleşik: sp[i][6 bit girdi] = P permütasyonundan geçmiş 4 bitlik çıktı
    uint32_t sp[8][64];

    DesTables()
    {
        for (int i = 0; i < 8; ++i) {
            for (int six = 0; six < 64; ++six) {
                const int row = ((six & 0x20) >> 4) | (six & 0x01);
                const int col = (six >> 1) & 0x0F;
                const uint64_t sOut = uint64_t(kS[i][row * 16 + col]) << (28 - 4 * i);
                sp[i][six] = static_cast<uint32_t>(permute(sOut, 32, kP, 32));
            }
        }
    }
};

const DesTables &tables()
{
    static const DesTables t; // ilk kullanımda bir kez üretilir (thread-safe)
    return t;
}

// Feistel fonksiyonu f(R, K): genişlet (E) -> anahtarla XOR -> S-kutuları -> P
uint32_t feistel(const DesTables &t, uint32_t right, uint64_t subkey)
{
    const uint64_t x = t.e(right) ^ subkey;

    // 48 biti 6'şar bitlik 8 parçaya böl; her parça kendi S-kutusuna girer.
    // Satır = parçanın ilk ve son biti, sütun = ortadaki 4 bit (sp tablosunun içinde).
    uint32_t out = 0;
    for (int i = 0; i < 8; ++i)
        out |= t.sp[i][(x >> (42 - 6 * i)) & 0x3F];
    return out;
}

uint64_t load64(const unsigned char *p)
{
    uint64_t v = 0;
    for (int i = 0; i < 8; ++i)
        v = (v << 8) | p[i];
    return v;
}

void store64(uint64_t v, unsigned char *p)
{
    for (int i = 7; i >= 0; --i) {
        p[i] = static_cast<unsigned char>(v & 0xFF);
        v >>= 8;
    }
}

} // namespace

Des::Des(const unsigned char key[8])
{
    // Anahtar planı: PC-1 ile 56 bit seç, C ve D yarılarına böl,
    // her turda döndür ve PC-2 ile 48 bitlik tur anahtarını çıkar.
    const uint64_t cd = permute(load64(key), 64, kPC1, 56);
    uint32_t c = static_cast<uint32_t>(cd >> 28) & 0x0FFFFFFF;
    uint32_t d = static_cast<uint32_t>(cd) & 0x0FFFFFFF;

    for (int round = 0; round < 16; ++round) {
        c = rotate28(c, kShifts[round]);
        d = rotate28(d, kShifts[round]);
        m_subkeys[round] = permute((static_cast<uint64_t>(c) << 28) | d, 56, kPC2, 48);
    }
}

uint64_t Des::Crypt(uint64_t block, bool decrypt) const
{
    const DesTables &t = tables();
    const uint64_t ip = t.ip(block);
    uint32_t left = static_cast<uint32_t>(ip >> 32);
    uint32_t right = static_cast<uint32_t>(ip);

    // 16 Feistel turu. Çözme, aynı işlemin tur anahtarlarını ters sırayla kullanmasıdır.
    for (int round = 0; round < 16; ++round) {
        const uint64_t k = m_subkeys[decrypt ? 15 - round : round];
        const uint32_t next = left ^ feistel(t, right, k);
        left = right;
        right = next;
    }

    // Son turdan sonra yarılar yer değiştirmez: R16 | L16
    const uint64_t preOutput = (static_cast<uint64_t>(right) << 32) | left;
    return t.fp(preOutput);
}

uint64_t Des::EncryptBlock(uint64_t block) const
{
    return Crypt(block, false);
}

uint64_t Des::DecryptBlock(uint64_t block) const
{
    return Crypt(block, true);
}

TripleDes::TripleDes(const unsigned char key[24])
    : m_k1(key)
    , m_k2(key + 8)
    , m_k3(key + 16)
{
}

void TripleDes::EncryptBlock(unsigned char block[8]) const
{
    const uint64_t c = m_k3.EncryptBlock(m_k2.DecryptBlock(m_k1.EncryptBlock(load64(block))));
    store64(c, block);
}

void TripleDes::DecryptBlock(unsigned char block[8]) const
{
    const uint64_t p = m_k1.DecryptBlock(m_k2.EncryptBlock(m_k3.DecryptBlock(load64(block))));
    store64(p, block);
}

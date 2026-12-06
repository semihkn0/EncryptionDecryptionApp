# 🔐 EncryptionDecryptionApp

A desktop application for encrypting and decrypting **any file** (text, images, PDFs, archives…) with a password, using **AES-128**, **Blowfish** or **3DES**. Built with **C++17, Qt 6 and QML**.

## Features
- Choose the algorithm (**AES**, **Blowfish** or **3DES**) and enter a **password** (at least 8 characters; **Show/Hide** button)
- Add files of **any type** with the file picker (multi-select) or by drag & drop
- `report.pdf` is encrypted to `report.pdf.enc`; decrypting it restores `report.pdf`, so the original file type comes back
- When decrypting, the algorithm is **read from the file**, so the user does not have to remember it
- A **wrong password** or a **modified file** is always detected (HMAC), and no output file is written
- Encryption runs in a **background thread** with a **progress bar**, so the window does not freeze on large files. Files are processed in 1 MB chunks, so they are never loaded into memory at once.
- Two lists, **Decrypted Files** and **Encrypted Files**. They are **kept between runs** (path and algorithm only; **passwords are never written to disk**). For a file from an earlier session, the password typed in the password field is used.
- Passwords are **masked** in the list (`••••`); click to show or hide them
- **Output folder:** by default, results are written **next to the original file**. Use **Change** to pick a folder (remembered between runs) and **Reset** to go back to the default. **Open Output Folder** opens it.
- Existing files are never overwritten (`report (1).pdf`, …), and an interrupted operation never leaves a half-written file (`QSaveFile`)

## How it works

### From password to keys
The password is not used as the key directly. For every file a random 16-byte **salt** is generated, and **PBKDF2-HMAC-SHA256** (200 000 iterations) derives the keys from the password and the salt:

```
PBKDF2(password, salt, 200000) → [ cipher key | 32-byte HMAC key ]
```

| | AES | Blowfish | 3DES |
|---|---|---|---|
| Block size | 128 bit | 64 bit | 64 bit |
| Cipher key | 128 bit | 128 bit | 192 bit (K1 \| K2 \| K3) |
| Mode | CBC, random IV | CBC, random IV | CBC, random IV |
| Padding | PKCS#7 | PKCS#7 | PKCS#7 |

Because the salt and IV are random, encrypting the same file twice with the same password gives two different outputs.

**CBC mode:** every plaintext block is XORed with the previous ciphertext block before it is encrypted (the first one with the IV). Identical plaintext blocks therefore produce different ciphertext blocks, unlike ECB, which leaks patterns.

**3DES** (Triple DES, EDE) runs DES three times with three 8-byte keys: `C = E_K3(D_K2(E_K1(P)))`. Decryption reverses it: `P = D_K1(E_K2(D_K3(C)))`.

### `.enc` file format
| Offset | Size | Content |
|---|---|---|
| 0 | 4 | magic `ENCA` |
| 4 | 1 | version (1) |
| 5 | 1 | algorithm (1 = AES, 2 = Blowfish, 3 = 3DES) |
| 6 | 4 | PBKDF2 iterations (big-endian) |
| 10 | 16 | salt |
| 26 | 16 or 8 | IV (one block) |
| … | n | ciphertext (CBC + PKCS#7) |
| end − 32 | 32 | HMAC-SHA256 tag over everything before it |

This is **encrypt-then-MAC**: when decrypting, the tag is checked first. If it does not match (wrong password or a modified file), nothing is decrypted.

## Security notes (known limitations)
This is a learning project about block ciphers and Qt/QML. Its design follows standard practice (KDF + salt, CBC + random IV, encrypt-then-MAC), but the cipher implementations have not been audited, so it is **not** meant to protect real secrets.
- Blowfish and 3DES have a 64-bit block. They are legacy algorithms; AES is preferred. NIST disallowed 3DES for encryption after 2023 (SP 800-131A). They are included for learning purposes.
- A modern design would use an AEAD mode such as AES-GCM, and a memory-hard KDF such as Argon2 instead of PBKDF2.
- The password is kept in memory for files added in the current session, so they can be processed with one click.

## Tests
All three algorithms were checked against **OpenSSL**:
- the derived key equals `openssl kdf … PBKDF2`
- the ciphertext decrypts with `openssl enc -d -aes-128-cbc` / `-bf-cbc` / `-des-ede3-cbc`
- the tag equals `openssl dgst -sha256 -mac HMAC`

DES/3DES were also checked against the standard DES and NIST 3DES test vectors. Other tests cover wrong passwords, modified files, empty files, 32 MB files, list persistence, and checking that passwords never reach the settings store.

Speed (32 MB file, encryption, including key derivation): AES ≈ 1.1 s, Blowfish ≈ 1.3 s, 3DES ≈ 2.9 s.

## Project structure
```
EncryptionApp/
├── backend/
│   ├── encryption.*      # QML bridge: background thread, progress, output folder
│   ├── cryptofile.*      # .enc format, PBKDF2, CBC, HMAC, streaming file I/O
│   ├── blockcipher.*     # common interface for AES / Blowfish / 3DES
│   ├── des.*             # DES block cipher and 3DES (EDE)
│   ├── blowfish.*        # Blowfish block cipher
│   ├── AES.hpp           # AES block cipher (third-party, see Credits)
│   └── filemodel.*       # list model, saved with QSettings (+ Encrypted/DecryptedModel)
├── frontend/             # TopRow (algorithm, password, list switch), FileRow, BottomRow (drop zone)
├── alerts/               # AlertSuccess, AlertError, AlertDelete
├── image/                # icons
└── Main.qml              # window, progress overlay
deploy.ps1                # builds a standalone Windows package into dist\
```

## Build
Requirements: Qt ≥ 6.8 (Quick, Concurrent), CMake ≥ 3.16, a C++17 compiler (tested with MinGW-w64 / MSYS2 UCRT64, Qt 6.10).

> **Note:** keep the project in a path **without non-ASCII characters** (e.g. not under `Masaüstü`). Qt's QML import scanner fails to configure the project otherwise.

**Qt Creator:** open `EncryptionApp/CMakeLists.txt`, select a Qt 6 kit, then build and run.

**Command line:**
```bash
cd EncryptionApp
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/appEncryptionApp
```

The AES implementation is selected with `-DAES_IMPL=aesni|portable|neon` (default: `aesni`, which needs a CPU with AES-NI).

## Standalone Windows package
```powershell
powershell -ExecutionPolicy Bypass -File .\deploy.ps1
```
This builds a Release version and writes `dist\EncryptionApp\` (~125 MB). The folder contains the program, the Qt libraries, the QML modules and the MinGW runtime. Copy the whole folder to another computer and run `appEncryptionApp.exe`; Qt does not need to be installed there. It needs a CPU with AES-NI (any x86-64 CPU from roughly 2011 onwards).

## Credits
- AES block cipher: [mrdcvlsc/AES](https://github.com/mrdcvlsc/AES), a header-only C++ implementation. See the upstream repository for its license.
- Blowfish: implementation of Bruce Schneier's 1993 Blowfish specification. It was verified against the standard Blowfish test vectors and OpenSSL's `bf-cbc`.
- DES / 3DES: written for this project from FIPS 46-3 (DES) and NIST SP 800-67 (TDEA). Verified against the standard test vectors and OpenSSL's `des-ede3-cbc`.
- PBKDF2: written for this project from RFC 8018 on top of Qt's `QMessageAuthenticationCode`. Verified against the RFC test vectors and OpenSSL.

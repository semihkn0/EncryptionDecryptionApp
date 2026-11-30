# 🔐 EncryptionDecryptionApp

A desktop application that encrypts and decrypts files with the **AES** algorithm, built with **C++, Qt 6 and QML**.

## Features
- Select and list files
- Encrypt / decrypt files with AES
- Encrypted and decrypted files are shown in separate lists

## Tech Stack
C++ · Qt 6.9 · QML · CMake

## Project Structure
- `EncryptionApp/backend/`: AES implementation, encryption logic and file models
- `EncryptionApp/frontend/`: QML UI components (TopRow, FileRow, BottomRow)
- `EncryptionApp/Main.qml`: Main window

## Build
Open `EncryptionApp/CMakeLists.txt` in Qt Creator, select a Qt 6 kit, then build and run.

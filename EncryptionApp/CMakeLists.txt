cmake_minimum_required(VERSION 3.16)

project(EncryptionApp VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Core Gui Concurrent)

qt_standard_project_setup(REQUIRES 6.8)

set(AES_IMPL "aesni" CACHE STRING "Choose an AES Implementation")
set_property(CACHE AES_IMPL PROPERTY STRINGS auto portable aesni neon)

qt_add_executable(appEncryptionApp
    main.cpp
)

qt_add_qml_module(appEncryptionApp
    URI EncryptionApp
    VERSION 1.0
    QML_FILES
        Main.qml
        frontend/TopRow.qml
        frontend/FileRow.qml
        frontend/BottomRow.qml
        alerts/AlertDelete.qml
        alerts/AlertSuccess.qml
        alerts/AlertError.qml
    SOURCES
        backend/AES.hpp
        backend/blowfish.h backend/blowfish.cpp
        backend/des.h backend/des.cpp
        backend/blockcipher.h backend/blockcipher.cpp
        backend/cryptofile.h backend/cryptofile.cpp
        backend/encryption.h backend/encryption.cpp
        backend/filemodel.h backend/filemodel.cpp
        backend/encryptedmodel.h
        backend/decryptedmodel.h
        backend/fileitem.h
)

# Simgeler: QML'de qrc:/image/image/<ad>.png yolundan erisilir.
# (images.qrc'yi qt_add_qml_module'un RESOURCES kismina vermek resimleri kaydetmiyordu.)
qt_add_resources(appEncryptionApp "images"
    PREFIX "/image"
    FILES
        image/cross.png
        image/crosstop.png
        image/error.png
        image/fileicon.png
        image/greenCheckMark.png
        image/upload.png
        image/yellowWarning.png
)

# Include directories for AES.hpp
target_include_directories(appEncryptionApp PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/backend
)

# Configure AES implementation
if("${AES_IMPL}" STREQUAL "aesni")
    target_compile_definitions(appEncryptionApp PUBLIC USE_INTEL_AESNI)
    if(MSVC)
        target_compile_options(appEncryptionApp PRIVATE /arch:SSE2)
    else()
        target_compile_options(appEncryptionApp PRIVATE -maes)
    endif()
elseif("${AES_IMPL}" STREQUAL "neon")
    target_compile_definitions(appEncryptionApp PUBLIC USE_NEON_AES)
    target_compile_options(appEncryptionApp PRIVATE -march=armv8-a+crypto)
elseif("${AES_IMPL}" STREQUAL "portable")
    target_compile_definitions(appEncryptionApp PUBLIC USE_CXX_AES)
endif()


# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appEncryptionApp PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appEncryptionApp
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appEncryptionApp PRIVATE
    Qt6::Quick
    Qt6::Core
    Qt6::Gui
    Qt6::Concurrent
)

include(GNUInstallDirs)
install(TARGETS appEncryptionApp
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

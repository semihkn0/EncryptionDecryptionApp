# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\appEncryptionApp_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\appEncryptionApp_autogen.dir\\ParseCache.txt"
  "appEncryptionApp_autogen"
  )
endif()

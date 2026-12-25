#C++ Configuration
cmake_minimum_required(VERSION 3.16)
project("ML-Password-Manager" VERSION 1.0 LANGUAGES CXX)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#Required by Qt6
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

#Source Files
set(SOURCES
    "Sources/main.cpp"
    "Sources/password.cpp"
    "Sources/encryption.cpp"
    "Sources/database.cpp"
    "Sources/gui.cpp"
    "Sources/guiDialog.cpp"
    "Sources/guiStartup.cpp"
)

#Header Files
set(HEADERS
    "Headers/password.h"
    "Headers/encryption.h"
    "Headers/database.h"
    "Headers/gui.h"
    "Headers/guiDialog.h"
    "Headers/guiStartup.h"
)

#Our Executable
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
add_executable(${PROJECT_NAME} WIN32 ${SOURCES} ${HEADERS})

#LIBRARIES USED

#Qt6
find_package(Qt6 CONFIG REQUIRED COMPONENTS Widgets Core)
target_link_libraries("ML-Password-Manager" PRIVATE Qt6::Widgets Qt6::Core)

#Crypto++
find_package(cryptopp CONFIG REQUIRED)
target_link_libraries("ML-Password-Manager" PRIVATE cryptopp::cryptopp)

#Argon2
find_package(unofficial-argon2 CONFIG REQUIRED)
target_link_libraries("ML-Password-Manager" PRIVATE unofficial::argon2::libargon2)

#Boost (UUID) 
find_package(Boost CONFIG REQUIRED COMPONENTS uuid)
target_link_libraries("ML-Password-Manager" PRIVATE Boost::uuid)

#nlohmann/json
find_package(nlohmann_json CONFIG REQUIRED)
target_link_libraries("ML-Password-Manager" PRIVATE nlohmann_json::nlohmann_json)

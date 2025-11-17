cmake_minimum_required(VERSION 4.0)
project(Kalki_Sensors)

set(CMAKE_CXX_STANDARD 20)

add_executable(Kalki_Sensors main.cpp
        cmake-build-debug/SHT20.cpp
        cmake-build-debug/U26-COMPASS-HMC5883l.cpp
        cmake-build-debug/gy_bm_me_pm280.cpp
        cmake-build-debug/AI_MPU_6050.cpp
        cmake-build-debug/MPU_6050.cpp)

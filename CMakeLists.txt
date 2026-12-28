cmake_minimum_required(VERSION 3.10)
project(DigitRecognitionMlp CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(mlpnetwork
        main.cpp
        Matrix.cpp
        Activation.cpp
        Dense.cpp
        MlpNetwork.cpp)

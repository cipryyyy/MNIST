cmake_minimum_required(VERSION 4.0)
project(NN)

set(CMAKE_CXX_STANDARD 20)

add_executable(NN main.cpp
        utils/NeuralNetwork.h
        utils/Dataset.h
)

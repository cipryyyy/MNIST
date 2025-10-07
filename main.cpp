#include <iostream>
#include <chrono>
#include <vector>
#include <string>
#include "utils/NeuralNetwork.h"
#include "utils/Dataset.h"
using namespace std;

int main() {
    //Loading databases
    cout << "Reading the training dataset..." << endl;
    const Dataset trainingData("../mnist_handwritten_train.json");
    cout << "Reading the test dataset..." << endl;
    const Dataset testData("../mnist_handwritten_test.json");

}
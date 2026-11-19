#include <iostream>
#include <fstream>
#include <cstdio>
#include <filesystem>
#include <cstdlib>
#include <sstream>
#include <vector>
#include <tuple>
#include <map>
#include <algorithm>
#include <random>
#include <curl/curl.h>
#include <functional>


// filesystem
std::string BASE_PATH = "c:/users/aphtw/";
std::string PROJECT_PATH = "c:/users/aphtw/desktop/testing/";

//database
std::vector<Node> projectDataBase;

//training data
std::vector<std::string> trainingDataVector;

//tuning
int RUNS = 1000;
int MOVES = 1000;

double EPSILON = 0;
double GAMMA = 0;
float ALPHA = 0;

class Node {
    public: 
        std::string word;
        std::unordered_map<std::string, double> words_value;

        Node(std::string w) {
            word = w;
        }
};

int NodeIndex(std::string word) {
    for(int i = 0; i < projectDataBase.size(); i++) {
        if(projectDataBase[i].word == word) {
            return i;
        }
    }
    return -1;
}

// vector with states (words) and best options (number)

int main() {
    srand(time(0));
    // std::random_device rd;
    // std::mt19937 gen(rd());

    // std::uniform_real_distribution<double> dist(0.1, 1.0);

    std::filesystem::current_path(BASE_PATH);

    std::ifstream dataBase(PROJECT_PATH + "dataBase.txt");

    if(!dataBase.is_open()) {
        std::cout << "no file found, creating new" << std::endl;
        
        std::ofstream newFile(PROJECT_PATH + "dataBase.txt");
 
        newFile.close();
        return -1;
    }

        // pulling from training data
    std::ifstream trainingData(PROJECT_PATH + "trainingData.txt");
    std::string trainingDataLine = "";
    while(std::getline(trainingData, trainingDataLine)) {
        trainingDataVector.push_back(trainingDataLine);
    }
    
    // reading and inserting to projectDataBase =======================

    std::string dataBaseLine;
    std::string part;

    int lineIndex = 0;
    // splits to each line
    while( std::getline(dataBase, dataBaseLine)) {

        std::cout << dataBaseLine; // outputs whole line

        std::stringstream cut(dataBaseLine);
        std::vector<std::string> parts;
        int insideLineIndex = 0;
        // cuts to individual nodes
        while (std::getline(cut, part, ' ')) {
            // 
            if(insideLineIndex == 0) {
                Node newNode(part);
                // psuhing to the database
                projectDataBase.push_back(newNode);
            }
            else {
                std::string firstString = part.substr(0, part.find('_'));
                int secondDouble = std::stod(part.substr(part.find('_') + 1));
                // database lineIndex 
                projectDataBase[lineIndex].words_value[firstString] = secondDouble;
            }
            insideLineIndex++;
        }
        lineIndex++;
    }

    // training ====================================

    for(int runs = 0; runs < RUNS; runs++){
        std::string sentence = trainingDataVector[rand() % trainingDataVector.size()];

        std::vector<std::string> partsSentence;
        int sentenceIndex = 0;

        // temp
        std::stringstream cut(sentence);
        std::string temp = "";

        while(std::getline(cut, temp, ' ')) {
            partsSentence.push_back(temp);
        }

        std::string currentWord = sentence;

        for(int i = 0; i < MOVES; i++) {

            //word pointer and dummy
            Node* wordptr = nullptr;

            Node idk(currentWord);

            if(NodeIndex(currentWord) == -1) {
                projectDataBase.push_back(idk);
                wordptr = &projectDataBase[NodeIndex(currentWord)];
            }
            else {
                wordptr = &projectDataBase[NodeIndex(currentWord)];
            }



            // epsilon

            if(rand() % 10 / 10 < EPSILON) {
            }
            else {

            }

        }
    }

    std::cout << "";
}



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
#include <cmath>

class Node {
    public: 
        std::string word;
        std::unordered_map<std::string, double> words_value;

        Node(std::string w) {
            word = w;
        }
};


// filesystem
std::string BASE_PATH = "c:/users/aphtw/";
std::string PROJECT_PATH = "c:/users/aphtw/desktop/testing/";

//database
std::vector<Node> projectDataBase;

//training data
std::vector<std::string> trainingDataVector;
std::vector<std::string> trainingDataWordsVector;

//training 


//tuning
int RUNS = 1000;
int MOVES = 1000;

double epsilon = 1;
double MIN_EPSILON = 0.1;
double GAMMA = 0;
float ALPHA = 0;

double POS_INF = std::numeric_limits<double>::infinity();


// gets node index based on word
int NodeIndex(std::string word) {
    for(int i = 0; i < projectDataBase.size(); i++) {
        if(projectDataBase[i].word == word) {
            return i;
        }
    }
    return -1;
}

// finds random word from training data
std::string RandomWord() {
    return trainingDataWordsVector[rand() % trainingDataWordsVector.size()];
}

auto NodeKeyValue(Node node, int targetIndex) {
    int index = 0;
    for(auto keyValue : node.words_value) {
        if(index == targetIndex) {
            return keyValue;
        }
    }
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

        // adds words in
        std::stringstream ss(trainingDataLine);
        std::string part = "";
        while(std::getline(ss, part, ' ')) {
            //
            if(std::find(trainingDataWordsVector.begin(), trainingDataWordsVector.end(), part) == trainingDataWordsVector.end()) {
                trainingDataWordsVector.push_back(part);
            }
        } 

        // prints line in 
        trainingDataVector.push_back(trainingDataLine);
    }
    
    // reading and inserting to projectDataBase =======================
    /*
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
    }*/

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


            std::string potentialWord = "";
            // epsilon & action
            //
            if(wordptr->words_value.size() > 0) {
                if(rand() % 10 / 10 < epsilon) {
                    // use random 
                    // random word
                    wordptr->words_value[rand() % wordptr->words_value.size()]; 
                    potentialWord = NodeKeyValue(*wordptr, rand() % wordptr->words_value.size()).first;

                }
                else {
                    // highest number
                    std::string biggestWord = "";
                    double value = POS_INF;
                    for(auto keyValue : wordptr->words_value) {
                        if(keyValue.second > value) {
                            biggestWord = keyValue.first;
                            value = keyValue.second;
                            
                        }
                    }

                    potentialWord = biggestWord;
                }
            }
            else {
                wordptr->words_value[RandomWord()] = 1; 
            }

            
            //

            //
            epsilon = max(MIN_EPSILON, epsilon * 0.99999);
        }
    }

    std::string input;
    std::cout << "Finished";
    while(true) {
        std::cin >> input;
    }
}



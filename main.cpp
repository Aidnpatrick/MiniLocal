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
#include <unordered_map>
#include <limits>
#include <ctime>
#include <string>

class Node {
    public: 
        std::string word;
        std::unordered_map<std::string, double> words_value;

        Node(std::string w) {
            word = w;
        }
};


// filesystem
// std::string BASE_PATH = "c:/users/aphtw/";
 std::string BASE_PATH = "/home/aiden/";
// std::string PROJECT_PATH = "c:/users/aphtw/desktop/testing/";
std::string PROJECT_PATH = "/home/aiden/Reinforcement-Learning/";

//database
std::vector<Node> projectDataBase;

//training data
std::vector<std::string> trainingDataVector;
std::vector<std::string> trainingDataWordsVector;

//training 


//tuning
int RUNS = 10;
int MOVES = 10;

// exploration rate
double epsilon = 1;
double MIN_EPSILON = 0.1;

// future reward value
double GAMMA = 0.8;

// how much new info override old
float ALPHA = 0.1;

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

Node StringNode(std::string word) {
    for(int i = 0; i < projectDataBase.size(); i++) {
        if(projectDataBase[i].word == word) {
            return projectDataBase[i];
        }
    }
    return Node("");
}

// finds random word from training data
std::string RandomWord() {
    return trainingDataWordsVector[rand() % trainingDataWordsVector.size()];
}

std::pair<std::string, double> NodeKeyValue(const Node& node, int targetIndex) {
    int index = 0;
    for(auto keyValue : node.words_value) {
        if(index == targetIndex) {
            return keyValue;
        }
        index++;
    }
    return std::pair<std::string, double>{"", 0.0};
}

std::tuple<std::string, double> MaxWordValue(const Node& node) {
    std::string biggestWord = "";
    double value = -POS_INF;
    for(auto keyValue : node.words_value) {
        if(keyValue.second > value) {
            biggestWord = keyValue.first;
            value = keyValue.second;
        }
    }
    if(value  == -POS_INF) value = 0;
    return {biggestWord, value};
}

std::string GenerateResponse(std::string input) {

    std::vector<std::string> parts;
    std::string response;

    //split
    std::stringstream ss(input);
    std::string temp = "";
    while(std::getline(ss, temp, ' ')) {
        parts.push_back(temp);
    }

    std::string lastWord = parts[parts.size() -1];
    if(NodeIndex(lastWord) == -1) {
        return "No Response";
    }
    Node currentNode(lastWord);
    response += currentNode.word;
    
    while(true) {
        if(currentNode.words_value.size() == 0) {
            return response;
        }
        auto [bestWord, bestValue] = MaxWordValue(currentNode);
        currentNode = projectDataBase[NodeIndex(bestWord)];
        response += " " + currentNode.word;
    }

}



// vector with states (words) and best options (number)

int main() {
    srand(time(0));
    std::cout << "yo";
    // std::random_device rd;
    // std::mt19937 gen(rd());

    // std::uniform_real_distribution<double> dist(0.1, 1.0);

    std::filesystem::current_path(BASE_PATH);

    // std::ifstream dataBase_read(PROJECT_PATH + "dataBase.txt");

    std::fstream dataBase_read("/home/aiden/MiniLocal/dataBase.txt");
    // std::ofstream dataBase_write(PROJECT_PATH + "dataBase.txt", std::ios::app);

    if(!dataBase_read.is_open()) {
        std::cout << "no file found, creating new" << std::endl;
        
        std::ofstream newFile(PROJECT_PATH + "dataBase.txt");
 
        newFile.close();
        return -1;
    }

        // pulling from training data
    // std::ifstream trainingData(PROJECT_PATH + "trainingData.txt");
    std::ifstream trainingData("/home/aiden/MiniLocal/trainingData.txt");

    
    std::string trainingDataLine = "";
    while(std::getline(trainingData, trainingDataLine)) {

        // adds words in
        // std::stringstream ss(trainingDataLine);
        // std::string part = "";
        // while(std::getline(ss, part, ' ')) {
        //     //
        //     if(std::find(trainingDataWordsVector.begin(), trainingDataWordsVector.end(), part) == trainingDataWordsVector.end()) {
        //         trainingDataWordsVector.push_back(part);
        //     }
        // }

        
        int index = 0;
        std::string currentBuild = "";
        std::string puncuation = ",.:/()_;[]|`~!? ";

        while(index < trainingDataLine.length()) { 
            if(puncuation.find(trainingDataLine[index]) != std::string::npos) { // contains
                if(std::find(trainingDataWordsVector.begin(), trainingDataWordsVector.end(), currentBuild) == trainingDataWordsVector.end()) { 
                    trainingDataWordsVector.push_back(currentBuild);
                }
                currentBuild="";
            }
            else {
                currentBuild += trainingDataLine[index];
            }
            index++;
        }
        
        // prints line in 
        trainingDataVector.push_back(trainingDataLine);
    }

    if(trainingDataVector.empty() || trainingDataWordsVector.empty()) {
    std::cout << "Training data is empty!" << std::endl;
    return 1;
}
    
    // reading and inserting to projectDataBase =======================
    
    // std::string dataBaseLine;
    // std::string part;

    // int lineIndex = 0;

    // // splits to each line
    // while( std::getline(dataBase_read, dataBaseLine)) {

    //     std::cout << dataBaseLine; // outputs whole line

    //     std::stringstream cut(dataBaseLine);
    //     std::vector<std::string> parts;
    //     int insideLineIndex = 0;
    //     // cuts to individual nodes
    //     while (std::getline(cut, part, ' ')) {
    //         if (part.empty()) continue;
    //         // 
    //         if(insideLineIndex == 0) {
    //             Node newNode(part);
    //             // psuhing to the database
    //             projectDataBase.push_back(newNode);
    //         }
    //         else {
    //             if(part.find('_') == std::string::npos) {
    //                 insideLineIndex++;
    //                  continue;
    //             }
    //             std::string firstString = part.substr(0, part.find('_'));

    //             double secondDouble = std::stod(part.substr(part.find('_') + 1));
    //             // database lineIndex 
    //             projectDataBase[lineIndex].words_value[firstString] = secondDouble;
    //         }
    //         insideLineIndex++;
    //     }
    //     lineIndex++;
    // }

    // training ====================================

    for(int runs = 0; runs < RUNS; runs++){
        std::string sentence = trainingDataVector[rand() % trainingDataVector.size()];

        std::vector<std::string> partsSentence;
        int sentenceIndex = 0;

        // temp
        
        std::stringstream cut(sentence);
        std::string temp = "";

        while(std::getline(cut, temp, ' ')) {
            //
            // if(std::find(projectDataBase.begin(), projectDataBase.end(), ) == projectDataBase.end()) {
            if(NodeIndex(temp) == -1) {
                Node tempNode(temp);
                projectDataBase.push_back(tempNode);
            }
            // cuts up the sentence
            partsSentence.push_back(temp);
        }
        if(partsSentence.empty(
        )) {
            continue;
        }
        // the curretnword on
        std::string currentWord = partsSentence[sentenceIndex];

        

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
                if((double)rand() / RAND_MAX < epsilon) {
                    // use random 
                    // random word
                    //wordptr->words_value[rand() % wordptr->words_value.size()]; 
                    potentialWord = NodeKeyValue(*wordptr, rand() % wordptr->words_value.size()).first;

                }
                else {
                    // highest number
                    auto [a, b] = MaxWordValue(*wordptr);
                    potentialWord = a;
                }
            }
            else {
                std::string randomWord = RandomWord();
                wordptr->words_value[randomWord] = 0;
                potentialWord = randomWord;
            }
            
            double reward = 0;


            // if at end
            if(sentenceIndex + 1 >= partsSentence.size()) {
                reward = 10;
            }
            // if potential word = 
            else if(potentialWord != partsSentence[sentenceIndex + 1]) {
                reward -= 0.1;
            }
            else if(potentialWord == partsSentence[sentenceIndex + 1]) {
                reward += 1;
            }

                        // advances to the next word

            Node* nextWordptr = nullptr;
            if(sentenceIndex +1 < partsSentence.size())
            nextWordptr = &projectDataBase[NodeIndex(partsSentence[sentenceIndex +1])];

            // aidens

            // nextWordptr = &projectDataBase[NodeIndex(partsSentence[sentenceIndex])];
            // if(sentenceIndex + 1 >= partsSentence.size() && NodeIndex(partsSentence[sentenceIndex +1]) != -1) {
            // }
            
                
            // if not at end
            if(sentenceIndex + 1 < partsSentence.size()) {


                auto [bestNextWord, bestNextValue] = MaxWordValue(*nextWordptr);
                auto [bestWord, bestValue] = MaxWordValue(*wordptr);
                //double nextValue = projectDataBase[NodeIndex(wordptr->word)].words_value[bestWord];
                
                double oldValue = wordptr->words_value[potentialWord];
    
                wordptr->words_value[potentialWord] = oldValue + ALPHA * (reward + GAMMA * bestNextValue - oldValue);
                

            }
            // if made it
            else {

                auto [bestWord, bestValue] = MaxWordValue(*wordptr);
                
                double oldValue = wordptr->words_value[potentialWord];
                //double nextValue = projectDataBase[NodeIndex(wordptr->word)].words_value[bestWord];
                wordptr->words_value[potentialWord] = oldValue + ALPHA * (reward - 0);
                break;
            }
            // // nextNode
            sentenceIndex++;
                        currentWord = partsSentence[sentenceIndex];

            // decreases exploration rate
            epsilon = std::max(MIN_EPSILON, epsilon * 0.999995);
        }
        std::cout << "finished sentence.";
    }

    std::string input;
    std::cout << "Finished";

    // std::ofstream dataBase_write(PROJECT_PATH + "dataBase.txt");
    std::ofstream dataBase_write("/home/aiden/MiniLocal/dataBase.txt");
    if(!dataBase_write.is_open()) {
        std::cout << "Cannot open...";
        return -1;
    }
    
    // export words==========================
    for(Node node : projectDataBase) {
        std::string currentLine = node.word + " ";
        for(auto keyValue : node.words_value) {
            currentLine += keyValue.first + "_" + std::to_string(keyValue.second) + " ";
        }
        dataBase_write << currentLine + "\n";
    }

    dataBase_write.close();

    //===================================

    while(input != "quit") {
        
        std::cin >> input;
        if(input == "output") {
            for(Node node : projectDataBase) {
                // word
                std::cout << node.word << " ";

                // connected word and value
                for(auto keyValue : node.words_value) {
                    std::cout << keyValue.first << " " << keyValue.second;
                }
                std::cout << std::endl;
            }
        }
        else if(input == "quit") return 0;
        else {
            std::cout << GenerateResponse(input) << std::endl;
        }
        
    }
}
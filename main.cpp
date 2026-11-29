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
#include <cctype>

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
std::unordered_map<std::string, int> nodeIndexLookup;

//training data
std::vector<std::string> trainingDataVector;
std::vector<std::string> trainingDataWordsVector;

//training 


//tuning
int RUNS =100000;
//int MOVES = 1200;

// exploration rate
double epsilon = 1;
double MIN_EPSILON = 0.1;

// future reward value
double GAMMA = 0.8;

// how much new info override old
float ALPHA = 0.1;

double POS_INF = std::numeric_limits<double>::infinity();

std::string TRAININGDATA_NAME = "trainingDataHistory";  


// gets node index based on word
// int NodeIndex(std::string word) {
//     for(int i = 0; i < projectDataBase.size(); i++) {
//         if(projectDataBase[i].word == word) {
//             return i;
//         }
//     }
//     return -1;
// }

int NodeIndex(std::string word) {
    auto it = nodeIndexLookup.find(word);

    if(it != nodeIndexLookup.end()) {
        return it->second;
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

bool ContainsWord(const Node& node, std::string targetWord) {
    for(auto keyValue : node.words_value) {
        if(keyValue.first == targetWord)
            return true;
    }
    return false;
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
    std::string lastWord;
    if(parts.size() == 0) {
        return "No Response";
    }
    if(parts.size() < 2) {
        return "enter two words";
    }


    // triagram
    std::vector<std::string> contexts;
    for(int i = 1; i < parts.size(); i++) {
        contexts.push_back(parts[i-1] + " " + parts[i]);
    }

    lastWord = contexts.back();

    int lastIndex = NodeIndex(lastWord);

    if(lastIndex == -1) {
        return "No Response";
    }

    Node currentNode = projectDataBase[lastIndex];
    response += currentNode.word;
    
    for(int i = 0; i < 100; i++) {
        if(currentNode.words_value.size() == 0) {
            std::cout << "No more in words_value" << std::endl;
            return response;
        }
        // best option
        auto [bestWord, bestValue] = MaxWordValue(currentNode);

        //curretnnode split
        size_t space = currentNode.word.find(' ');

        std::string firstWord = currentNode.word.substr(0, space);
        std::string secondWord = currentNode.word.substr(space + 1);

        std::string nextContext = secondWord + " " + bestWord;
        // best option in index form
        int bestIndex = NodeIndex(nextContext);

        if(bestIndex == -1) {
            std::cout << "Best option doesnt exist: " << bestWord << std::endl;
            return response += " " + bestWord;
        }
        currentNode = projectDataBase[bestIndex];

        // nextnode split
        space = currentNode.word.find(' ');

        response += " " + currentNode.word.substr(space + 1);
    }

    return response;

}



// vector with states (words) and best options (number)

int main() {
    srand(time(0));
    std::cout << "yo";

    std::cout << std::filesystem::current_path();
    BASE_PATH = std::filesystem::current_path().string();
    
    std::fstream dataBase_read(BASE_PATH + "/dataBase.txt");

    if(!dataBase_read.is_open()) {
        std::cout << "no file found, creating new" << std::endl;
        
        std::ofstream newFile(PROJECT_PATH + "dataBase.txt");
 
        newFile.close();
        return -1;
    }

    
    // compiling trainingdata to vectors ===============================================

    std::ifstream trainingData(BASE_PATH + "/" + TRAININGDATA_NAME + ".txt");

    
    std::string trainingDataLine = "";
    while(std::getline(trainingData, trainingDataLine)) {

        int index = 0;
        std::string currentBuild = "";
        
        std::string punctuation = "-,.:/()_;[]|`~!?\"'";
        
        std::string mainCurrentBuild = "";
        int counter = 1;

        while(index < trainingDataLine.length()) { 
            char c = trainingDataLine[index];

            if(std::isspace(static_cast<unsigned char>(c))) {
                if(!currentBuild.empty()) {
                    std::transform(currentBuild.begin(), currentBuild.end(), currentBuild.begin(), ::tolower);
                    if(std::find(trainingDataWordsVector.begin(), trainingDataWordsVector.end(), currentBuild) == trainingDataWordsVector.end()) {
                        trainingDataWordsVector.push_back(currentBuild);

                        // experimental
                        // if(counter % 2 == 0) {
                        //     projectDataBase.push_back(mainCurrentBuild);
                        //     mainCurrentBuild = "";
                        // }
                        // else {
                        //     mainCurrentBuild += " " + currentBuild;
                        // }
                    }
                }
                currentBuild="";
            }
            else if(punctuation.find(trainingDataLine[index]) != std::string::npos) { // contains
                
                if(!currentBuild.empty()) {
                    std::transform(currentBuild.begin(), currentBuild.end(), currentBuild.begin(), ::tolower);

                    if(std::find(trainingDataWordsVector.begin(), trainingDataWordsVector.end(), currentBuild) == trainingDataWordsVector.end()) {
                        trainingDataWordsVector.push_back(currentBuild);
                    }
                }
                currentBuild="";
                
                std::string punctuationToken(1, c);
                if(std::find(trainingDataWordsVector.begin(), trainingDataWordsVector.end(), punctuationToken) == trainingDataWordsVector.end()) {
                    trainingDataWordsVector.push_back(punctuationToken);
                }
            }
            else {
                currentBuild += trainingDataLine[index];
            }
            index++;
        }

        std::transform(currentBuild.begin(), currentBuild.end(), currentBuild.begin(), ::tolower);
        if (!currentBuild.empty()) {
            if (std::find(trainingDataWordsVector.begin(), trainingDataWordsVector.end(), currentBuild) == trainingDataWordsVector.end()) {
                    trainingDataWordsVector.push_back(currentBuild);
            }
        }
        
        // prints line in 
        std::transform(trainingDataLine.begin(), trainingDataLine.end(), trainingDataLine.begin(), ::tolower);

        // std::erase_if(trainingDataLine, [](unsigned char c) {
        //     return std::ispunct(c);
        // });
        trainingDataVector.push_back(trainingDataLine);
    }


    if(trainingDataVector.empty() || trainingDataWordsVector.empty()) {
        std::cout << "Training data is empty!" << std::endl;
        return 1;
    }

    //=========================================================
    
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
        int sentenceIndex = 1;

        // temp
        
        std::stringstream cut(sentence);
        std::string temp = "";

        std::vector<std::string> potentialNodes;

        std::string punctuation = ",.:/()_;[]|`~!?\"'";
        std::string currentBuild = "";
        int index = 0;

        // experimental
        std::string mainCurrentBuild = "";
        int counter = 1;

        while(index < sentence.length()) { 
            char c = sentence[index];
            int currentIndex = NodeIndex(currentBuild);

            if(std::isspace(static_cast<unsigned char>(c))) {
                if(!currentBuild.empty()) {
                    std::transform(currentBuild.begin(), currentBuild.end(), currentBuild.begin(), ::tolower);
                    if(currentIndex == -1) {
                        //projectDataBase.push_back(Node(currentBuild));
                    }
                    partsSentence.push_back(currentBuild);
                }
                currentBuild="";
            }
            else if(punctuation.find(sentence[index]) != std::string::npos) { // contains
                
                if(!currentBuild.empty()) {
                    std::transform(currentBuild.begin(), currentBuild.end(), currentBuild.begin(), ::tolower);

                    if(currentIndex == -1) {
                        //projectDataBase.push_back(Node(currentBuild));
                    }
                    partsSentence.push_back(currentBuild);
                }
                currentBuild="";
                
                std::string punctuationToken(1, c);
                if(NodeIndex(punctuationToken) == -1) {
                    //projectDataBase.push_back(Node(punctuationToken));
                }
                partsSentence.push_back(punctuationToken);
            }
            else {
                currentBuild += sentence[index];
            }
            index++;
            // counter++;
        }

        // the rest
        if(!currentBuild.empty()) {
            std::transform(currentBuild.begin(), currentBuild.end(),
                currentBuild.begin(), [](unsigned char c) {
                    return std::tolower(c);
                });

            if(NodeIndex(currentBuild) == -1) {
                //projectDataBase.push_back(Node(currentBuild));
            }

            partsSentence.push_back(currentBuild);
        }

        if(partsSentence.empty()) continue;
        if(partsSentence.size() < 2) continue;

        // for(std::string part : partsSentence) {
        //     Node currentstuff = projectDataBase[NodeIndex(part)];
        //     std::cout << currentstuff.word << " [";
        //     for(auto as : currentstuff.words_value) {
        //         std::cout << as.first << " " << as.second << " ";
        //     }
        //     std::cout << "] ";
        // }
        // std::cout << std::endl;


        // triagram
        for(int i = 1; i < partsSentence.size(); i++) {
            std::string stuff = partsSentence[i-1] + " " + partsSentence[i];
            if(NodeIndex(stuff) == -1) {
                nodeIndexLookup[stuff] = projectDataBase.size();
                projectDataBase.push_back(Node(stuff));
            }
        }

        // the curretnword on 
        std::string currentWord = partsSentence[sentenceIndex - 1] + " " + partsSentence[sentenceIndex];

        

        for(int i = 1; i < partsSentence.size(); i++) {

            //word pointer and dummy
            Node* wordptr = nullptr;

            Node idk(currentWord);

            int currentWordIndex = NodeIndex(currentWord);

            if(currentWordIndex == -1) {
                nodeIndexLookup[currentWord] = projectDataBase.size();
                projectDataBase.push_back(idk);
                wordptr = &projectDataBase[currentWordIndex];
            }
            else {
                wordptr = &projectDataBase[currentWordIndex];
            }

            std::string potentialWord = "";
            std::string potentialContext = "";
            // epsilon & action
            //
            if(wordptr->words_value.size() > 0) {
                if((double)rand() / RAND_MAX < epsilon) {
                    // use random 
                    potentialWord = NodeKeyValue(*wordptr, rand() % wordptr->words_value.size()).first;                    
                }
                else {
                    // highest number
                    auto [a, b] = MaxWordValue(*wordptr);
                    potentialWord = a;
                }
            }
            else {
                // cannot be the same word
                //TODO
                std::string randomWord;
                do {randomWord = RandomWord();}
                while(randomWord == currentWord);

                wordptr->words_value[randomWord] = 0;
                
                potentialWord = randomWord;
            }

            potentialContext = partsSentence[sentenceIndex] + " " + potentialWord;

            double reward = 0;


            // if at end
            if(sentenceIndex + 1 >= partsSentence.size()) {
                //reward = 1;
            }
            // if potential word = 
            else if(potentialWord != partsSentence[sentenceIndex + 1]) {
                reward -= 0.25;
                //experimental
                wordptr->words_value[partsSentence[sentenceIndex + 1]] = 0.00;
            }
            else if(potentialWord == partsSentence[sentenceIndex + 1]) {
                reward += 1;
            }

            // advances to the next word

            // Node* nextWordptr = nullptr;
            // if(sentenceIndex +1 < partsSentence.size())
            // nextWordptr = &projectDataBase[NodeIndex(partsSentence[sentenceIndex +1])];

            // aidens
            
                
            // if not at end
            if(sentenceIndex + 1 < partsSentence.size()) {

                int nextIndex = NodeIndex(potentialContext);
                double bestNextValue = 0;

                if(nextIndex != -1) {
                    auto [bestNextWord, bv] = MaxWordValue(projectDataBase[nextIndex]);
                    bestNextValue = bv;
                }
                auto [bestWord, bestValue] = MaxWordValue(*wordptr);

                
                double oldValue = wordptr->words_value[potentialWord];
    
                wordptr->words_value[potentialWord] = oldValue + ALPHA * (reward + GAMMA * bestNextValue - oldValue);
                

            }
            // if made it
            else {

                auto [bestWord, bestValue] = MaxWordValue(*wordptr);
                
                double oldValue = wordptr->words_value[potentialWord];
                wordptr->words_value[potentialWord] = oldValue + ALPHA * (reward - oldValue);
                break;
            }
            // // nextNode
            sentenceIndex++;
            currentWord = partsSentence[sentenceIndex - 1] + " " + partsSentence[sentenceIndex];

            // decreases exploration rate
            epsilon = std::max(MIN_EPSILON, epsilon * 0.99993);
            //std::cout << epsilon << std::endl;
        }
    }

    std::string input;
    std::cout << "Finished";

    std::ofstream dataBase_write(BASE_PATH + "/dataBase.txt");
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

    // input output

    while(input != "quit") {
        std::getline(std::cin, input);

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
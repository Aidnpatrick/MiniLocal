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

//65530

/*
Your current system             	                        Trigram neural network

Stores word relationships in Node objects	                Learns numerical weights
Uses rewards and punishments	                            Uses cross-entropy loss
Selects words using learned values	                        Predicts a probability distribution
Requires manually designed update rules	                    Learns weights through backpropagation


*/

// 1. Receive user input.
// 2. Tokenize the input.
// 3. Retrieve the last two word IDs.
// 4. Pass them into the neural network.
// 5. Calculate the output probabilities.
// 6. Select the next word.
// 7. Append that word to the response.
// 8. Shift the context window.
// 9. Repeat.

class Node {
    public:
        int num1;
        int num2;
        int targetNum;

        Node(int n1, int n2, int tN) {
            num1 = n1;
            num2 = n2;
            targetNum = tN;
        }
};


std::unordered_map<std::string, int> idLibrary;
std::unordered_map<int, std::vector<double>> idVectors;
std::vector<Node> nodes;

std::vector<std::string> dataBase_sentences;



int RUNS = 100;

double ALPHA = 0.001;
int VECTOR_SIZE = 8;
int HIDDEN_LAYER_SIZE = 16;

std::vector<std::vector<std::string>> weights;


int nodeIndex(int t_num1, int t_num2, int t_targetNum) {
    int i = 0;
    for(Node n : nodes) {
        if(t_num1 == n.num1 && t_num2 == n.num2 && t_targetNum == n.targetNum)
            return 0;
        i++;
    }
    return -1;
}

int main() {
    std::ofstream dataBase_write("dataBase");

    std::ifstream trainingData_read("trainingDataGTA");

    std::string tempLine = "";

    // traverse through file
    // make nodes, word to id connnection, ids to vectors
    while(std::getline(trainingData_read, tempLine)) {
        std::vector<int> ids;
        // transerve inside line
        std::string currentWord = "";
        for(char letter : tempLine) {
            if(letter == ' ') {

                // if doesnt have currentword as id
                if(idLibrary.count(currentWord) == 0) {
                    idLibrary[currentWord] = idLibrary.size();

                    idVectors[idLibrary.size() - 1] = {};
                    for(int i = 0; i < VECTOR_SIZE; i++) {
                        idVectors[idLibrary.size() - 1].push_back(0);
                    }
                }
                ids.push_back(idLibrary[currentWord]);
                currentWord = "";
                continue;
            }
            // is punctuation
            else if(std::ispunct(static_cast<unsigned char>(letter))) {
                // the word
                if(idLibrary.count(currentWord) == 0) {
                    idLibrary[currentWord] = idLibrary.size();
                    
                    idVectors[idLibrary.size() - 1] = {};
                    for(int i = 0; i < VECTOR_SIZE; i++) {
                        idVectors[idLibrary.size() - 1].push_back(0);
                    }
                }
                ids.push_back(idLibrary[currentWord]);
                
                // puncutation
                if(idLibrary.count(std::to_string(letter)) == 0) {
                    idLibrary[std::to_string(letter)] = idLibrary.size();
                }
                ids.push_back(idLibrary[std::to_string(letter)]);
                
                currentWord = "";
            }
            // if regular letter
            else {
                currentWord += letter;
            }
        }
        // last of the words
        if(currentWord != "") {
            if(idLibrary.count(currentWord) == 0) {
                idLibrary[currentWord] = idLibrary.size();
                
                idVectors[idLibrary.size() - 1] = {};
                    for(int i = 0; i < VECTOR_SIZE; i++) {
                        idVectors[idLibrary.size() - 1].push_back(0);
                    }
            }
            ids.push_back(idLibrary[currentWord]);
        }

        
        // put as states
        for(int i = 2; i < ids.size(); i++) {
            int id_1 = ids[i-2];
            int id_2 = ids[i-1];
            int id_targetNum = ids[i];
            // if node doesnt exists
            if(nodeIndex(id_1, id_2, id_targetNum) == -1) {
                nodes.push_back(Node(id_1, id_2, id_targetNum));
            }
        }
    } 

    // training
    for(int i = 0; i < RUNS; i++) {
        std::string sentence = dataBase_sentences[rand() % dataBase_sentences.size()];

        std::vector<std::string> words;
        std::vector<int> idSentence;
        
        // split into words
        std::stringstream ss(sentence);
        std::string temp;
        while(std::getline(ss, temp, ' ')) {
            words.push_back(temp);
            idSentence.push_back(idLibrary[temp]); 
        }
        
        // starting traversal
        for(int i = 0; i < idSentence.size() - 2; i++) {

            int id_1 = idSentence[i]; // current word
            int id_2 = idSentence[i+1]; // next word
            int id_t = idSentence[i+2]; // the target

            std::vector<double> vector_1 = idVectors[id_1];
            std::vector<double> vector_2 = idVectors[id_2];
            std::vector<double> vector_t = idVectors[id_t];

            

            // run through nurual network
            for(int layer = 0; layer < HIDDEN_LAYER_SIZE; layer++) {
                

                for(int weight = 0; weight < VECTOR_SIZE; weight++) {
                    
                }
            }
            
            // cross-entropy


            // backpropgation
        }
    }
    


}
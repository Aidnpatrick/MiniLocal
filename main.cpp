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

class Neuron {
    public:
        int index;
        std::vector<double> weights;
        double bias = 0;
        double inputWeight;

        Neuron(int i) {
            index = i;
        }
};



std::unordered_map<std::string, int> idLibrary; 
std::unordered_map<int, std::vector<double>> idVectors;

std::vector<Node> nodes;

// all of the database sentences
std::vector<std::string> dataBase_sentences;

int RUNS = 100;

double ALPHA = 0.001;
int VECTOR_SIZE = 4; // size of the 

int INPUT_SIZE = VECTOR_SIZE * 2; // input size, traigram add up both inputs


int LAYER_NEURONS[] = {64, 32 , 16, 100000}; // the number of nueron inside each of the layer

int HIDDEN_LAYER_SIZE = sizeof(LAYER_NEURONS) / sizeof(LAYER_NEURONS[0]); // number of layers

std::vector<std::vector<Neuron>> weights;


int nodeIndex(int t_num1, int t_num2, int t_targetNum) {
    int i = 0;
    for(Node n : nodes) {
        if(t_num1 == n.num1 && t_num2 == n.num2 && t_targetNum == n.targetNum)
            return i;
        i++;
    }
    return -1;
}

double genNum() {
    return  ((double)rand() / RAND_MAX) * 0.2 - 0.1;
}

std::vector<double> softmax(std::vector<double> values) {
    std::vector<double> result;

    double maxValue = *std::max_element(values.begin(), values.end());
    double total = 0;

    for(double x : values) {
        total += std::exp(x - maxValue);
    }

    for(double x : values) {
        result.push_back(std::exp(x - maxValue) / total);
    }

    return result;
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
                        idVectors[idLibrary.size() - 1].push_back(genNum());
                    }
                }
                ids.push_back(idLibrary[currentWord]);
                currentWord = "";
                continue;
            }
            // is punctuation
            else if(std::ispunct(static_cast<unsigned char>(letter))) {
                // the word
                if(currentWord != "") {
                    if(idLibrary.count(currentWord) == 0) {
                        idLibrary[currentWord] = idLibrary.size();
                        
                        idVectors[idLibrary.size() - 1] = {};
                        for(int i = 0; i < VECTOR_SIZE; i++) {
                            idVectors[idLibrary.size() - 1].push_back(genNum());
                        }
                    }
                    ids.push_back(idLibrary[currentWord]);
                }
                
                // puncutation
                std::string punctuation(1, letter);

                if(idLibrary.count(punctuation) == 0) {
                    int newID = idLibrary.size();
                    idLibrary[punctuation] = newID;

                    idVectors[newID] = {};
                    for(int i = 0; i < VECTOR_SIZE; i++) {
                        idVectors[newID].push_back(genNum());
                    }
                }

                ids.push_back(idLibrary[punctuation]);
                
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
                        idVectors[idLibrary.size() - 1].push_back(genNum());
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

        dataBase_sentences.push_back(tempLine);
    } 
    // =============================================
    LAYER_NEURONS[HIDDEN_LAYER_SIZE - 1] = idVectors.size();

    //===============================================
    // asd: making neural network


    int weightsNumber = INPUT_SIZE; // before layers
    // asd: NEEDS FIX

    // each layer
    for(int i = 0; i < HIDDEN_LAYER_SIZE; i++) {
        if(i != 0) {
            weightsNumber = LAYER_NEURONS[i-1];
        }
        std::vector<Neuron> temp; // layer

        // current neuron
        for(int neuron = 0; neuron < LAYER_NEURONS[i]; neuron++) { // traversing current layer, using current # of layer neurons
            Neuron neuron_c(neuron);

            // giving neurons  the # of weights (the last layer)
            for(int weight = 0; weight < weightsNumber; weight++) {
                neuron_c.weights.push_back(genNum());
            }

            neuron_c.bias = genNum();
            
            temp.push_back(neuron_c);
        }
        // push to weights
        weights.push_back(temp);
    }

    //================================================
    // asd: training

    // training
    for(int runIndex = 0; runIndex < RUNS; runIndex++) {
        std::string sentence = dataBase_sentences[rand() % dataBase_sentences.size()];

        std::vector<std::string> words;
        std::vector<int> idSentence;
        

        std::string currentWord = "";
        for(char letter : sentence) {
            if(letter == ' ') 
            {
                words.push_back(currentWord);
                idSentence.push_back(idLibrary[currentWord]);

                currentWord = "";
            }
            else if(std::ispunct(static_cast<unsigned char>(letter))) {
                if(currentWord != "") {
                    words.push_back(currentWord);
                    idSentence.push_back(idLibrary[currentWord]);
                }

                words.push_back(std::to_string(letter));
                idSentence.push_back(idLibrary[std::to_string(letter)]);

                currentWord = "";

            }
            else {
                currentWord += letter;
            }
            
        }
        if(currentWord != "") {
            words.push_back(currentWord);
            idSentence.push_back(idLibrary[currentWord]);
        }

        
        // starting traversal
        for(size_t currentWordIndex = 0; currentWordIndex + 2 < idSentence.size(); currentWordIndex++) {
            int id_1 = idSentence[currentWordIndex]; // current word
            int id_2 = idSentence[currentWordIndex+1]; // next word
            int id_t = idSentence[currentWordIndex+2]; // the target

            std::vector<double>* vector_1 = &idVectors[id_1];
            std::vector<double>* vector_2 = &idVectors[id_2];


            std::vector<double> combinedInput;
            combinedInput.insert(combinedInput.end(), vector_1->begin(), vector_1->end());
            combinedInput.insert(combinedInput.end(), vector_2->begin(), vector_2->end());
            //std::vector<double> vector_t = idVectors[id_t];

            std::vector<double> output = combinedInput; // input for neural network

            std::vector<std::vector<double>> layerOutputs;
            layerOutputs.push_back(output);
            
            
            // run through nurual network
            //================================

            // traversing through layers
            for(int layer = 0; layer < HIDDEN_LAYER_SIZE; layer++) {
                std::vector<double> sums; 

                // neuron takes each weight (traversing the neurons)
                for(Neuron& neuron : weights[layer]) {
                    double sum = neuron.bias;
                    for(int neuronWeight_index = 0 ; neuronWeight_index < neuron.weights.size(); neuronWeight_index++) {
                        neuron.inputWeight = output[neuronWeight_index];
                        sum += neuron.weights[neuronWeight_index] * output[neuronWeight_index];
                    }
                    sums.push_back(sum);
                }
                // softmax
                if(layer == HIDDEN_LAYER_SIZE - 1) {
                    sums = softmax(sums);
                }
                
                    // RELU, make negatives zero
                else {
                    
                    for(int i = 0; i < sums.size(); i ++) {
                        if(sums[i] < 0)
                            sums[i] = 0;
                    }
                }
                output = sums;
                layerOutputs.push_back(output);
            }


            // cross-entropy
            double loss = -std::log(output[id_t]);

            // backpropgation
            //=============================

            
            std::vector<std::vector<double>> deltas(HIDDEN_LAYER_SIZE);

            for(int layer = 0; layer < deltas.size(); layer++) {
                std::vector<double> temp;
                for(Neuron n : weights[layer]) deltas[layer].push_back(0);

            }

            // delta: for each
            // calcuate delta first

            //delta calcuates weight's loss so gradients can use.
            // both output and hidden

            for(size_t i = 0; i  < output.size(); i++) {
                double target = (i == id_t) ? 1.0 : 0.0;
                deltas[HIDDEN_LAYER_SIZE - 1][i] = output[i] - target;
            }

            for(int layer = HIDDEN_LAYER_SIZE - 2; layer >= 0; layer--) {
                for(int neuronIndex = 0; neuronIndex < weights[layer].size(); neuronIndex++) {
                    
                    double sumError = 0; // last layer's weight * delta sum
                    // layer + 1 = last layer
                    for(int nextNeuron = 0; nextNeuron < weights[layer + 1].size(); nextNeuron++) {                        

                        sumError += weights[layer + 1][nextNeuron].weights[neuronIndex]
                                * deltas[layer + 1][nextNeuron];
                    }

                    // if 1
                    double reluDerivative = layerOutputs[layer + 1][neuronIndex] > 0 ? 1 : 0;
                    // current layer's neuron
                    deltas[layer][neuronIndex] = sumError * reluDerivative;
                }
            }

            std::vector<double> inputGradients(INPUT_SIZE, 0.0);

            for(int neuron = 0; neuron < weights[0].size(); neuron++) {
                for(int j = 0; j < INPUT_SIZE; j++) {
                    inputGradients[j] += weights[0][neuron].weights[j] * deltas[0][neuron];
                }
            }

            // do this again but change weights

            // traversing through layers
            for(int layer = HIDDEN_LAYER_SIZE - 1; layer >= 0; layer--) {
                
                
                // traversing through layer (neurons)
                for(int neuronIndex = 0; neuronIndex < weights[layer].size(); neuronIndex++) {

                    // traversing through neuron (weights)
                    for(int weightIndex = 0; weightIndex < weights[layer][neuronIndex].weights.size(); weightIndex++) {
                    
                        //okay i admit these few lines are ai==============
                        // gradient = layeroutput's weight * 
                        double gradient = layerOutputs[layer][weightIndex] * deltas[layer][neuronIndex];

                        weights[layer][neuronIndex].weights[weightIndex] -= ALPHA * gradient;

                        //==========================
                    }

                    // updating bais after going through weights
                    weights[layer][neuronIndex].bias -= ALPHA * deltas[layer][neuronIndex];
                }
            }            
            
            // finally updating

            for(int j = 0; j  < VECTOR_SIZE; j++) {
                idVectors[id_1][j] -= ALPHA * inputGradients[j];
                // skipping to secnond vector gradient
                idVectors[id_2][j] -= ALPHA * inputGradients[j+VECTOR_SIZE];
            }
            
        }
    }
    


}
//asdasdasd
//asdasdasd
//asdasdasd
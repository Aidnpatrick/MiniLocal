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
#include <iomanip>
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

        Neuron(int i) {
            index = i;
        }
};



std::unordered_map<std::string, int> idLibrary; 
std::unordered_map<int, std::vector<double>> idVectors;

// std::vector<Node> nodes;

// all of the database sentences
std::vector<std::string> dataBase_sentences;

int RUNS = 0;

double ALPHA = 0.005;
int VECTOR_SIZE = 32; // size of the 

int INPUT_SIZE = VECTOR_SIZE * 2; // input size, traigram add up both inputs


int LAYER_NEURONS[] = {64, 256, 256, 128, 32, 16, 100000}; // the number of nueron inside each of the layer

//64, 256, 256, 256, 128, 64, 32 , 16, 100000

int HIDDEN_LAYER_SIZE = sizeof(LAYER_NEURONS) / sizeof(LAYER_NEURONS[0]); // number of layers

std::vector<std::vector<Neuron>> weights;


// int nodeIndex(int t_num1, int t_num2, int t_targetNum) {
//     int i = 0;
//     for(Node n : nodes) {
//         if(t_num1 == n.num1 && t_num2 == n.num2 && t_targetNum == n.targetNum)
//             return i;
//         i++;
//     }
//     return -1;
// }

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

bool isHundredth(double num) {
    double scaled = num / RUNS;
    double nearest = std::round(scaled * 100.0) / 100.0;

    return std::abs(scaled - nearest) < 1e-9 &&
           scaled >= 0.01 && scaled <= 1.0;
}


int ProccessFile(std::string file) {
    std::cout << file << std::endl;

    std::ifstream trainingData_read(file);
    if(!trainingData_read.is_open()) {
        std::cout << "cannot proccess " << file << std::endl;
        std::cout << "Please edit the file name or remove it from the trainingData.txt file" << std::endl;
        std::string input;
        std::cin >> input;
        return -1;
    }

    std::string tempLine;
    // traverse through file
    // make nodes, word to id connnection, ids to vectors
    int lineNum = 0;
    while(std::getline(trainingData_read, tempLine)) {
        std::vector<int> ids;
        // transerve inside line
        std::string currentWord = "";
        for(char letter : tempLine) {
            if(letter == ' ') {

                // if doesnt have currentword as id
                if(idLibrary.count(currentWord) == 0) {
                    // idLibrary[currentWord] = idLibrary.size();

                    // idVectors[idLibrary.size() - 1] = {};
                    // for(int i = 0; i < VECTOR_SIZE; i++) {
                    //     idVectors[idLibrary.size() - 1].push_back(genNum());
                    // }
                    int newID = idLibrary.size();
                    idLibrary[currentWord] = newID;                    

                    idVectors[newID] = {};
                    for(int i = 0; i < VECTOR_SIZE; i++) {
                        idVectors[newID].push_back(genNum());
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
                        // idLibrary[currentWord] = idLibrary.size();
                        
                        // idVectors[idLibrary.size() - 1] = {};
                        // for(int i = 0; i < VECTOR_SIZE; i++) {
                        //     idVectors[idLibrary.size() - 1].push_back(genNum());
                        // }
                        int newID = idLibrary.size();
                        idLibrary[currentWord] = newID;

                        idVectors[newID] = {};
                        for(int i = 0; i < VECTOR_SIZE; i++) {
                            idVectors[newID].push_back(genNum());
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
                
                //ids.push_back(idLibrary[std::to_string(letter)]);
                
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
                    int newID = idLibrary.size(); // new id (map size) 
                    idLibrary[currentWord] = newID; //assign current word as id

                    idVectors[newID] = {};
                    for(int i = 0; i < VECTOR_SIZE; i++) {
                        idVectors[newID].push_back(genNum());
                    }
            }
            ids.push_back(idLibrary[currentWord]);
        }

        
        // // put as states
        // for(int i = 2; i < ids.size(); i++) {
        //     int id_1 = ids[i-2];
        //     int id_2 = ids[i-1];
        //     int id_targetNum = ids[i];
        //     // if node doesnt exists
        //     if(nodeIndex(id_1, id_2, id_targetNum) == -1) {
        //         nodes.push_back(Node(id_1, id_2, id_targetNum));
        //     }
        // }

        dataBase_sentences.push_back(tempLine);

        lineNum++;
        if(lineNum % 10000 == 0) {
            std::cout << lineNum << ".p" << std::endl;
        }
    } 
    std::cout << "Finished: " << file << std::endl;
    return 1;
}

int sampleToken(const std::vector<double>& probabilities) {

    double randomValue =
        (double)rand() / RAND_MAX;

    double cumulative = 0.0;

    for(size_t i = 0; i < probabilities.size(); i++) {

        cumulative += probabilities[i];

        if(randomValue <= cumulative) {
            return i;
        }
    }

    return probabilities.size() - 1;
}

std::string GenerateResponse(std::string input) {

    // Tokenize input
    std::vector<std::string> words;
    std::string currentWord;

    for (char c : input) {

        unsigned char ch = static_cast<unsigned char>(c);

        if (std::isalnum(ch) || ch >= 128) {
            currentWord += c;
        }
        else if (std::ispunct(ch)) {

            if (!currentWord.empty()) {
                words.push_back(currentWord);
                currentWord.clear();
            }

            words.push_back(std::string(1, c));
        }
        else if (std::isspace(ch)) {

            if (!currentWord.empty()) {
                words.push_back(currentWord);
                currentWord.clear();
            }
        }
    }

    if (!currentWord.empty()) {
        words.push_back(currentWord);
    }

    if (words.size() < 2) {
        return "Please provide at least two words. 'quit' to close the program.";
    }

    // Convert words into token IDs
    std::vector<int> idSentence;

    for (const std::string& word : words) {

        auto it = idLibrary.find(word);

        if (it == idLibrary.end()) {
            return "Unknown word: " + word;
        }
        idSentence.push_back(it->second);
    }

    // Generate response
    std::string response = input;
    int id_1 = idSentence[idSentence.size() - 2];
    int id_2 = idSentence[idSentence.size() - 1];

    const int MAX_GENERATION_LENGTH = 50;

    for (int generation = 0;
         generation < MAX_GENERATION_LENGTH;
         generation++) {

        // Get embeddings
        auto vec1 = idVectors.find(id_1);
        auto vec2 = idVectors.find(id_2);

        if (vec1 == idVectors.end() || vec2 == idVectors.end()) {
            break;
        }

        // Combine embeddings
        std::vector<double> combinedInput;

        combinedInput.insert(
            combinedInput.end(),
            vec1->second.begin(),
            vec1->second.end()
        );

        combinedInput.insert(
            combinedInput.end(),
            vec2->second.begin(),
            vec2->second.end()
        );

        // Forward propagation
        std::vector<double> output = combinedInput;

        for (size_t layer = 0; layer < weights.size(); layer++) {

            std::vector<double> sums;

            for (const Neuron& neuron : weights[layer]) {

                double sum = neuron.bias;

                for (size_t j = 0; j < neuron.weights.size(); j++) {

                    sum += neuron.weights[j] * output[j];

                }

                sums.push_back(sum);
            }

            // Softmax on final layer
            if (layer == weights.size() - 1) {

                double maxValue = *std::max_element(
                    sums.begin(),
                    sums.end()
                );

                double total = 0.0;

                for (double& value : sums) {
                    value = std::exp(value - maxValue);
                    total += value;
                }

                for (double& value : sums) {
                    value /= total;
                }

            }
            else {

                // ReLU on hidden layers
                for (double& value : sums) {
                    value = std::max(0.0, value);
                }

            }

            output = sums;
        }

        if (output.empty()) {
            break;
        }

        // Find the token with the highest probability
        int predictedID = sampleToken(output);

        // Convert predicted ID back into a word
        std::string predictedWord;
        bool foundWord = false;

        for (const auto& pair : idLibrary) {

            if (pair.second == predictedID) {
                predictedWord = pair.first;
                foundWord = true;
                break;
            }

        }

        if (!foundWord) {
            break;
        }

        // Append predicted word
        if (std::ispunct(
            static_cast<unsigned char>(predictedWord[0])
        )) {
            response += predictedWord;
        }
        else {
            response += " " + predictedWord;
        }

        // Shift context forward
        id_1 = id_2;
        id_2 = predictedID;
    }

    return response;
}


// Input your training data file's full path here. It has to be a .txt file (enter 'default' to use project's own training data)  
// NOTE: Do not enter 'default' if you are not running this program via remote repository!  
// NOTE 2: If you are planning to proccess the vector and neural network database during training, do not modify, overwrite, or delete any existing training data between training sessions. You may only expand the dataset by adding new training data files or appending new data to existing files. All previously collected training data must be preserved.  
// Please refer to the example training data.  


int main() {
    std::cout << std::filesystem::current_path().string();
    std::cout << R"(
   ________                __    _          ______      __    _______      __  
  / ____/ /___ ___  ______/ /__ ( )_____   / ____/___  / /___/ / __(_)____/ /_ 
 / /   / / __ `/ / / / __  / _ \|// ___/  / / __/ __ \/ / __  / /_/ / ___/ __ \
/ /___/ / /_/ / /_/ / /_/ /  __/ (__  )  / /_/ / /_/ / / /_/ / __/ (__  ) / / /
\____/_/\__,_/\__,_/\__,_/\___/ /____/   \____/\____/_/\__,_/_/ /_/____/_/ /_/ 
                                                                               
    )";

    std::string BASE_PATH = std::filesystem::current_path().string();

    std::ifstream dataBase_read(BASE_PATH + "/dataBase.csv");
    std::ifstream vectors_read(BASE_PATH + "/vectors.csv");
    std::ifstream vocabs_read(BASE_PATH + "/vocabs.csv");
    std::ifstream trainingData_read(BASE_PATH + "/trainingData.txt");

    bool missingFile = false;

    if(!dataBase_read.is_open()) {
        std::cout << "Cannot find " << BASE_PATH + "/dataBase.csv" << std::endl;
        std::cout << "Creating new dataBase.csv..." << std::endl;

        std::ofstream dataBase_create(BASE_PATH + "/dataBase.csv");

        if(!dataBase_create.is_open()) {
            std::cout << "Failed to create dataBase.csv." << std::endl;
            return -1;
        }

        missingFile = true;
    }

    if(!vectors_read.is_open()) {
        std::cout << "Cannot find " << BASE_PATH + "/vectors.csv" << std::endl;
        std::cout << "Creating new vectors.csv..." << std::endl;

        std::ofstream vectors_create(BASE_PATH + "/vectors.csv");

        if(!vectors_create.is_open()) {
            std::cout << "Failed to create vectors.csv." << std::endl;
            return -1;
        }

        missingFile = true;
    }

    // if(!vocabs_read.is_open()) {
    //     std::cout << "Cannot find " << BASE_PATH + "/vocabs.csv" << std::endl;
    //     std::cout << "Creating new vocabs.csv..." << std::endl;
    //     std::ofstream vocabs_create(BASE_PATH + "/vocabs.csv");

    //     if(!vocabs_create.is_open()) {
    //         return -1;
    //     }
    //     missingFile = true;
    // }

    if(!trainingData_read.is_open()) {
        std::cout << "Cannot find " << BASE_PATH + "/trainingData.txt" << std::endl;
        std::cout << "Creating new trainingData.txt..." << std::endl;
        std::ofstream trainingData_read(BASE_PATH + "/trainingData.txt");
        missingFile = true;
    }

    if(missingFile) {
        std::cout << "Missing model files have been created." << std::endl;
        std::cout << "Please run the program again." << std::endl;
        std::cout << "Enter anything to exit : ";
        int okbet;
        std::cin >> okbet;
        return -1; 
    }


    std::string tempLine = "";
    std::cout << std::filesystem::current_path().string() << std::endl;

    std::cout << "This is merely for experimental purposes and for people and mess around. I am not trying to replicate and mimic the big Claude. Though you can try to give it large training data and an extensive run time and see if you could.\n" << std::endl;
    
    std::cout << "If you have not edited the trainingData.txt, please put in datasets there." << std::endl;
    std::cout << "Please refer to the example training data file inside the repo.\n" << std::endl;

    std::cout << "You can also the use the default datasets if you are running this program via remote repo." << std::endl;

    std::cout << "Enter: " << std::endl;
    std::cout << "'start' - begin configurations (already have own datasets)" << std::endl;
    std::cout << "'default' - use default dataset (only for remote repo)" << std::endl;
    std::cout << "other - quit" << std::endl;
    std::string input_trainingData;
    std::cin >> input_trainingData;
    

    //=====================================
    //proccess vocab file
    // std::string temp_vocab;
    // int id_index = 0;
    // while(std::getline(vocabs_read, temp_vocab)) {
    //     std::stringstream temp_line(temp_vocab);
    //     int id;
    //     std::string word;
    //     temp_line >> id >> word;
    //     idLibrary[word] = id;
        
    //     std::vector<double> as;
    //     for(int i = 0; i < VECTOR_SIZE; i++) {
    //         as.push_back(genNum());
    //     }

    //     idVectors[id] = as;

    //     id_index++;
    // }

    if(input_trainingData == "start") {
        std::string temp_trainingData;
        std::vector<std::string> trainingDatas; 
        while(std::getline(trainingData_read, temp_trainingData)) {
            trainingDatas.push_back(temp_trainingData);
        }

        //=====================================
        for(std::string i : trainingDatas) {
            if(ProccessFile(i) == -1)  {
                return -1;
            }
        }
    }
    else if(input_trainingData == "default")  {
        if(ProccessFile(BASE_PATH + "/trainingDataGTA.txt") == -1) return -1;
        if(ProccessFile(BASE_PATH + "/trainingDataHistory.txt") == -1) return -1;
    }
    else {
        std::cout << "Shutting down..." << std::endl;
        return -1;
    }

    //=====================================
    std::cout << "How many RUNS?" << std::endl;
    std::cin >> RUNS;


    //====================================


    // =============================================
    LAYER_NEURONS[HIDDEN_LAYER_SIZE - 1] = idVectors.size();

    //===============================================
    // asd: making neural network
    std::cout << "Building Neural Network" << std::endl;

    int weightsNumber = INPUT_SIZE; // before layers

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
    //==============================================


    int use = -1;
    std::cout << "Use database.txt at beginning? (0, 1)" << std::endl;
    std::cin >> use;
                    
    if(use == 1) {
        std::cout << "proccessing database.txt" << std::endl;

        tempLine = "";
        while(std::getline(dataBase_read, tempLine)) {
            std::stringstream ss(tempLine);
            std::string tempChar;
            std::vector<std::string> parts;
            while(std::getline(ss, tempChar, ',')) {
                parts.push_back(tempChar);
            }

            
            int layer = std::stoi(parts[0]);
            int neuron = std::stoi(parts[1]);

            if(layer < 0 || layer >= weights.size()) continue;
            if(neuron < 0 || neuron >= weights[layer].size()) continue;


            for(int i = 2; i < parts.size() - 1; i++) {
                weights[layer][neuron].weights[i - 2] = std::stod(parts[i]);
            }
            weights[layer][neuron].bias = std::stod(parts.back());
        }

        // proccessing vectors file
        while(std::getline(vectors_read, tempLine)) {
            std::stringstream ss(tempLine);
            std::string tempChar;
            std::vector<std::string> parts;
            while(std::getline(ss, tempChar, ',')) {
                parts.push_back(tempChar);    
            }
            
            std::vector<double> weights;
            for(int i = 1; i < parts.size(); i++) {
                weights.push_back(std::stod(parts[i]));
            }

            if(idVectors.find(std::stoi(parts[0])) == idVectors.end()) {
                idVectors[std::stoi(parts[0])] = weights; 
            }
        }
    }

    std::cout << "\nidLibrary: " << idLibrary.size() << std::endl;
    std::cout << "idVectors: " << idVectors.size() << std::endl;
    std::cout << "database setences: " << dataBase_sentences.size() << std::endl;

    std::cout << "\nStarting Training...\n" << std::endl;

    //================================================
    // asd: training

    double loss = 0;
    double totalLoss = 0;
    int totalExamples = 0;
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
                std::string punctuation(1, letter);

                words.push_back(punctuation);
                idSentence.push_back(idLibrary.at(punctuation));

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

            std::vector<double> vector_1 = idVectors[id_1];
            std::vector<double> vector_2 = idVectors[id_2];


            std::vector<double> combinedInput;
            combinedInput.insert(combinedInput.end(), vector_1.begin(), vector_1.end());
            combinedInput.insert(combinedInput.end(), vector_2.begin(), vector_2.end());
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
            double loss = -std::log(std::max(output[id_t], 1e-15));

            totalLoss += loss;
            totalExamples++;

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

            // how much each input contributed to loss
            std::vector<double> inputGradients(INPUT_SIZE, 0.0);

            for(int neuron = 0; neuron < weights[0].size(); neuron++) {
                for(int j = 0; j < INPUT_SIZE; j++) {
                    inputGradients[j] += weights[0][neuron].weights[j] * deltas[0][neuron];
                }
            }

            // do this again but change weights

            // traversing through layers
            // updating weights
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
        if(isHundredth(runIndex)) {
            std::cout << ((static_cast<double>(runIndex) / RUNS)*100) << "%" << std::endl;
            //std::cout << std::to_string(loss) << std::endl;
        }
    }
        // std::ofstream dataBase_write("C:/Users/aphtw/Desktop/MiniLocal/MiniLocal/dataBase.csv");
    std::ofstream dataBase_write(BASE_PATH + "/dataBase.csv");
        dataBase_write << std::setprecision(17);

    if(!dataBase_write.is_open()) {
        std::cout << "no file found: dataBaase";
        return -1;
    }

    // writing
    int layerNum = 0 ; 
    for(const std::vector<Neuron>& ns : weights) {
        for( const Neuron& n : ns) {
            dataBase_write << std::to_string(layerNum) + "," + std::to_string( n.index) + ",";
            for(double w : n.weights) {
                dataBase_write <<  std::to_string(w) + ",";
            }
            dataBase_write << std::to_string(n.bias) + ",\n";
        }
        layerNum++;
    }
    dataBase_write.close();


    // std::ofstream vectors_write("C:/Users/aphtw/Desktop/MiniLocal/MiniLocal/vectors.csv");

    std::ofstream vectors_write(BASE_PATH + "/vectors.csv");
    
    for (const std::pair<const int, std::vector<double>>& keyValue : idVectors) {
        vectors_write << keyValue.first;;

        for (double weight : keyValue.second) {
            vectors_write <<  "," << weight;
        }
        vectors_write << "\n";
    }
    vectors_write.close();

    std::ofstream vocabs_write(BASE_PATH + "/vocabs.csv");
    std::vector<std::pair<int, std::string>> idLibrary_vector;
    for(const std::pair<const std::string, int>& keyValue : idLibrary) {
        idLibrary_vector.push_back(std::pair(keyValue.second, keyValue.first));
    }


    std::sort(idLibrary_vector.begin(), idLibrary_vector.end());


    for(const std::pair<int , std::string>& keyValue : idLibrary_vector) {
        vocabs_write << keyValue.first << " " <<  keyValue.second << "\n";
    }
    vocabs_write.close();


    std::cout << "Finished Training, Average Loss: " << (totalLoss / totalExamples ) << std::endl;
    std::cout << R"(
    
                   O  o
          _\_   o
>('>   \\/  o\ .
       //\___=
          ''
    )";

    

    std::string input;
    while(input != "quit") {
        std::getline(std::cin, input);

        if(input == "output") {
            
        }
        else if(input == "quit") return 0;
        else {
            std::cout << GenerateResponse(input) << std::endl;
        }
    }

}
//asdasdasd
//asdasdasd
//asdasdasd
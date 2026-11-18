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

// dictionary with states (words) and best options (number)


int main() {
    std::string BASE_PATH = "c:/users/aphtw/";
    std::string PROJECT_PATH = "c:/users/aphtw/desktop/testing/";

    std::filesystem::current_path(BASE_PATH);
    std::cout << "Testing" << std::endl;

    std::ifstream file(PROJECT_PATH + "text.txt");



    if(!file.is_open()) {
        std::cout << "no file found, creating new" << std::endl;
        
        std::ofstream newFile(PROJECT_PATH + "dih.txt");
        newFile << "Information";
        newFile.close();

        return -1;
    }

    
    std::string line;
    while( std::getline(file, line)) {
        std::cout << line;
    }

}



#include<iostream>
#include<fstream>
#include<string>
#include<unordered_map>
#include<vector>
#include <algorithm>
#include <array>
#include <functional>
#include <print>
#include <deque>
#include <stdio.h>
#include <stdlib.h>
#include <thread>
#include <algorithm>
#include <numeric>
#include <chrono>
#define DEBUG_ON 1
#define DEBUG_OFF 0
#define DEBUG_OUT DEBUG_ON


int main(){
    std::ifstream file("input.txt");
    std::vector<std::string> stringLines;
    std::string stringLine;
    while(std::getline(file,stringLine)){
        stringLines.push_back(stringLine);
        #if DEBUG_OUT
        // std::cout<<stringLine<<std::endl;
        #endif
    }

    int patternSize = 1;
    int counter = 0;
    int patternSizeSum = 0;
    // y r b r ? ? o
    // 0 1 2 3 4 5 6
    // 0%1 1%1 2%1 3%1 
    for(std::string stringLine : stringLines){
        patternSize = 1;
        std::unordered_map<int,char> elements;
        for(int i=0;i<stringLine.size();i++){
            int patternIndex = i%patternSize;
            if(stringLine[i]!='?'){
                if(elements.find(patternIndex)==elements.end())    
                {
                    elements[patternIndex] = stringLine[i];
                }
                else{
                    if(elements[patternIndex]!=stringLine[i])
                    {
                        elements.clear();
                        patternSize++;
                        i=-1;
                    }
                }
            }
        }
        patternSizeSum+=patternSize;
    }
    std::cout<<"Pattern size "<<patternSizeSum<<std::endl;

    //part 2

    int patternSize2 = 1;
    int counter2 = 0;
    // y r b r ? ? o
    // 0 1 2 3 4 5 6
    // 0%1 1%1 2%1 3%1
    std::string longCode = {};
    for(std::string stringLine : stringLines){
        longCode+=stringLine;
    }
    // std::cout<<longCode<<std::endl;

    std::unordered_map<int,char> elements;
    for(int i=0;i<longCode.size();i++){
        int patternIndex = i%patternSize2;
        if(longCode[i]!='?'){
            if(elements.find(patternIndex)==elements.end())    
            {
                elements[patternIndex] = longCode[i];
            }
            else{
                if(elements[patternIndex]!=longCode[i])
                {
                    elements.clear();
                    patternSize2++;
                    i=-1;
                }
            }
        }
    }
    std::cout<<"Pattern size part 2 "<<patternSize2<<std::endl;


    return 0;
}


// ps = 1  incepem la 0 -> 1,2,3,4,5,6,7,.. -> stop at failure
// ps = 2  incepem la 0 -> 2,4,6,... -> stop at failure
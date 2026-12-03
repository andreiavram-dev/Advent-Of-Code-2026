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


int mapColors(char color){
    switch(color){
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
    }
    std::cout<<"issue";
    return -1;
}

int to_int(char c){
    return c -'0';
}

int main(){
    std::ifstream file("input.txt");
    std::string stringLine;
    std::getline(file,stringLine);
    std::vector<int> stringLineInt;
    for(char c : stringLine){
        stringLineInt.push_back(mapColors(c));
    }
    int totalDistance = 0;
    // for(int c : stringLineInt)
    // {
    //     std::cout<<c;
    // }
    std::cout<<std::endl;
    int curr = 0;
    for(int next : stringLineInt){
        if(next>curr)
            totalDistance = totalDistance + (next - curr);
        else 
            totalDistance = totalDistance + (6 - curr + next);
        curr = next;
    }
    // std::cout<<totalDistance;


    //part 2
    std::unordered_map<int,int> colors;
    for(int n : stringLineInt){
        if(colors.find(n)==colors.end()){
            colors[n] = 1;
        }else{
            colors[n]++;
        }
    }
    totalDistance = 0;
    int i=stringLineInt.size();
    curr = 0;
    while(i>0){
        //compute furthest distance
        int furthest = curr;
        while(colors[furthest]==0){
            furthest--;
            if(furthest == curr) 
            {
                break;
            }
            if(furthest == -1) furthest = 5;
        }
        if(furthest>curr)
            totalDistance = totalDistance + (furthest - curr);
        else 
            totalDistance = totalDistance + (6 - curr + furthest);
        curr = furthest;
        colors[furthest]--;
        i--;
    }
    std::cout<<totalDistance;
    return 0;
}
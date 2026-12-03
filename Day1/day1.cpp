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

int main(){
    std::ifstream file("input.txt");
    std::string stringLine;
    std::unordered_map<int,int> items;
    while(std::getline(file,stringLine)){
        int id = stoi(stringLine);
        if(items.find(id) == items.end()){
            items[id] = 1;
        }else{
            items[id]++;
        }
        // std::cout<<id<<std::endl;
    }
    std::vector<std::pair<int,int>> min,max;
    for(auto it=items.begin();it!=items.end();it++){
        auto itMin = min.begin();
        auto itMax = max.begin();
        while(itMin != min.end() && itMin->second <= it->second) itMin++;
        min.insert(itMin,*it);
        while(itMax != max.end() && itMax->second >= it->second) itMax++;
        max.insert(itMax,*it);
        if(min.size()>3) min.pop_back();
        if(max.size()>3) max.pop_back();
    }
    int resultmin=1, resultmax = 1;
    for(int i=0;i<3;i++){
        resultmax *=max[i].first;
        resultmin *=min[i].first;
    }
    std::cout<<resultmax<<" "<<resultmin<<std::endl;
    // OLD VERSION
    std::vector<std::pair<int,int>>freq(items.begin(),items.end());
    std::sort(freq.begin(),freq.end(),[](auto& a, auto& b){ return a.second<b.second;});
    int result = 1;
    for(int i=1;i<=3;i++){
        result = result * freq[freq.size()-i].first;
    }
    std::cout<<result<<std::endl;
    int resultPartTwo = 1;
    for(int i=0;i<3;i++){
        resultPartTwo = resultPartTwo * freq[i].first;
    }
    std::cout<<resultPartTwo<<std::endl;
    // for(auto i : freq){
    //         std::cout<<i.second<<" "<<i.first<<" "<<std::endl;
    //     }
    // OLD VERSION END
    return 0;
}
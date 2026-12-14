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
#define DEBUG_OUT DEBUG_OFF

bool insideCheck(int x, int y, const std::vector<std::string>& input){
    if(y<input.size() && y >=0){
        if(x<input[y].size() && x >=0){
            return true;
        }
    } 
    return false;
}

void countSquaresMultiThread(int numOfThreads, int threadId, const std::vector<std::string>&input, int& finalRes){
    int rows = input.size();
    int startRow = threadId * rows / numOfThreads;
    int endRow =  (threadId+1) * rows / numOfThreads; 
    
    int localSquares = 0; 
    for(int i=startRow; i<endRow; i++){
        for(int j=0; j<input[i].size();j++){
            if(input[i][j] == '#'){
                //this should be point A of an imaginary square, now we need to go for point B
                for(int k = 0; k<input.size();k++){
                    for(int l=0; l<input[k].size();l++){
                        if((i==k) && (j==l)) continue; //no point in checking same coordinates
                        if(input[k][l] == '#'){
                            //now we have one side, A = i,j  B = k,l
                            int Ax = j;
                            int Ay = i;
                            int Bx = l;
                            int By = k;
                            //need to calculate displacement on xy axis for AB vector
                            int dx = Bx - Ax; 
                            int dy = By - Ay;

                            //calculate rotation by 90 deg
                            //rx = dx * cos(90deg) - dy * sin(90deg);
                            //ry = dx * sin(90deg) - dy * cos(90deg);
                            // cos(90deg) = 0;
                            // sin(90deg) = 1;
                            int rx  = -dy;
                            int ry = dx;

                            //now we need to point it starting from A and B to form the square
                            //starting from A for D
                            int Dx = Ax + rx;
                            int Dy = Ay + ry;
                            //starting from B for C
                            int Cx = Bx + rx;
                            int Cy = By + ry;
                            //check if the new points fall inside the square
                            if(insideCheck(Cx,Cy,input) && insideCheck(Dx,Dy,input)){
                                if(input[Cy][Cx] == '#' && input[Dy][Dx]=='#'){//square found
                                    localSquares++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    finalRes = localSquares;
}


int main(){
    std::ifstream file("input.txt");
    std::vector<std::string> stringLines;
    std::string stringLine;
    while(std::getline(file,stringLine)){
        stringLines.push_back(stringLine);
        #if DEBUG_OUT
        std::cout<<stringLine<<std::endl;
        #endif
    }
    // part1
    int i=0, j=1, k=0;
    int szx = stringLines[0].size()-1;
    int szy = stringLines.size()-1;
    #if DEBUG_OUT
    std::cout<<"szx "<<szx<<" szy "<<szy<<" "<<std::endl;
    #endif
    int squares = 0;
    #if DEBUG_OUT
    std::cout<<"First element "<<stringLines[k][i]<<std::endl;
    #endif
    while(k<=szy){
        while(i<=szx-1){
            if(stringLines[k][i]=='#' && j<=szx)
            {   //found first corner of the square
                while(j<=szx)
                {
                    if(stringLines[k][j]=='#')
                    {   //found second corner
                        int squareSize = j - i;
                        #if DEBUG_OUT
                        std::cout<<"Square position downwards = "<<(k+squareSize)<<" ";
                        #endif
                        if((k+squareSize<=szy)&&(stringLines[k+squareSize][i]=='#') && (stringLines[k+squareSize][j]=='#'))
                        { //searching for matching pair
                            #if DEBUG_OUT
                            std::cout<<"i "<<i<<" j "<<j<<std::endl;
                            #endif
                            squares++;//found it, matching square ++ 
                        }
                    }          
                    j++;
                }
            } 
            i++;
            j=i+1;
        }
        #if DEBUG_OUT
        std::cout<<std::endl;
        #endif
        i = 0, j=1;
        k++;
    }
    std::cout<<"Squares "<<squares<<std::endl;
    //part 2
    squares = 0;
    for(int i=0; i<stringLines.size(); i++){
        for(int j=0; j<stringLines[i].size();j++){
            if(stringLines[i][j] == '#'){
                //this should be point A of an imaginary square, now we need to go for point B
                for(int k = 0; k<stringLines.size();k++){
                    for(int l=0; l<stringLines[k].size();l++){
                        if((i==k) && (j==l)) continue; //no point in checking same coordinates
                        if(stringLines[k][l] == '#'){
                            //now we have one side, A = i,j  B = k,l
                            int Ax = j;
                            int Ay = i;
                            int Bx = l;
                            int By = k;
                            //need to calculate displacement on xy axis for AB vector
                            int dx = Bx - Ax; 
                            int dy = By - Ay;

                            //calculate rotation by 90 deg
                            //rx = dx * cos(90deg) - dy * sin(90deg);
                            //ry = dx * sin(90deg) - dy * cos(90deg);
                            // cos(90deg) = 0;
                            // sin(90deg) = 1;
                            int rx  = -dy;
                            int ry = dx;

                            //now we need to point it starting from A and B to form the square
                            //starting from A for D
                            int Dx = Ax + rx;
                            int Dy = Ay + ry;
                            //starting from B for C
                            int Cx = Bx + rx;
                            int Cy = By + ry;
                            //check if the new points fall inside the square
                            if(insideCheck(Cx,Cy,stringLines) && insideCheck(Dx,Dy,stringLines)){
                                if(stringLines[Cy][Cx] == '#' && stringLines[Dy][Dx]=='#'){//square found
                                    squares++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    squares = squares/4; //we check for all possible squares from all corners therefore we map each square exactly 4 times
    std::cout<<"Number of rotated squares "<<squares<<std::endl;

    // part 1 using the same trigonometric approach
    squares = 0;
    for(int i=0; i<stringLines.size(); i++){
        for(int j=0; j<stringLines[i].size();j++){
            if(stringLines[i][j] == '#'){
                //this should be point A of an imaginary square, now we need to go for point B
                for(int k = j+1; k<stringLines[i].size();k++){
                    if(stringLines[i][k] == '#'){
                        //now we have one side, A = j,i  B = k,i
                        int Ax = j;
                        int Ay = i;
                        int Bx = k;
                        int By = i;
                        //need to calculate displacement on xy axis for AB vector
                        int dx = Bx - Ax; 
                        int dy = By - Ay;

                        //calculate rotation by 90 deg
                        //rx = dx * cos(90deg) - dy * sin(90deg);
                        //ry = dx * sin(90deg) - dy * cos(90deg);
                        // cos(90deg) = 0;
                        // sin(90deg) = 1;
                        int rx  = -dy;
                        int ry = dx;

                        //now we need to point it starting from A and B to form the square
                        //starting from A for D
                        int Dx = Ax + rx;
                        int Dy = Ay + ry;
                        //starting from B for C
                        int Cx = Bx + rx;
                        int Cy = By + ry;
                        //check if the new points fall inside the square
                        if(insideCheck(Cx,Cy,stringLines) && insideCheck(Dx,Dy,stringLines)){
                            if(stringLines[Cy][Cx] == '#' && stringLines[Dy][Dx]=='#'){//square found
                                squares++;
                            }
                        }
                    }
                    
                }
            }
        }
    }
    std::cout<<"Number of initial squares computed with trigonometric approach "<<squares<<std::endl;
    // part 2 multitrheaded
    
    //TIMED GO
    for(int j = 1; j < 9; j++){
        squares = 0;
        auto start = std::chrono::steady_clock::now();
        // do some stuff
        std::vector<int>results(j,0);
        std::vector<std::thread> threads;
        int localResult = 0;
        for(int i = 0; i < j; i++){
            threads.push_back(std::thread(countSquaresMultiThread,j,i,std::cref(stringLines),std::ref(results[i])));
        }
        for(int i=0;i<j;i++){
            threads[i].join();
        }
        squares = std::accumulate(results.begin(),results.end(),0)/4;
        ///
        auto end = std::chrono::steady_clock::now();
        std::cout << "Execution time with "<<j<<" threads " << std::chrono::duration_cast<std::chrono::microseconds>(end-start).count()<< " us "<<std::endl;
        std::cout<< "Number of rotated squares part 2 with multithread with " <<j<<" threads "<< squares<<std::endl;
    }
    std::cout<<"Number of rotated squares part 2 with multithread "<<squares<<std::endl;
    return 0;
}
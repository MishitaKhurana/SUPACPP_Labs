
/* MISHITA KHURANA 27 NOVEMBER 2026*/

#include <iostream>
#include <fstream>
#include <string>
#include <vector> 
#include<sstream>
#include<cmath>
#include "CustomFunctions.h"

using namespace std;

int main() {

    /* Declare two vector containers for x and y values per line from the file*/
    vector<float> x; 
    vector<float> y;

    /* Declare a container to store all the magnitude values*/
    vector <float> mag;
    
    double p = 0;
    double q = 0;

    int choice;
    char again='y';
    
    /* Read data once*/
    ReadFileFunction(x, y);

    while (again == 'y' || again == 'Y'){

        /* Define options available to user*/
        cout << "1. Calculate Magnitude?" << endl;
        cout << "2. Fit Straight Line?" << endl;
        cout << "3. Calculate GoodNess of Fit? (Perform 2 first!)" << endl;
        cout << "4. Calculate Recursive Results?" << endl;
        cout << "Enter your choice"<< endl;
        cin >> choice;

        switch(choice){

            case 1:
            mag.clear();
            CalculateMagnitude(x, y, mag);
            break;
            
            case 2:
            FitStraightLine(x, y, p, q);
            break;

            case 3:
            GoodnessOfFit(y, x, p, q);
            break;

            case 4:
            CalculateRecursion(y, x);
            break;

            default:
            cout << "Please select from 1-4" << endl;
            break;
        }

        /* Prompt for additional input*/
        cout << "Would you like to perform another action?" << endl;
        cin >> again;
    }

    cout << "Finishing Program"<<endl;
return 0;
}



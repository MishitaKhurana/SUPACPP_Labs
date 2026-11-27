
/* MISHITA KHURANA 27 NOVEMBER 2026*/

#include "CustomFunctions.h"
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <cmath>

using namespace std;


/* ========================  Basic functions ====================== */
/* =========================================================================*/

/* Define function to read file */
void ReadFileFunction(vector <float>& x, vector<float>& y){

    string myText;
    ifstream ReadFile("./Exercises/Lab1and2/input2D_float.txt");

    /* To skip the header line, read the first line in the file and then
    not do anything to the output which automatically moves the pointer and 'ignores' the header*/
    getline(ReadFile, myText);

    while (getline (ReadFile, myText)) {
    /* Get myText as a stringstream */
    stringstream ss(myText);
    /* Declare two strings, xText and yText*/
    string xText;
    string yText;
    /* Split myText into its x and y components*/
    getline(ss, xText, ','); /* reads ss upto the comma = x */
    getline(ss, yText); /* reads the rest of the line = y*/
    /* now add x to xText and y to yText containers*/
    x.push_back(stof(xText));
    y.push_back(stof(yText));
    }
}

/* Define function to calculate magnitude */
void CalculateMagnitude(const vector <float>& x, const vector<float>& y, vector<float>& mag){
    /* Define a variable that gives the length of the file 
    (to loop over and calculate magnitude for all data points in the file)*/
    int L=x.size();
    /* Start a while loop and amend magnitude values to the magnitude vector container
    then print the list of all magnitude values*/
    for (int i = 0; i<L; i++){
        float magnitude;
        magnitude = sqrt((x[i]*x[i]) + (y[i]*y[i]));
        mag.push_back(magnitude);
    }
    Print(mag);
    SaveToFile(mag, x);
}

/* Define function to fit equation of a straight line*/
void FitStraightLine(const vector <float>& x, const vector<float>& y, double& p, double& q){
    /* First get sum of arrays x and y*/
    int L = x.size();

    /* Declare variables to store each of the terms*/
    double sumx=0;
    double sumy=0;
    double sumxy=0;
    double sumx2=0;

    /* Calculate all individual terms in p and q expressions*/
    for (int i = 0; i < L; i++) {
        sumx= sumx + x[i]; 
        sumy = sumy + y[i];
        sumx2 = sumx2 + (x[i]*x[i]);
        sumxy = sumxy + (x[i]*y[i]);
    }  

p = (L*sumxy-(sumx*sumy))/(L*sumx2-(sumx*sumx));
q = (sumx2*sumy - (sumxy*sumx))/(L*sumx2-(sumx*sumx));

SaveToFile(x, y, p, q);
Print(p, q);
}

/* Define function to assess the goodness of fit*/
void GoodnessOfFit(const vector <float>& y,const vector <float>& x,  double p, double q){
    /* First read in all the error values from file into the array*/
    string Errors;
    ifstream ErrorFile("./Exercises/Lab1and2/error2D_float.txt");
    getline(ErrorFile, Errors);
    /* Declare containers to read error file and store x/y errors*/
    vector<float> xError;
    vector<float> yError;
    while (getline(ErrorFile, Errors)) {
        stringstream ss(Errors);
        string xErrorVals;
        string yErrorVals;
        getline(ss, xErrorVals, ','); 
        getline(ss, yErrorVals); 
        xError.push_back(stof(xErrorVals));
        yError.push_back(stof(yErrorVals));
    }
    /* Initialise yExp ad yObs arrays*/
    /* yObs is simply y array that is taken as an argument*/
    /* yExp comes from calling bacl straight line function and calculating y */
    int N = x.size(); /* assuming same size between the files*/
    float chi2=0;
    for (int i = 0; i<N; i++){
        double yObs = y[i];
        double yExp = p* x[i] + q;
        double sumTerm = (yObs - yExp)*((yObs - yExp))/(yError[i]*yError[i]);
        chi2 = chi2+ sumTerm;
    }

    /* calculating reduced chi squared*/
    /* Degrees of freedom*/
    int DOF = N -2;
    float chi2_reduced = chi2/DOF;

    /* Print chi2 value to terminal*/
    cout << "The chi squared value is : " << chi2 << endl;
    /* Print reduced chi2 to terminal*/
    cout << " The reduced chi squared value is:" << chi2_reduced << endl;
}

/* Define a recursive function */
double Recursive(double x, int y){
    /* Define first use case*/
    if (y==0) {
        return 1;
    }
    return x* Recursive(x, y-1);
}

/* Define a function to calculate x^y using recursion for each datapoint*/
void CalculateRecursion(const vector<float>& y, const vector<float>& x){
    /* Define loop to go over all data points recursively*/
    int n = x.size();
    vector <double> answers;
    double answer;
    cout << "The recursive results are:" << endl;
    for (int i = 0; i<n; i++){
        /* round the y datapoints*/
        int yRounded = round(y[i]);
        answer = Recursive(x[i], yRounded);
        answers.push_back(answer);
        cout << answer << endl;
    }
    SaveToFile(answers, x);
}

/* ======================== Print overload functions ====================== */
/* =========================================================================*/


/* For printing just x, y*/
void Print(const vector<float>& x, const vector<float>& y){
    /* define user input to print only N lines */
    /* First declare variable N*/
    int N;
    /* Then prompt for input*/
    cout << "How many lines would you like to print?";
    /* Then input N*/
    cin >> N; 
    /* Inmplementing the edge case first and assigning N as 5 before printing*/
    if (N>x.size()){
        N = 5;
        /* Print a warning to user*/
        cout << "Warning: N larger than the total number of datapoints" << endl;
    }
    /* Now doing a loop to only print N out the total output*/
    for (int i = 0; i<N; i++){
        cout << x[i] << endl;
        cout << y[i] << endl;
        cout << endl;
    }
}

/* For printing magnitudes*/
void Print(const vector<float>& mag){
    for (int i = 0; i < mag.size(); i++){
        cout << mag[i] << endl;
    }
}

/* For printing straight line fit*/
void Print(double p, double q){
    cout << "The regression line is:" << endl;
    cout << "y = " << p<<"x +"<<q <<endl; 
}

/* ======================== Save overload functions ====================== */
/* =========================================================================*/


/* Save magnitudes*/
void SaveToFile(const vector<float>& mag, const vector<float>& x){
    ofstream OutputFile("MagnitudeResults.txt");
    int n = x.size();
    OutputFile << "The magnitudes are:" << endl;
    for (int i = 0; i<n; i++){
        OutputFile << mag[i]<<endl; 
    }
    OutputFile.close();
}

/* Save straight line text*/
void SaveToFile(const vector<float>& y, const vector<float>& x, double p, double q){
    /* Save result to a new file, create file using ofstream (ifstream to read 
    existing file)*/
    ofstream OutputFile("StraightLineResults.txt");
    OutputFile << "The regression line is:" << endl;
    OutputFile << "y = " << p<<"x +"<<q <<endl;  
    OutputFile.close();
}

/* Save recursive values*/
void SaveToFile(vector <double> & answers, const vector<float>& x){
    /* Save result to a new file, create file using ofstream (ifstream to read 
    existing file)*/
    ofstream OutputFile("RecursionResults.txt");
    OutputFile << "The x^y values are:" << endl;
    int n = x.size();
    for (int i = 0; i<n; i++){
        OutputFile << answers[i]<<endl; 
    }
    OutputFile.close();
}







/* MISHITA KHURANA 27 NOVEMBER 2026*/

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <cmath>

using namespace std;


void ReadFileFunction(vector <float>& x, vector<float>& y);
void PrintingFunction(const vector<float>& x, const vector<float>& y);
void CalculateMagnitude(const vector <float>& x, const vector<float>& y, vector<float>& mag);
void FitStraightLine(const vector <float>& x, const vector<float>& y, double& p, double& q);
void Print(const vector<float>& x, const vector<float>& y);
void Print(const vector<float>& mag);
void Print(double p, double q);
double Recursive(double x, int y);
void CalculateRecursion(const vector<float>& y, const vector<float>& x);
void SaveToFile(const vector<float>& mag, const vector<float>& x);
void SaveToFile(const vector<float>& y, const vector<float>& x, double p, double q);
void SaveToFile(vector <double> & answers, const vector<float>& x);
void GoodnessOfFit(const vector <float>& y, const vector <float>& x, double p, double q);
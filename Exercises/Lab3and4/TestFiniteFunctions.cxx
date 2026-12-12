
/* Submission: Mishita Khurana SUPA*/

#include "FiniteFunctions.h"
#include "MyFunctions.h"
#include <iostream>
#include <fstream>
#include <vector>


int main() {
  std::vector<double> data;
  std::ifstream infile("Output/data/MysteryData03131.txt");   
  double value;
  while (infile >> value) {
    data.push_back(value);
  }
  std::cout << "Read " << data.size() << " data points" << std::endl;

  NormalFunction normal(-10, 10, "NormalTest", 1.0, 1.5);
  normal.integral();
  normal.printInfo();
  normal.plotFunction();
  normal.plotData(data, 50, true);

  CauchyFunction cauchy(-10, 10, "CauchyTest", 1.0, 1.0);
  cauchy.integral();
  cauchy.printInfo();
  cauchy.plotFunction();
  cauchy.plotData(data, 50, true);

  CrystalBallFunction cb(-10, 10, "CrystalBallTest", 1.0, 1.5, 1.5, 3.0);
  cb.integral();
  cb.printInfo();
  cb.plotFunction();
  cb.plotData(data, 50, true);

  return 0;
}
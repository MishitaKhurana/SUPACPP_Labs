/* Submission: Mishita Khurana SUPA*/

#include "MyFunctions.h"
#include <cmath>
#include <iostream>

// ---------- Normal ----------
NormalFunction::NormalFunction(double range_min, double range_max, std::string outfile,
                               double mu, double sigma)
  : FiniteFunction(range_min, range_max, outfile), m_mu(mu), m_sigma(sigma) {}

double NormalFunction::callFunction(double x) {
  double z = (x - m_mu) / m_sigma;
  return std::exp(-0.5 * z * z) / (m_sigma * std::sqrt(2 * M_PI));
}

void NormalFunction::printInfo() {
  std::cout << "Normal distribution" << std::endl;
  std::cout << "mu: " << m_mu << ", sigma: " << m_sigma << std::endl;
  FiniteFunction::printInfo();
}

// ---------- Cauchy-Lorentz ----------
CauchyFunction::CauchyFunction(double range_min, double range_max, std::string outfile,
                               double x0, double gamma)
  : FiniteFunction(range_min, range_max, outfile), m_x0(x0), m_gamma(gamma) {}

double CauchyFunction::callFunction(double x) {
  double z = (x - m_x0) / m_gamma;
  return 1.0 / (M_PI * m_gamma * (1.0 + z * z));
}

void CauchyFunction::printInfo() {
  std::cout << "Cauchy-Lorentz distribution" << std::endl;
  std::cout << "x0: " << m_x0 << ", gamma: " << m_gamma << std::endl;
  FiniteFunction::printInfo();
}

// ---------- Crystal Ball ----------
CrystalBallFunction::CrystalBallFunction(double range_min, double range_max, std::string outfile,
                                         double xbar, double sigma, double alpha, double n)
  : FiniteFunction(range_min, range_max, outfile),
    m_xbar(xbar), m_sigma(sigma), m_alpha(alpha), m_n(n) {
  double a = std::fabs(alpha);
  m_A = std::pow(n / a, n) * std::exp(-a * a / 2.0);
  m_B = n / a - a;
  double C = (n / a) * (1.0 / (n - 1.0)) * std::exp(-a * a / 2.0);
  double D = std::sqrt(M_PI / 2.0) * (1.0 + std::erf(a / std::sqrt(2.0)));
  m_norm = 1.0 / (sigma * (C + D));
}

double CrystalBallFunction::callFunction(double x) {
  double z = (x - m_xbar) / m_sigma;
  if (z > -m_alpha) {
    return m_norm * std::exp(-(x - m_xbar) * (x - m_xbar) / (2.0 * m_sigma * m_sigma));
  } else {
    return m_norm * m_A * std::pow(m_B - z, -m_n);
  }
}

void CrystalBallFunction::printInfo() {
  std::cout << "Crystal Ball distribution" << std::endl;
  std::cout << "xbar: " << m_xbar << ", sigma: " << m_sigma
            << ", alpha: " << m_alpha << ", n: " << m_n << std::endl;
  FiniteFunction::printInfo();
}
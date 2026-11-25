#include "CustomFunctions.h" // Include CustomFunction header

#include <iostream>
#include <cmath>
#include "CustomFunctions.h"

// Normal (Gaussian): f(x) = 1 / (sigma * sqrt(2*pi)) * exp(-(x - mu)^2 / (2 * sigma^2))
NormalFunction::NormalFunction(double range_min, double range_max, std::string outfile,
                               double mu, double sigma)
  : FiniteFunction(range_min, range_max, outfile), m_mu(mu), m_sigma(sigma) {}

double NormalFunction::callFunction(double x){

  double z = (x - m_mu) / m_sigma;
  return std::exp(-0.5 * z * z) / (m_sigma * std::sqrt(2.0 * M_PI));

}

void NormalFunction::printInfo(){

  FiniteFunction::printInfo();
  std::cout << "mu: " << m_mu << ", sigma: " << m_sigma << std::endl;

}

// Cauchy-Lorentz: f(x) = 1 / (pi * gamma * (1 + ((x - x0)/gamma)^2))
CauchyLorentzFunction::CauchyLorentzFunction(double range_min, double range_max, std::string outfile,
                                             double x0, double gamma)
  : FiniteFunction(range_min, range_max, outfile), m_x0(x0), m_gamma(gamma) {

  if (m_gamma <= 0) std::cout << "Warning: CauchyLorentzFunction requires gamma > 0" << std::endl;

}

double CauchyLorentzFunction::callFunction(double x){

  double z = (x - m_x0) / m_gamma;
  return 1.0 / (M_PI * m_gamma * (1.0 + z * z));

}

void CauchyLorentzFunction::printInfo(){

  FiniteFunction::printInfo();
  std::cout << "x0: " << m_x0 << ", gamma: " << m_gamma << std::endl;

}


// Crystal Ball: Gaussian core with a power-law tail on the low side
//   f(x) = N * exp(-z^2 / 2)       for z > -alpha,   z = (x - xbar)/sigma
//   f(x) = N * A * (B - z)^(-n)    for z <= -alpha
// with A = (n/alpha)^n * exp(-alpha^2/2), B = n/alpha - alpha,
//      N = 1 / (sigma * (C + D)),
//      C = n/alpha * 1/(n-1) * exp(-alpha^2/2), D = sqrt(pi/2) * (1 + erf(alpha/sqrt(2)))
CrystalBallFunction::CrystalBallFunction(double range_min, double range_max, std::string outfile,
                                         double xbar, double sigma, double alpha, double n)
  : FiniteFunction(range_min, range_max, outfile), m_xbar(xbar), m_sigma(sigma), m_alpha(alpha), m_n(n) {

  if (m_sigma <= 0) std::cout << "Warning: CrystalBallFunction requires sigma > 0" << std::endl;
  if (m_alpha <= 0) std::cout << "Warning: CrystalBallFunction requires alpha > 0" << std::endl;
  if (m_n <= 1)     std::cout << "Warning: CrystalBallFunction requires n > 1" << std::endl;

}

double CrystalBallFunction::callFunction(double x){

  double z = (x - m_xbar) / m_sigma;
  double expTerm = std::exp(-0.5 * m_alpha * m_alpha);

  double C = (m_n / m_alpha) * (1.0 / (m_n - 1.0)) * expTerm;
  double D = std::sqrt(M_PI / 2.0) * (1.0 + std::erf(m_alpha / std::sqrt(2.0)));
  double N = 1.0 / (m_sigma * (C + D));

  if (z > -m_alpha) {

    return N * std::exp(-0.5 * z * z); // Gaussian core

  } else {

    double A = std::pow(m_n / m_alpha, m_n) * expTerm;
    double B = m_n / m_alpha - m_alpha;
    return N * A * std::pow(B - z, -m_n); // Power-law tail

  }

}

void CrystalBallFunction::printInfo(){

  FiniteFunction::printInfo();
  std::cout << "xbar: " << m_xbar << ", sigma: " << m_sigma
            << ", alpha: " << m_alpha << ", n: " << m_n << std::endl;

}

#pragma once //Replacement for IFNDEF

#include "FiniteFunctions.h" // Inherits from FiniteFunction

class NormalFunction : public FiniteFunction {

public:

    NormalFunction(double range_min, double range_max, std::string outfile, double mu, double sigma);
    double callFunction(double x) override;
    void printInfo() override;

private:

    double m_mu, m_sigma;

};

class CauchyLorentzFunction : public FiniteFunction {

public:

    CauchyLorentzFunction(double range_min, double range_max, std::string outfile, double x0, double gamma);
    double callFunction(double x) override;
    void printInfo() override;

private:

    double m_x0, m_gamma;

};

class CrystalBallFunction : public FiniteFunction {

public:

    CrystalBallFunction(double range_min, double range_max, std::string outfile, double xbar, double sigma, double alpha, double n);
    double callFunction(double x) override;
    void printInfo() override;

private:

    double m_xbar, m_sigma, m_alpha, m_n;

};

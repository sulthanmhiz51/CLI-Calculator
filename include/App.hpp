#pragma once

#include "DataStructures.hpp"

struct Step
{
    std::string expression;
    double result;

    Step() : expression(""), result(0.0) {}

    Step(const std::string &expr, double res)
        : expression(expr), result(res) {}
};

class App : public MultiLinkedList<Step>
{
public:
    void navigasiRiwayat();
    void showMenu();
    void start();
    void printSession();
    void printCurrentStep();
    std::string inputExpression();
    double evaluateExpression(std::string expr);
};

void garis();

#pragma once
#include "DataStructures.hpp"
#include <cmath>
/*
<! --- Contents & Guide ---!>

Token: Allows numbers and operators (char) to be grouped in one data structure, consisted of TokenType, value, and precedence (for operators)

Precedence: Integers representing the order of operators (the higher the stronger).
    3: ^ (Exponents)
    2: *, / (Multiplications and divisions)
    1: +, - (Additions and subtractions)
        Parentheses "()" are handled on their own

Tokenizer: Converts std::string into Queue of tokens

Postfix converter: Implementation of Shunting Yard Algorithm to convert infix expression to postfix

Postfix stack evaluator: Takes Queue of postfix expression and calculate the result using stack

<! --- USAGE DEMO --- !>
-- Copy the code below to .cpp file in main directory --

#include "include/ExpressionEvaluator.hpp"

int main()
{
    std::string expr = "3 ^ (4 + 2) * 2 - 5";

    std::cout << "String: " << expr << std::endl;

    auto tokens = tokenize(expr);
    auto postfix = toPostfix(tokens);

    std::cout << "After tokenization:" << std::endl;
    while (!tokens.isEmpty())
    {
        auto token = tokens.front();
        if (token.type == TokenType::Number)
        {
            std::cout << "Number: " << token.number;
        }
        else
        {
            std::cout << "Operator: " << token.op << " Precedence: " << token.precedence;
        }
        std::cout << std::endl;
        tokens.dequeue();
    }

    std::cout << "Postfix form: ";
    while (!postfix.isEmpty())
    {
        auto token = postfix.front();
        if (token.type == TokenType::Number)
        {
            std::cout << token.number;
        }
        else
        {
            std::cout << token.op;
        }
        postfix.dequeue();
    }
}

*/

// <! --- Tokenizer --- !>

enum class TokenType
{
    Number,
    Operator,
    LeftParen,
    RightParen
};

int getPrecedence(char op);

struct Token
{
    TokenType type;
    double number; // Only valid if type == Number

    char op; // Only valid if type == Operator/Paren
    int precedence;

    Token() : type(TokenType::Number), number(0), op('\0'), precedence(0) {}
    Token(double num) : type(TokenType::Number), number(num), op('\0'), precedence(0) {}
    Token(char c)
    {
        if (c == '(')
        {
            type = TokenType::LeftParen;
            op = c;
            precedence = 0;
        }
        else if (c == ')')
        {
            type = TokenType::RightParen;
            op = c;
            precedence = 0;
        }
        else
        {
            type = TokenType::Operator;
            op = c;
            precedence = getPrecedence(c);
        }
        number = 0.0;
    }
};

Queue<Token> tokenize(const std::string &expr);

// <! --- Shunting Yard Algorithm --- !>

Queue<Token> toPostfix(Queue<Token> tokens);

// <! --- Arithmetic Solver --- !>

double solve(double firstNum, char op, double secondNum);

// <! --- Postfix Stack Evaluator --- !>

double evaluatePostfix(Queue<Token> tokens);
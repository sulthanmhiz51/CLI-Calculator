#include "./include/ExpressionEvaluator.hpp"

int getPrecedence(char op)
{
    int result;
    switch (op)
    {
    case '^':
        result = 3;
        break;

    case '*':
    case '/':
        result = 2;
        break;

    default:
        result = 1;
        break;
    }

    return result;
}

Queue<Token> tokenize(const std::string &expr)
{
    // Expression start with * / or ^ is invalid
    if (std::string("*/^").find(expr[0]) != std::string::npos)
    {
        throw std::runtime_error("Error: Invalid expression");
    }

    Queue<Token> tokens;
    size_t i = 0;
    while (i < expr.length())
    {
        if (std::isspace(expr[i]))
        {
            i++;
            continue;
        }
        if (std::isdigit(expr[i]))
        {
            std::string numStr;
            while (i < expr.length() && (std::isdigit(expr[i]) || expr[i] == '.'))
            {
                numStr += expr[i++];
            }
            tokens.enqueue(std::stod(numStr)); // Create number Token
        }
        else if (std::string("+-*/^()").find(expr[i]) != std::string::npos)
        {
            tokens.enqueue(expr[i]); // Create operator/paren Token
            i++;
        }
        else
        {
            throw std::runtime_error("Invalid character in expression");
        }
    }
    return tokens;
}

// <! --- Shunting Yard Algorithm --- !>

Queue<Token> toPostfix(Queue<Token> tokens)
{
    Queue<Token> postFix;
    Stack<Token> operators;
    TokenType lastTokenType = TokenType::Operator;

    while (!tokens.isEmpty())
    {
        auto token = tokens.front();
        tokens.dequeue();
        if (token.type == TokenType::Number)
        {
            // numbers enqueued directly
            postFix.enqueue(token);
            lastTokenType = TokenType::Number;
        }
        else if (token.type == TokenType::Operator)
        {
            if ((token.op == '+' || token.op == '-') // See if whether it's unary op
                && (lastTokenType == TokenType::Operator || lastTokenType == TokenType::LeftParen))
            {
                postFix.enqueue(0.0);
            }
            else // binary op
            {
                while (!operators.isEmpty() && token.precedence <= operators.top().precedence)
                {
                    postFix.enqueue(operators.top());
                    operators.pop();
                }
            }
            lastTokenType = TokenType::Operator;
            operators.push(token);
        }
        else if (token.type == TokenType::LeftParen)
        {
            lastTokenType = TokenType::LeftParen;
            operators.push(token);
        }
        else if (token.type == TokenType::RightParen)
        {
            while (!operators.isEmpty() && operators.top().type != TokenType::LeftParen)
            {
                postFix.enqueue(operators.top());
                operators.pop();
            }

            if (operators.isEmpty()) // No left parentheses
            {
                throw std::runtime_error("Error: Mismatched parentheses - Missing '('");
                return Queue<Token>();
            }
            else
            {
                operators.pop(); // Pop left parentheses
            }
            lastTokenType = TokenType::RightParen;
        }
    }

    while (!operators.isEmpty())
    {
        // if there's remaining left parentheses (unclosed)
        if (operators.top().type == TokenType::LeftParen)
        {
            throw std::runtime_error("Error: Mismatched parentheses - Missing ')'");
            return Queue<Token>();
        }
        postFix.enqueue(operators.top());
        operators.pop();
    }

    return postFix;
}

// <! --- Arithmetic Solver --- !>

double solve(double firstNum, char op, double secondNum)
{
    double result;
    switch (op)
    {
    case '+':
        result = firstNum + secondNum;
        break;
    case '-':
        result = firstNum - secondNum;
        break;
    case '*':
        result = firstNum * secondNum;
        break;
    case '/':
        result = firstNum / secondNum;
        break;
    case '^':
        result = pow(firstNum, secondNum);
        break;

    default:
        break;
    }
    return result;
}

// <! --- Postfix Stack Evaluator --- !>

double evaluatePostfix(Queue<Token> tokens)
{
    Stack<Token> numbers;

    while (!tokens.isEmpty())
    {
        Token front = tokens.front();
        tokens.dequeue();
        if (front.type == TokenType::Number)
        {
            numbers.push(front);
        }
        else
        {
            double num2 = numbers.top().number;
            numbers.pop();
            double num1 = numbers.top().number;
            numbers.pop();
            char op = front.op;

            numbers.push(solve(num1, op, num2));
        }
    }

    if (numbers.isEmpty())
    {
        throw std::runtime_error("Error occured during evaluation");

        return 0.0;
    }
    return numbers.top().number;
}
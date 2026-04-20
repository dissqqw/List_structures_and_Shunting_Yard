#include "ShuntingYard.h"
#include <cctype>
#include <unordered_map>
#include <cmath>
#include <stdexcept>
#include "Stack.h"
#include <queue>

using namespace std;

// œ–»Œ–»“≈“€ Œœ≈–¿“Œ–Œ¬
unordered_map<char, Priority> operatorPriority = {
    {'(', Priority::left_sk},
    {')', Priority::right_sk},
    {'^', Priority::power},
    {'*', Priority::mult},
    {'/', Priority::division},
    {'+', Priority::plus},
    {'-', Priority::minus},
    {',', Priority::comma}
};

// ¿——Œ÷»¿“»¬ÕŒ—“‹: true = ÎÂ‚‡ˇ, false = Ô‡‚‡ˇ
unordered_map<char, bool> operatorAssociativity = {
    {'^', false},
    {'+', true},
    {'-', true},
    {'*', true},
    {'/', true},
    {'(', false},
    {')', false},
    {',', true}
};

// “Œ ≈Õ»«¿÷»ﬂ —“–Œ »
vector<Token> tokenize(const string& str) {
    vector<Token> tokens;
    string current;

    for (size_t i = 0; i < str.size(); i++) {
        char symbol = str[i];

        if (isspace(symbol)) {
            continue;
        }

        // ˜ËÒÎÓ
        if (isdigit(symbol) || symbol == '.') {
            current += symbol;
            if (i + 1 < str.size() && (isdigit(str[i + 1]) || str[i + 1] == '.')) {
                continue;
            }
            tokens.emplace_back(Token::Type::number, current);
            current.clear();
        }
        // ÓÔÂ‡ÚÓ
        else if (symbol == '+' || symbol == '-' || symbol == '*' || symbol == '/' || symbol == '^') {
            tokens.emplace_back(Token::Type::oper, string(1, symbol));
        }
        // ÙÛÌÍˆËˇ
        else if (isalpha(symbol)) {
            current += symbol;
            if (i + 1 < str.size() && isalpha(str[i + 1])) {
                continue;
            }
            tokens.emplace_back(Token::Type::function, current);
            current.clear();
        }
        // ÎÂ‚‡ˇ ÒÍÓ·Í‡
        else if (symbol == '(') {
            tokens.emplace_back(Token::Type::left_sk, "(");
        }
        // Ô‡‚‡ˇ ÒÍÓ·Í‡
        else if (symbol == ')') {
            tokens.emplace_back(Token::Type::right_sk, ")");
        }
        // Á‡ÔˇÚ‡ˇ
        else if (symbol == ',') {
            tokens.emplace_back(Token::Type::comma, ",");
        }
    }

    return tokens;
}

// œ–Œ¬≈– ¿ Õ¿ ◊»—ÀŒ
bool is_number(const string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (!isdigit(c) && c != '.') return false;
    }
    return true;
}

// ¿–»‘Ã≈“»◊≈— ¿ﬂ Œœ≈–¿÷»ﬂ
double ar_operation(double a, double b, char oper) {
    switch (oper) {
    case '+': return a + b;
    case '-': return a - b;
    case '*': return a * b;
    case '/':
        if (b == 0) throw runtime_error("Division by zero!");
        return a / b;
    case '^': return pow(a, b);
    default: throw runtime_error("Unknown operator!");
    }
}

// “–»√ŒÕŒÃ≈“–»◊≈— ¿ﬂ ‘”Õ ÷»ﬂ
double trig_operation(double x, const string& function) {
    if (function == "sin") return sin(x);
    if (function == "cos") return cos(x);
    throw runtime_error("Unknown function! Use sin or cos.");
}

// ¿À√Œ–»“Ã —Œ–“»–Œ¬Œ◊ÕŒ… —“¿Õ÷»»
queue<string> shuntingYard(const string& expression) {
    queue<string> outputQueue;
    Stack<Token> operatorStack;

    vector<Token> tokens = tokenize(expression);

    for (const Token& token : tokens) {

        // ◊»—ÀŒ
        if (token.type == Token::Type::number) {
            outputQueue.push(token.data);
        }

        // ‘”Õ ÷»ﬂ
        else if (token.type == Token::Type::function) {
            operatorStack.Push(token);
        }

        // «¿œﬂ“¿ﬂ
        else if (token.type == Token::Type::comma) {
            while (!operatorStack.IsEmpty() && operatorStack.Top().type != Token::Type::left_sk) {
                outputQueue.push(operatorStack.Top().data);
                operatorStack.Pop();
            }
            if (operatorStack.IsEmpty()) {
                throw runtime_error("Missing opening parenthesis!");
            }
        }

        // Œœ≈–¿“Œ–
        else if (token.type == Token::Type::oper) {
            char op1 = token.data[0];

            while (!operatorStack.IsEmpty() && operatorStack.Top().type == Token::Type::oper) {
                char op2 = operatorStack.Top().data[0];

                bool shouldPop = false;
                if (operatorAssociativity[op1] == true) {
                    if (operatorPriority[op1] <= operatorPriority[op2]) shouldPop = true;
                }
                else {
                    if (operatorPriority[op1] < operatorPriority[op2]) shouldPop = true;
                }

                if (shouldPop) {
                    outputQueue.push(operatorStack.Top().data);
                    operatorStack.Pop();
                }
                else {
                    break;
                }
            }
            operatorStack.Push(token);
        }

        // À≈¬¿ﬂ — Œ¡ ¿
        else if (token.type == Token::Type::left_sk) {
            operatorStack.Push(token);
        }

        // œ–¿¬¿ﬂ — Œ¡ ¿
        else if (token.type == Token::Type::right_sk) {
            while (!operatorStack.IsEmpty() && operatorStack.Top().type != Token::Type::left_sk) {
                outputQueue.push(operatorStack.Top().data);
                operatorStack.Pop();
            }
            if (operatorStack.IsEmpty()) {
                throw runtime_error("Missing opening parenthesis!");
            }
            operatorStack.Pop(); // Û‰‡ÎˇÂÏ '('

            if (!operatorStack.IsEmpty() && operatorStack.Top().type == Token::Type::function) {
                outputQueue.push(operatorStack.Top().data);
                operatorStack.Pop();
            }
        }
    }

    // ¬€“¿À »¬¿≈Ã Œ—“¿¬ÿ≈≈—ﬂ
    while (!operatorStack.IsEmpty()) {
        if (operatorStack.Top().type == Token::Type::left_sk) {
            throw runtime_error("Missing closing parenthesis!");
        }
        outputQueue.push(operatorStack.Top().data);
        operatorStack.Pop();
    }

    return outputQueue;
}

// ¬€◊»—À≈Õ»≈ œŒ—“‘» —ÕŒ√Œ ¬€–¿∆≈Õ»ﬂ
double calculatePostfix(queue<string>& postfixQueue) {
    Stack<double> operandStack; 

    while (!postfixQueue.empty()) {
        string token = postfixQueue.front();
        postfixQueue.pop();

   
        if (is_number(token)) {
            operandStack.Push(stod(token));  // stod = string in double
        }

        else if (token.size() == 1 && operatorPriority.find(token[0]) != operatorPriority.end()) {
            if (operandStack.GetSize() < 2) {
                throw runtime_error("Not enough operands!");
            }

            double b = operandStack.Top();
            operandStack.Pop();
            double a = operandStack.Top();
            operandStack.Pop();

            double result = ar_operation(a, b, token[0]);
            operandStack.Push(result);
        }

        else {
            if (operandStack.IsEmpty()) {
                throw runtime_error("Not enough operands for function!");
            }

            double arg = operandStack.Top();
            operandStack.Pop();

            double result = trig_operation(arg, token);
            operandStack.Push(result);
        }
    }

    // ‰ÓÎÊÌÓ ÓÒÚ‡Ú¸Òˇ Ó‰ÌÓ ˜ËÒÎÓ ËÌ‡˜Â ÂÓ
    if (operandStack.GetSize() != 1) {
        throw runtime_error("Invalid expression!");
    }

    return operandStack.Top();
}
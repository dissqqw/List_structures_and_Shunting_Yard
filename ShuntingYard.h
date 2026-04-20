#pragma once

#include <string>
#include <vector>
#include <queue>

using namespace std;

struct Token {
    enum class Type {
        number,     
        oper,       
        function,   // например sin, cos
        left_sk,    
        right_sk,   
        comma       
    };

    Type type;          // тип токена
    string data;   //текст токена 

    Token() {
        type = Type::number;
        data = "";
    }
    Token(Type tokenType, const string& tokenData) {
        type = tokenType;
        data = tokenData;
    }

};

vector<Token> tokenize(const string& str);


//ПРИОРИТЕТЫ ОПЕРАТОРОВ

enum class Priority {
    left_sk = 0,
    right_sk = 0,
    comma = 1,
    plus = 2,
    minus = 2,
    mult = 3,
    division = 3,
    power = 4       // '^'
};

bool is_number(const string& str);
double ar_operation(double a, double b, char oper);
double trig_operation(double x, const string& function);
queue<string> shuntingYard(const string& expression);
// вычисление постфиксного выражения
double calculatePostfix(queue<string>& postfixQueue);
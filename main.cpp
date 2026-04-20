#include <iostream>
#include "DynamicArray.h"
#include "List.h"
#include "Stack.h"
#include "ShuntingYard.h"


using namespace std;

int main() {
    string expr;
    cout << "Enter expression: ";
    getline(cin, expr);

    try {
        queue<string> postfix = shuntingYard(expr);

        cout << "Postfix: ";
        queue<string> temp = postfix;  // копируем для вывода
        while (!temp.empty()) {
            cout << temp.front() << " ";
            temp.pop();
        }
        cout << endl;

        double result = calculatePostfix(postfix);
        cout << "Result: " << result << endl;
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}
/* in2post.cpp
 * Take given in-fix espression and convert to post-fix
 * Example ( A + B ) * C * (D / E) ==> A B + C * D E / *
 */

#include <iostream>
#include <sstream>
#include "stack.h"

using namespace std;
using namespace cop4530;

bool isOperator(const string &);
bool isOperand(const string &);
int precedence(const string& op);
Stack<string> inToPost(const string&);
void postEval(Stack<string>);
bool checkEvaluation(Stack<string>);
Stack<string> reverse(Stack<string>);

int main() {
    string input, token;
    while(input != "exit") {
        cout << "Enter infix expression (\"exit\" to quit): ";
        getline(cin, input);
        if(input != "exit") {
            Stack<string> postExpression = inToPost(input);
            // inToPost returns an empty stack if an error was found
            if(!postExpression.empty()) {
                cout << "\nPostfix expression: " << postExpression << " \n";
                cout << "Postfix evaluation: " << postExpression << "  = ";
                // checks if expression contains only numbers
                if(checkEvaluation(postExpression))
                    postEval(reverse(postExpression)); // Get and print postfix evaluation
                else
                    cout << postExpression << " \n";
            }
        }
    }
    cout << "\n";
  return 0;
}
// isOperator returns true if string is a valid operator
bool isOperator(const string &s) { return s[0] == '+' || s[0] == '-' || s[0] == '*' || s[0] == '/' || s[0] == '(' || s[0] == ')'; }
// isOperand returns true if string is a valid operand
bool isOperand(const string &s) { return isalnum(s[0]) || isalpha(s[0]); }
// checkEvaluation returns true if given stack only contains numbers
bool checkEvaluation(Stack<string> s) {
    while(!s.empty()) {
        if(isalpha(s.top()[0]))
            return false;
        s.pop();
    }
    return true;
}
// precedence returns correct operator precedence
int precedence(const string& op) {
    if (op == "*" || op == "/")
        return 2;
    else if (op == "+" || op == "-")
        return 1;
    else
        return 0;
}
// reverse reverses given stack s and returns result
Stack<string> reverse(Stack<string> s) {
    Stack<string> result;
    while(!s.empty()) {
        result.push(s.top());
        s.pop();
    }
    return result;
}
// inToPost converts given string into postfix notation Stack object
Stack<string> inToPost(const string & input) {
    Stack<string> operators, operands, postfix;
    string token, last;
    stringstream ss(input); // convert given input with stringstream object
    while(ss >> token) {
        // checks for errors with matching input
        if(last == token) {
            if(isOperator(token) && last[0] != '(') {
                cout << "\nError: Missing operands in the expression\n";
                return Stack<string>();
            }
            else if ( isOperand(token)) {
                cout << "\nError: Missing operators in the expression\n";
                return Stack<string>();
            }
        }
        // if token is an operator
        if(isOperator(token) && precedence(token) > 0) {
            while(!operators.empty() && precedence(operators.top()) >= precedence(token)) {
                postfix.push(operators.top());
                operators.pop();
            }
            operators.push(token);
        }
        else if(token == "(") {
            operators.push(token);
        }
        else if(token == ")") {
            // if last input was an operator print error and return empty stack
            if(isOperator(last)) {
                cout << "\nError: Infix expression: " << input << " has mismatched parens!\n";
                return Stack<string>();
            }
            while(!operators.empty() && operators.top() != "(") {
                postfix.push(operators.top());
                operators.pop();
            }
            // if last operator is not the matching paren print error and return empty stack
            if(operators.top() != "(") {
                cout << "\nError: Infix expression: " << input << " has mismatched parens!\n";
                return Stack<string>();
            }
            operators.pop(); // else pop matching paren
        }
        else if(isOperand(token)) {
            postfix.push(token);
            operands.push(token);
        }
        last = token; // save last input
    }
    // prints remaining input
    while(!operators.empty()) {
        if(operators.top() == "(") {
            cout << "\nError: Infix expression: " << input << " has mismatched parens!\n";
            return Stack<string>();
        }
        postfix.push(operators.top());
        operators.pop();
    }
    return postfix; // returns postfix expression
}
// postEval evaluations valid postfix expression
void postEval(Stack<string> postfix) {
    Stack<string> operators, operands;
    double result = 0;
    bool errorFound = false;

    while(!postfix.empty()) {
        if(isOperand(postfix.top())) {
            operands.push(postfix.top());
        }
        else if(isOperator(postfix.top()) && operands.size() >= 2) {
            // if operator can be used get and pop top operands
            // use operator then push new operand back to stack
            double b = std::stof(operands.top());
            operands.pop();
            double a = std::stof(operands.top());
            operands.pop();

            if(postfix.top() == "+")
                operands.push(std::to_string(a + b));
            else if(postfix.top() == "-")
                operands.push(std::to_string(a - b));
            else if(postfix.top() == "*")
                operands.push(std::to_string(a * b));
            else if(postfix.top() == "/")
                operands.push(std::to_string(a / b));
        }
        else // print error and return -1 if amount of operands is invalid for operator
        {
            cout << "\nError: Missing operand in postfix string. Unable to evaluate postfix string!\n";
            errorFound = true;
        }
        postfix.pop();
    }
    // print final result if no error was found
    if(!errorFound)
        cout << std::stof(operands.top()) << "\n";
}

#include <iostream>
#include <string>
#include <stack>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <sstream>
#include <algorithm>
#include <cmath>

using namespace std;

class ExpressionProcessor {
private:
    struct Element {
        enum Type { NUM, VAR, OP, OPEN_PAREN, CLOSE_PAREN };
        Type type;
        string data;
        
        Element(Type t, const string& d) : type(t), data(d) {}
    };
    
    queue<Element> infixQueue;
    queue<Element> postfixQueue;
    unordered_set<string> variables;
    unordered_map<string, double> varMap;
    
    bool isOperator(char c) {
        return c == '+' || c == '-' || c == '*' || c == '/';
    }
    
    bool isOpeningBracket(char c) {
        return c == '(' || c == '[' || c == '{';
    }
    
    bool isClosingBracket(char c) {
        return c == ')' || c == ']' || c == '}';
    }
    
    bool areBracketsMatched(char open, char close) {
        return (open == '(' && close == ')') ||
               (open == '[' && close == ']') ||
               (open == '{' && close == '}');
    }
    
    int getOperatorPrecedence(const string& op) {
        if (op == "*" || op == "/") return 3;
        if (op == "+" || op == "-") return 2;
        return 1;
    }
    
    void parseExpression(const string& expression) {
        int i = 0;
        int len = expression.length();
        
        while (i < len) {
            char current = expression[i];
            
            // Skip whitespace
            if (isspace(current)) {
                i++;
                continue;
            }
            
            // Parse numbers
            if (isdigit(current)) {
                string number = "";
                while (i < len && isdigit(expression[i])) {
                    number += expression[i];
                    i++;
                }
                infixQueue.push(Element(Element::NUM, number));
                continue;
            }
            
            // Parse variables (identifiers)
            if (isalpha(current) || current == '_') {
                string identifier = "";
                while (i < len && (isalnum(expression[i]) || expression[i] == '_')) {
                    identifier += expression[i];
                    i++;
                }
                infixQueue.push(Element(Element::VAR, identifier));
                variables.insert(identifier);
                continue;
            }
            
            // Parse operators
            if (isOperator(current)) {
                infixQueue.push(Element(Element::OP, string(1, current)));
                i++;
                continue;
            }
            
            // Parse opening brackets
            if (isOpeningBracket(current)) {
                infixQueue.push(Element(Element::OPEN_PAREN, string(1, current)));
                i++;
                continue;
            }
            
            // Parse closing brackets
            if (isClosingBracket(current)) {
                infixQueue.push(Element(Element::CLOSE_PAREN, string(1, current)));
                i++;
                continue;
            }
            
            // Invalid character
            cerr << "Syntax error: invalid character found '" << current << "'\n";
            exit(1);
        }
    }
    
    void checkSyntaxRules() {
        if (infixQueue.empty()) {
            cerr << "Syntax error: no expression provided\n";
            exit(1);
        }
        
        queue<Element> tempQueue = infixQueue;
        vector<Element> elements;
        
        while (!tempQueue.empty()) {
            elements.push_back(tempQueue.front());
            tempQueue.pop();
        }
        
        // Check first and last elements
        if (elements[0].type == Element::OP) {
            cerr << "Syntax error: cannot start expression with operator '" << elements[0].data << "'\n";
            exit(1);
        }
        if (elements[0].type == Element::CLOSE_PAREN) {
            cerr << "Syntax error: cannot begin with closing bracket '" << elements[0].data << "'\n";
            exit(1);
        }
        if (elements.back().type == Element::OP) {
            cerr << "Syntax error: cannot end expression with operator '" << elements.back().data << "'\n";
            exit(1);
        }
        if (elements.back().type == Element::OPEN_PAREN) {
            cerr << "Syntax error: cannot end with opening bracket '" << elements.back().data << "'\n";
            exit(1);
        }
        
        // Check adjacent elements
        for (size_t i = 0; i < elements.size() - 1; i++) {
            Element current = elements[i];
            Element next = elements[i + 1];
            
            bool currentIsOperand = (current.type == Element::NUM || current.type == Element::VAR);
            bool nextIsOperand = (next.type == Element::NUM || next.type == Element::VAR);
            
            if (current.type == Element::OP && next.type == Element::OP) {
                cerr << "Syntax error: two operators found together '" << current.data << "' and '" << next.data << "'\n";
                exit(1);
            }
            if (current.type == Element::OP && next.type == Element::CLOSE_PAREN) {
                cerr << "Syntax error: operator '" << current.data << " cannot precede closing bracket '" << next.data << "'\n";
                exit(1);
            }
            if (current.type == Element::OPEN_PAREN && next.type == Element::OP) {
                cerr << "Syntax error: operator '" << next.data << "' cannot follow opening bracket '" << current.data << "'\n";
                exit(1);
            }
            if (currentIsOperand && nextIsOperand) {
                cerr << "Syntax error: operator required between '" << current.data << "' and '" << next.data << "'\n";
                exit(1);
            }
            if (currentIsOperand && next.type == Element::OPEN_PAREN) {
                cerr << "Syntax error: operator required before '" << next.data << "'\n";
                exit(1);
            }
            if (current.type == Element::CLOSE_PAREN && nextIsOperand) {
                cerr << "Syntax error: operator required after '" << current.data << "'\n";
                exit(1);
            }
            if (current.type == Element::CLOSE_PAREN && next.type == Element::OPEN_PAREN) {
                cerr << "Syntax error: operator required between '" << current.data << "' and '" << next.data << "'\n";
                exit(1);
            }
            if (current.type == Element::OPEN_PAREN && next.type == Element::CLOSE_PAREN) {
                cerr << "Syntax error: brackets cannot be empty '" << current.data << next.data << "'\n";
                exit(1);
            }
        }
    }
    
    void convertToPostfix() {
        stack<Element> operatorStack;
        queue<Element> tempInfix = infixQueue;
        
        while (!tempInfix.empty()) {
            Element current = tempInfix.front();
            tempInfix.pop();
            
            if (current.type == Element::NUM || current.type == Element::VAR) {
                postfixQueue.push(current);
            }
            else if (current.type == Element::OP) {
                while (!operatorStack.empty() && 
                       operatorStack.top().type == Element::OP &&
                       getOperatorPrecedence(operatorStack.top().data) >= getOperatorPrecedence(current.data)) {
                    postfixQueue.push(operatorStack.top());
                    operatorStack.pop();
                }
                operatorStack.push(current);
            }
            else if (current.type == Element::OPEN_PAREN) {
                operatorStack.push(current);
            }
            else if (current.type == Element::CLOSE_PAREN) {
                bool foundMatch = false;
                while (!operatorStack.empty()) {
                    Element top = operatorStack.top();
                    operatorStack.pop();
                    
                    if (top.type == Element::OPEN_PAREN) {
                        if (!areBracketsMatched(top.data[0], current.data[0])) {
                            cerr << "Syntax error: bracket types do not match '" << top.data << "' and '" << current.data << "'\n";
                            exit(1);
                        }
                        foundMatch = true;
                        break;
                    }
                    postfixQueue.push(top);
                }
                if (!foundMatch) {
                    cerr << "Syntax error: closing bracket has no matching opening '" << current.data << "'\n";
                    exit(1);
                }
            }
        }
        
        while (!operatorStack.empty()) {
            Element top = operatorStack.top();
            operatorStack.pop();
            if (top.type == Element::OPEN_PAREN) {
                cerr << "Syntax error: opening bracket has no matching closing '" << top.data << "'\n";
                exit(1);
            }
            postfixQueue.push(top);
        }
    }
    
    void displayPostfixExpression() {
        queue<Element> tempQueue = postfixQueue;
        bool first = true;
        
        while (!tempQueue.empty()) {
            if (!first) cerr << " ";
            cerr << tempQueue.front().data;
            tempQueue.pop();
            first = false;
        }
        cerr << "\n";
    }
    
    void collectVariableValues() {
        for (const string& var : variables) {
            double value;
            cerr << "Enter value for " << var << ": ";
            if (!(cin >> value)) {
                cerr << "Runtime error: cannot read value for variable '" << var << "'\n";
                exit(2);
            }
            varMap[var] = value;
        }
    }
    
    double performCalculation() {
        stack<double> calculationStack;
        queue<Element> tempPostfix = postfixQueue;
        
        while (!tempPostfix.empty()) {
            Element current = tempPostfix.front();
            tempPostfix.pop();
            
            if (current.type == Element::NUM) {
                calculationStack.push(stod(current.data));
            }
            else if (current.type == Element::VAR) {
                if (varMap.find(current.data) == varMap.end()) {
                    cerr << "Runtime error: variable not defined '" << current.data << "'\n";
                    exit(2);
                }
                calculationStack.push(varMap[current.data]);
            }
            else if (current.type == Element::OP) {
                if (calculationStack.size() < 2) {
                    cerr << "Runtime error: not enough operands for operator '" << current.data << "'\n";
                    exit(2);
                }
                
                double operand2 = calculationStack.top(); calculationStack.pop();
                double operand1 = calculationStack.top(); calculationStack.pop();
                double result;
                
                if (current.data == "+") {
                    result = operand1 + operand2;
                }
                else if (current.data == "-") {
                    result = operand1 - operand2;
                }
                else if (current.data == "*") {
                    result = operand1 * operand2;
                }
                else if (current.data == "/") {
                    if (abs(operand2) < 1e-9) {
                        cerr << "Logical error: cannot divide by zero\n";
                        exit(3);
                    }
                    result = operand1 / operand2;
                }
                
                calculationStack.push(result);
            }
        }
        
        if (calculationStack.size() != 1) {
            cerr << "Runtime error: expression evaluation failed\n";
            exit(2);
        }
        
        return calculationStack.top();
    }
    
public:
    void processExpression(const string& expression) {
        parseExpression(expression);
        checkSyntaxRules();
        convertToPostfix();
        displayPostfixExpression();
        collectVariableValues();
        
        double finalResult = performCalculation();
        
        // Output the final result to stdout
        bool isWholeNumber = (finalResult == floor(finalResult)) && (abs(finalResult) < 1e15);
        if (isWholeNumber) {
            long long integerResult = static_cast<long long>(finalResult);
            cout << integerResult << endl;
        } else {
            cout << finalResult << endl;
        }
    }
};

int main() {
    string inputExpression;
    
    if (!getline(cin, inputExpression)) {
        cerr << "Syntax error: input not provided\n";
        return 1;
    }
    
    // Trim whitespace
    size_t start = inputExpression.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        cerr << "Syntax error: no expression found\n";
        return 1;
    }
    
    size_t end = inputExpression.find_last_not_of(" \t\r\n");
    inputExpression = inputExpression.substr(start, end - start + 1);
    
    ExpressionProcessor processor;
    processor.processExpression(inputExpression);
    
    return 0;
}
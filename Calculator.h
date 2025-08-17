#ifndef CALCULATOR_H //init Headers guards prevent a header file from being included mutliple times. Critical to avoid compilation errors.
#define CALCULATOR_H

#include <string>
#include <vector>
#include <cmath>

class Calculator {
    public:
        Calculator();
        void Draw();

    private:
    //display
    std::string display;
    std::string previousDisplay;

    // State
    double currentValue;
    double storedValue;
    char pendingOperation;
    bool waitingForOperand;
    bool shouldClearDisplay;

    // Memory
    double memory;

    struct HistoryItem {
        std::string expression;
        std::string result;
    };
    std::vector<HistoryItem> history;

    //Methods
    void appendDigit(const std::string& digit);
    void setOperation(char op);
    void calculate();
    void clear();
    void clearEntry();
    void backspace();
    void addDecimalPoint();
    void negate();

    //Memory operations
    void memoryClear();
    void memoryRecall();
    void memoryStore();
    void memoryAdd();
    void memorySubtract();

    //Scientific functions
    void calculateSin();
    void calculateCos();
    void calculateTan();
    void calculateLog();
    void calculateLn();
    void calculateSqrt();
    void calculatePower();
    void calculateReciprocal();
    
    // Helper
    void updateDisplay(const std::string& value);
    void addToHistory(const std::string& expr, const std::string& result);
    bool performOperation(char op, double val1, double val2, double& result);
    
    // UI state
    bool showScientific;
    bool showHistory;
    bool showMemory;

    void toggleScientific();
    void toggleHistory();
    void toggleMemory();
};

#endif
#include "Calculator.h"
#include "imgui.h"
#include <sstream>
#include <iomanip>
#define _USE_MATH_DEFINES
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Calculator::Calculator() 
: display("0"),
 currentValue(0.0),
 storedValue(0.0),
 pendingOperation('\0'), 
 waitingForOperand(true),
 shouldClearDisplay(false),
 memory(0.0),
 showScientific(false),
 showHistory(false),
 showMemory(false) {}


void Calculator::Draw() {
    ImGui::Begin("Calculator", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

    // Menu Bar
    if (ImGui::BeginMenuBar()) {
        if (ImGui::BeginMenu("View")) {
            ImGui::MenuItem("Scientific", nullptr, &showScientific);
            ImGui::MenuItem("History", nullptr, &showHistory);
            ImGui::MenuItem("Memory", nullptr, &showMemory);
            ImGui::EndMenu();
        }
        ImGui::EndMenuBar();
    }

    // Display
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10.0f);
    ImGui::PushItemWidth(-1);

    // Previous operation display (smaller, grey)
    ImGui::TextDisabled("%.2f", previousDisplay.c_str());

    // Main display
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.1f, 0.1f, 0.1f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));

    char displayBuffer[256];
    strcpy_s(displayBuffer, display.c_str());
    ImGui::InputText("##display", displayBuffer, sizeof(displayBuffer), ImGuiInputTextFlags_ReadOnly);

    ImGui::PopStyleColor(2);
    ImGui::PopItemWidth();
    ImGui::PopStyleVar();
    
    ImGui::Separator();
    
    // Button size
    ImVec2 buttonSize(60, 40);
    ImVec2 wideButtonSize(126, 40);  // Double width + spacing

    // Memory buttons row
    if (ImGui::Button("MC", buttonSize)) memoryClear();
    ImGui::SameLine();
    if (ImGui::Button("MR", buttonSize)) memoryRecall();
    ImGui::SameLine();
    if (ImGui::Button("M+", buttonSize)) memoryAdd();
    ImGui::SameLine();
    if (ImGui::Button("M-", buttonSize)) memorySubtract();
    
    if (ImGui::Button("MS", buttonSize)) memoryStore();
    ImGui::SameLine();
    if (ImGui::Button("CE", buttonSize)) clearEntry();
    ImGui::SameLine();
    if (ImGui::Button("C", buttonSize)) clear();
    ImGui::SameLine();
    if (ImGui::Button("<-", buttonSize) || ImGui::IsKeyPressed(ImGuiKey_Backspace)) backspace();

    if (ImGui::Button("Hist", buttonSize)) toggleHistory();
    ImGui::SameLine();
    if (ImGui::Button("Mem", buttonSize)) toggleMemory();
    ImGui::SameLine();
    if (ImGui::Button("Sci", buttonSize)) toggleScientific();

    // Scientific functions (if enabled)
    if (showScientific) {
        ImGui::Separator();
        if (ImGui::Button("sin", buttonSize)) calculateSin();
        ImGui::SameLine();
        if (ImGui::Button("cos", buttonSize)) calculateCos();
        ImGui::SameLine();
        if (ImGui::Button("tan", buttonSize)) calculateTan();
        ImGui::SameLine();
        if (ImGui::Button("log", buttonSize)) calculateLog();
        
        if (ImGui::Button("ln", buttonSize)) calculateLn();
        ImGui::SameLine();
        if (ImGui::Button("sqrt", buttonSize)) calculateSqrt();
        ImGui::SameLine();
        if (ImGui::Button("x^2", buttonSize)) {
            double val = std::stod(display);
            updateDisplay(std::to_string(val * val));
        }
        ImGui::SameLine();
        if (ImGui::Button("1/x", buttonSize)) calculateReciprocal();
    }
    
    ImGui::Separator();

        // Number pad and operations
    // Row 1: 7 8 9 /
    if (ImGui::Button("7", buttonSize) || ImGui::IsKeyPressed(ImGuiKey_7)) appendDigit("7");
    ImGui::SameLine();
    if (ImGui::Button("8", buttonSize) || ImGui::IsKeyPressed(ImGuiKey_8)) appendDigit("8");
    ImGui::SameLine();
    if (ImGui::Button("9", buttonSize) || ImGui::IsKeyPressed(ImGuiKey_9)) appendDigit("9");
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.3f, 0.3f, 0.5f, 1.0f));
    if (ImGui::Button("/", buttonSize) || ImGui::IsKeyPressed(ImGuiKey_Slash)) setOperation('/');
    ImGui::PopStyleColor();
    
    // Row 2: 4 5 6 *
    if (ImGui::Button("4", buttonSize) || ImGui::IsKeyPressed(ImGuiKey_4)) appendDigit("4");
    ImGui::SameLine();
    if (ImGui::Button("5", buttonSize) || ImGui::IsKeyPressed(ImGuiKey_5)) appendDigit("5");
    ImGui::SameLine();
    if (ImGui::Button("6", buttonSize) || ImGui::IsKeyPressed(ImGuiKey_6)) appendDigit("6");
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.3f, 0.3f, 0.5f, 1.0f));
    if (ImGui::Button("*", buttonSize) || ImGui::IsKeyPressed(ImGuiKey_K)) setOperation('*');
    ImGui::PopStyleColor();
    
    // Row 3: 1 2 3 -
    if (ImGui::Button("1", buttonSize) || ImGui::IsKeyPressed(ImGuiKey_1)) appendDigit("1");
    ImGui::SameLine();
    if (ImGui::Button("2", buttonSize) || ImGui::IsKeyPressed(ImGuiKey_2)) appendDigit("2");
    ImGui::SameLine();
    if (ImGui::Button("3", buttonSize) || ImGui::IsKeyPressed(ImGuiKey_3)) appendDigit("3");
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.3f, 0.3f, 0.5f, 1.0f));
    if (ImGui::Button("-", buttonSize) || ImGui::IsKeyPressed(ImGuiKey_Minus)) setOperation('-');
    ImGui::PopStyleColor();
    
    // Row 4: +/- 0 . +
    if (ImGui::Button("+/-", buttonSize)) negate();
    ImGui::SameLine();
    if (ImGui::Button("0", buttonSize) || ImGui::IsKeyPressed(ImGuiKey_0)) appendDigit("0");
    ImGui::SameLine();
    if (ImGui::Button(".", buttonSize) || ImGui::IsKeyPressed(ImGuiKey_Period)) addDecimalPoint();
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.3f, 0.3f, 0.5f, 1.0f));
    if (ImGui::Button("+", buttonSize) || ImGui::IsKeyPressed(ImGuiKey_Equal)) setOperation('+');
    ImGui::PopStyleColor();
    
    // Row 5: = (wide button)
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.5f, 0.2f, 1.0f));
    if (ImGui::Button("==", ImVec2(260, 40)) || ImGui::IsKeyPressed(ImGuiKey_Enter)) calculate();
    ImGui::PopStyleColor();

    // History window
    if (showHistory && !history.empty()) {
        ImGui::Separator();
        ImGui::Text("History:");
        ImGui::BeginChild("History", ImVec2(0, 100), true);
        for (auto it = history.rbegin(); it != history.rend(); ++it) {
            ImGui::Text("%s = %s", it->expression.c_str(), it->result.c_str());
        }
        ImGui::EndChild();
    }
    
    // Memory indicator
    if (showMemory && memory != 0) {
        ImGui::Separator();
        ImGui::Text("Memory: %.2f", memory);
    }
    
    ImGui::End();

}

void Calculator::appendDigit(const std::string& digit) {
    if (waitingForOperand) {
        display = digit;
        waitingForOperand = false;
    } else {
        if (display == "0") {
            display = digit;
        } else {
            display += digit;
        }
    }
    currentValue = std::stod(display);
}

void Calculator::setOperation(char op) {
    if (pendingOperation != '\0' && !waitingForOperand) {
        calculate();
    }
    
    storedValue = std::stod(display);
    pendingOperation = op;
    waitingForOperand = true;
    
    previousDisplay = display + " " + op;
}

void Calculator::calculate() {
    if (pendingOperation == '\0') return;
    
    double result;
    double currentVal = std::stod(display);
    
    if (performOperation(pendingOperation, storedValue, currentVal, result)) {
        std::ostringstream oss;
        oss << storedValue << " " << pendingOperation << " " << currentVal;
        
        display = std::to_string(result);
        // Clean up trailing zeros
        display.erase(display.find_last_not_of('0') + 1, std::string::npos);
        if (display.back() == '.') display.pop_back();
        
        addToHistory(oss.str(), display);
        
        currentValue = result;
        storedValue = result;
        pendingOperation = '\0';
        waitingForOperand = true;
        previousDisplay = "";
    }
}

bool Calculator::performOperation(char op, double val1, double val2, double& result) {
    switch(op) {
        case '+': result = val1 + val2; return true;
        case '-': result = val1 - val2; return true;
        case '*': result = val1 * val2; return true;
        case '/': 
            if (val2 == 0) {
                display = "Error: Div by 0";
                return false;
            }
            result = val1 / val2; 
            return true;
        case '^': result = std::pow(val1, val2); return true;
        default: return false;
    }
}

void Calculator::clear() {
    display = "0";
    previousDisplay = "";
    currentValue = 0;
    storedValue = 0;
    pendingOperation = '\0';
    waitingForOperand = true;
}

void Calculator::clearEntry() {
    display = "0";
    currentValue = 0;
    waitingForOperand = true;
}

void Calculator::backspace() {
    if (display.length() > 1) {
        display.pop_back();
    } else {
        display = "0";
    }
    currentValue = std::stod(display);
}

void Calculator::addDecimalPoint() {
    if (waitingForOperand) {
        display = "0.";
        waitingForOperand = false;
    } else if (display.find('.') == std::string::npos) {
        display += '.';
    }
}

void Calculator::negate() {
    double val = std::stod(display);
    val = -val;
    display = std::to_string(val);
    currentValue = val;
}

void Calculator::memoryClear() { memory = 0; }
void Calculator::memoryRecall() { 
    display = std::to_string(memory);
    waitingForOperand = true;
}
void Calculator::memoryStore() { memory = std::stod(display); }
void Calculator::memoryAdd() { memory += std::stod(display); }
void Calculator::memorySubtract() { memory -= std::stod(display); }

void Calculator::calculateSin() {
    double val = std::stod(display);
    val = std::sin(val * M_PI / 180.0);  // Convert to radians
    updateDisplay(std::to_string(val));
}

void Calculator::calculateCos() {
    double val = std::stod(display);
    val = std::cos(val * M_PI / 180.0);
    updateDisplay(std::to_string(val));
}

void Calculator::calculateTan() {
    double val = std::stod(display);
    val = std::tan(val * M_PI / 180.0);
    updateDisplay(std::to_string(val));
}

void Calculator::calculateLog() {
    double val = std::stod(display);
    if (val <= 0) {
        display = "Error";
        return;
    }
    val = std::log10(val);
    updateDisplay(std::to_string(val));
}

void Calculator::calculateLn() {
    double val = std::stod(display);
    if (val <= 0) {
        display = "Error";
        return;
    }
    val = std::log(val);
    updateDisplay(std::to_string(val));
}

void Calculator::calculateSqrt() {
    double val = std::stod(display);
    if (val < 0) {
        display = "Error";
        return;
    }
    val = std::sqrt(val);
    updateDisplay(std::to_string(val));
}

void Calculator::calculateReciprocal() {
    double val = std::stod(display);
    if (val == 0) {
        display = "Error: Div by 0";
        return;
    }
    val = 1.0 / val;
    updateDisplay(std::to_string(val));
}

void Calculator::updateDisplay(const std::string& value) {
    display = value;
    // Clean up display
    if (display.find('.') != std::string::npos) {
        display.erase(display.find_last_not_of('0') + 1, std::string::npos);
        if (display.back() == '.') display.pop_back();
    }
}

void Calculator::addToHistory(const std::string& expr, const std::string& result) {
    history.push_back({expr, result});
    if (history.size() > 50) {  // Keep last 50 items
        history.erase(history.begin());
    }
}

void Calculator::toggleScientific() {
    showScientific = !showScientific;
}

void Calculator::toggleHistory() {
    showHistory = !showHistory;
}

void Calculator::toggleMemory() {
    showMemory = !showMemory;
}
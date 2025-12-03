#include "css_compressor.h"
#include <cctype>
#include <algorithm>

using namespace std;

bool CSSCompressor::isWhitespace(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f';
}

bool CSSCompressor::isHexDigit(char c) {
    return isxdigit(static_cast<unsigned char>(c));
}

string CSSCompressor::trimWhitespace(const string &s) {
    size_t start = s.find_first_not_of(" \t\n\r\f");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\n\r\f");
    return s.substr(start, end - start + 1);
}

string CSSCompressor::optimizeZeroUnit(const string &value) {
    if (value == "0" || value == "0.0") return "0";
    
    size_t zeroPos = value.find("0");
    if (zeroPos != string::npos && zeroPos == 0) {
        if (value.size() > 1 && !isdigit(static_cast<unsigned char>(value[1]))) {
            return "0";
        }
    }
    
    return value;
}

string CSSCompressor::optimizeDecimal(const string &value) {
    if (value.empty()) return value;
    
    size_t dotPos = value.find('.');
    if (dotPos != string::npos && dotPos > 0 && value[dotPos - 1] == '0') {
        if (value.size() > dotPos + 1 && isdigit(static_cast<unsigned char>(value[dotPos + 1]))) {
            return value.substr(dotPos);
        }
    }
    
    return value;
}

string CSSCompressor::optimizeHexColor(const string &value) {
    if (value.size() != 7 || value[0] != '#') return value;
    
    if (value[1] == value[2] && value[3] == value[4] && value[5] == value[6]) {
        return string("#") + value[1] + value[3] + value[5];
    }
    
    return value;
}

string CSSCompressor::optimizeValue(const string &value) {
    string optimized = value;
    optimized = optimizeZeroUnit(optimized);
    optimized = optimizeDecimal(optimized);
    optimized = optimizeHexColor(optimized);
    return optimized;
}

void CSSCompressor::skipWhitespace() {
    while (pos < len && isWhitespace(input[pos])) {
        pos++;
    }
}

void CSSCompressor::processMultiComment() {
    while (pos < len) {
        if (input[pos] == '*' && pos + 1 < len && input[pos + 1] == '/') {
            pos += 2;
            currentState = previousState;
            break;
        }
        pos++;
    }
}

void CSSCompressor::processString(char quote) {
    output += quote;
    pos++;
    
    while (pos < len) {
        if (input[pos] == '\\' && pos + 1 < len) {
            output += input[pos];
            output += input[pos + 1];
            pos += 2;
        } else if (input[pos] == quote) {
            output += quote;
            pos++;
            currentState = STATE_NORMAL;
            break;
        } else {
            output += input[pos];
            pos++;
        }
    }
}

void CSSCompressor::processCalc() {
    output += "calc(";
    pos += 5;
    calcDepth = 1;
    insideCalc = true;
    currentState = STATE_CALC;
}

void CSSCompressor::processCalcContent() {
    while (pos < len && calcDepth > 0) {
        if (input[pos] == '(') {
            calcDepth++;
            output += input[pos];
            pos++;
        } else if (input[pos] == ')') {
            calcDepth--;
            if (calcDepth == 0) {
                output += input[pos];
                pos++;
                insideCalc = false;
                currentState = STATE_NORMAL;
                break;
            }
            output += input[pos];
            pos++;
        } else if (input[pos] == '+' || input[pos] == '-') {
            if (pos > 0 && !isWhitespace(input[pos - 1])) {
                output += ' ';
            }
            output += input[pos];
            pos++;
            if (pos < len && !isWhitespace(input[pos])) {
                output += ' ';
            }
        } else if (isWhitespace(input[pos])) {
            output += ' ';
            pos++;
            skipWhitespace();
        } else {
            output += input[pos];
            pos++;
        }
    }
}

void CSSCompressor::processNormal() {
    while (pos < len) {
        if (input[pos] == '/' && pos + 1 < len && input[pos + 1] == '*') {
            previousState = currentState;
            currentState = STATE_MULTI_COMMENT;
            pos += 2;
            processMultiComment();
        } else if (input[pos] == '"') {
            currentState = STATE_DOUBLE_QUOTE;
            processString('"');
        } else if (input[pos] == '\'') {
            currentState = STATE_SINGLE_QUOTE;
            processString('\'');
        } else if (pos + 4 < len && input.substr(pos, 5) == "calc(") {
            processCalc();
        } else if (isWhitespace(input[pos])) {
            if (!output.empty() && !isWhitespace(output.back())) {
                output += ' ';
            }
            pos++;
            skipWhitespace();
        } else if (input[pos] == '{') {
            if (!output.empty() && output.back() != ' ') {
                output += ' ';
            }
            output += '{';
            pos++;
            if (pos < len && !isWhitespace(input[pos])) {
                output += ' ';
            }
        } else if (input[pos] == '}') {
            if (!output.empty() && output.back() == ' ') {
                output.pop_back();
            }
            output += '}';
            pos++;
            if (pos < len && !isWhitespace(input[pos])) {
                output += ' ';
            }
        } else if (input[pos] == ':') {
            if (!output.empty() && output.back() == ' ') {
                output.pop_back();
            }
            output += ':';
            pos++;
            if (pos < len && !isWhitespace(input[pos])) {
                output += ' ';
            }
        } else if (input[pos] == ';') {
            if (!output.empty() && output.back() == ' ') {
                output.pop_back();
            }
            output += ';';
            pos++;
            if (pos < len && !isWhitespace(input[pos])) {
                output += ' ';
            }
        } else if (input[pos] == ',') {
            if (!output.empty() && output.back() == ' ') {
                output.pop_back();
            }
            output += ',';
            pos++;
            if (pos < len && !isWhitespace(input[pos])) {
                output += ' ';
            }
        } else {
            output += input[pos];
            pos++;
        }
    }
}

void CSSCompressor::removeTrailingSemicolon() {
    size_t i = output.size() - 1;
    while (i > 0 && output[i] == ' ') {
        i--;
    }
    
    while (i > 0) {
        if (output[i] == '}') {
            size_t j = i - 1;
            while (j > 0 && output[j] == ' ') {
                j--;
            }
            if (j >= 0 && output[j] == ';') {
                output.erase(j, 1);
            }
        }
        i--;
    }
}

void CSSCompressor::optimizeValues() {
    string optimized;
    size_t i = 0;
    
    while (i < output.size()) {
        if (output[i] == ':' && i + 1 < output.size()) {
            optimized += ':';
            i++;
            
            if (i < output.size() && output[i] == ' ') {
                optimized += ' ';
                i++;
            }
            
            size_t start = i;
            while (i < output.size() && output[i] != ';' && output[i] != '}') {
                i++;
            }
            
            string value = output.substr(start, i - start);
            optimized += optimizeValue(value);
        } else {
            optimized += output[i];
            i++;
        }
    }
    
    output = optimized;
}

CSSCompressor::CSSCompressor(const string &css) : input(css), currentState(STATE_NORMAL), previousState(STATE_NORMAL), pos(0), len(css.size()), insideCalc(false), calcDepth(0) {}

string CSSCompressor::compress() {
    output.clear();
    pos = 0;
    currentState = STATE_NORMAL;
    insideCalc = false;
    calcDepth = 0;

    string trimmed = trimWhitespace(input);
    input = trimmed;
    len = input.size();

    while (pos < len) {
        switch (currentState) {
            case STATE_NORMAL:
                processNormal();
                break;
            case STATE_SINGLE_QUOTE:
                processString('\'');
                break;
            case STATE_DOUBLE_QUOTE:
                processString('"');
                break;
            case STATE_MULTI_COMMENT:
                processMultiComment();
                break;
            case STATE_CALC:
                processCalcContent();
                break;
        }
    }

    removeTrailingSemicolon();
    optimizeValues();

    output = trimWhitespace(output);
    
    size_t pos = 0;
    while (pos < output.size()) {
        if (output[pos] == ' ' && pos + 1 < output.size() && output[pos + 1] == ' ') {
            output.erase(pos, 1);
        } else {
            pos++;
        }
    }

    return output;
}
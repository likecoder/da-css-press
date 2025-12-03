#ifndef CSS_COMPRESSOR_H
#define CSS_COMPRESSOR_H

#include <string>

using namespace std;

enum State {
    STATE_NORMAL,
    STATE_SINGLE_QUOTE,
    STATE_DOUBLE_QUOTE,
    STATE_MULTI_COMMENT,
    STATE_CALC
};

class CSSCompressor {
private:
    string input;
    string output;
    State currentState;
    State previousState;
    size_t pos;
    size_t len;
    bool insideCalc;
    int calcDepth;

    bool isWhitespace(char c);
    bool isHexDigit(char c);
    string trimWhitespace(const string &s);
    string optimizeZeroUnit(const string &value);
    string optimizeDecimal(const string &value);
    string optimizeHexColor(const string &value);
    string optimizeValue(const string &value);
    void skipWhitespace();
    void processMultiComment();
    void processString(char quote);
    void processCalc();
    void processCalcContent();
    void processNormal();
    void removeTrailingSemicolon();
    void optimizeValues();

public:
    CSSCompressor(const string &css);
    string compress();
};

#endif
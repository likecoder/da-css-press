#include "css_minifier.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

CssMinifier::CssMinifier() : state(State::TEXT), last_char('\0'), next_char('\0'), in_calc(false) {}

string CssMinifier::minify(const string& css) {
    if (css.empty()) return "";

    stringstream output;
    size_t length = css.size();
    last_char = '\0';
    next_char = css[0];

    for (size_t i = 0; i < length; ++i) {
        char current = css[i];
        if (i + 1 < length) {
            next_char = css[i + 1];
        } else {
            next_char = '\0';
        }

        process_char(current, output);
        last_char = current;
    }

    string result = output.str();
    trim(result);
    return result;
}

void CssMinifier::process_char(char current, stringstream& output) {
    switch (state) {
        case State::TEXT:
            process_text_state(current, output);
            break;
        case State::SINGLE_QUOTE:
            process_single_quote_state(current, output);
            break;
        case State::DOUBLE_QUOTE:
            process_double_quote_state(current, output);
            break;
        case State::COMMENT_START:
            process_comment_start_state(current, output);
            break;
        case State::COMMENT:
            process_comment_state(current, output);
            break;
        case State::COMMENT_END:
            process_comment_end_state(current, output);
            break;
    }
}

void CssMinifier::process_text_state(char current, stringstream& output) {
    if (current == '/' && next_char == '*') {
        state = State::COMMENT_START;
        return;
    }

    if (current == '\'' && !is_escaped(last_char)) {
        state = State::SINGLE_QUOTE;
        output << current;
        return;
    }

    if (current == '"' && !is_escaped(last_char)) {
        state = State::DOUBLE_QUOTE;
        output << current;
        return;
    }

    if (isspace(current)) {
        handle_whitespace(output);
        return;
    }

    if (current == '(' && !is_escaped(last_char)) {
        handle_opening_parenthesis(current, output);
        return;
    }

    if (current == ')' && !is_escaped(last_char)) {
        handle_closing_parenthesis(current, output);
        return;
    }

    if (current == '+' || current == '-') {
        handle_plus_minus(current, output);
        return;
    }

    if (is_delimiter(current)) {
        handle_delimiter(current, output);
        return;
    }

    if (current == '0' && is_zero_to_remove(current, last_char, next_char)) {
        handle_zero_removal(current, output);
        return;
    }

    if (current == '.' && is_leading_zero_to_remove(last_char, next_char)) {
        handle_leading_zero_removal(current, output);
        return;
    }

    if (current == '#' && is_hex_color(next_char)) {
        handle_hex_color(current, output);
        return;
    }

    output << current;
}

void CssMinifier::process_single_quote_state(char current, stringstream& output) {
    output << current;
    if (current == '\'' && !is_escaped(last_char)) {
        state = State::TEXT;
    }
}

void CssMinifier::process_double_quote_state(char current, stringstream& output) {
    output << current;
    if (current == '"' && !is_escaped(last_char)) {
        state = State::TEXT;
    }
}

void CssMinifier::process_comment_start_state(char current, stringstream& output) {
    if (current == '*' && next_char == '/') {
        state = State::COMMENT_END;
    } else {
        state = State::COMMENT;
    }
}

void CssMinifier::process_comment_state(char current, stringstream& output) {
    if (current == '*' && next_char == '/') {
        state = State::COMMENT_END;
    }
}

void CssMinifier::process_comment_end_state(char current, stringstream& output) {
    state = State::TEXT;
}

bool CssMinifier::is_escaped(char prev) const {
    return prev == '\\';
}

bool CssMinifier::is_delimiter(char c) const {
    return c == '{' || c == '}' || c == ':' || c == ';' || c == ',' || c == ']';
}

void CssMinifier::handle_whitespace(stringstream& output) {
    if (!output.str().empty() && !isspace(output.str().back()) && !is_delimiter(output.str().back())) {
        if (next_char != '\0' && !isspace(next_char) && !is_delimiter(next_char)) {
            output << ' ';
        }
    }
}

void CssMinifier::handle_opening_parenthesis(char current, stringstream& output) {
    if (!output.str().empty() && output.str().back() == 'c' && is_calc_function(output.str())) {
        in_calc = true;
    }
    output << current;
}

void CssMinifier::handle_closing_parenthesis(char current, stringstream& output) {
    if (in_calc) {
        in_calc = false;
    }
    output << current;
}

void CssMinifier::handle_plus_minus(char current, stringstream& output) {
    if (in_calc) {
        if (!output.str().empty() && output.str().back() != ' ') {
            output << ' ';
        }
        output << current;
        if (next_char != '\0' && next_char != ' ') {
            output << ' ';
        }
    } else {
        output << current;
    }
}

void CssMinifier::handle_delimiter(char current, stringstream& output) {
    if (!output.str().empty() && isspace(output.str().back())) {
        output.str(output.str().substr(0, output.str().size() - 1));
    }
    if (current == '}' && !output.str().empty() && output.str().back() == ';') {
        output.str(output.str().substr(0, output.str().size() - 1));
    }
    output << current;
    if (next_char != '\0' && isspace(next_char)) {
        return;
    }
    if (current == '{' || current == '}' || current == ',' || current == ']') {
        if (next_char != '\0' && !is_delimiter(next_char) && !isspace(next_char)) {
            output << ' ';
        }
    }
}

bool CssMinifier::is_zero_to_remove(char current, char prev, char next) const {
    if (current != '0') return false;
    if (prev != '\0' && !isspace(prev) && prev != ':' && prev != '(' && prev != ',') return false;
    if (next == '\0' || isspace(next) || is_delimiter(next) || next == ')' || next == ']') return true;
    if (next == '.' && (next_char + 1 == '\0' || isdigit(next_char + 1))) return true;
    return false;
}

void CssMinifier::handle_zero_removal(char current, stringstream& output) {
    if (next_char == '.' && (next_char + 1 == '\0' || isdigit(next_char + 1))) {
        output << current;
    }
}

bool CssMinifier::is_leading_zero_to_remove(char prev, char next) const {
    if (prev == '\0' || !isspace(prev) && prev != ':' && prev != '(' && prev != ',') return false;
    return isdigit(next);
}

void CssMinifier::handle_leading_zero_removal(char current, stringstream& output) {
    output << current;
}

bool CssMinifier::is_hex_color(char next) const {
    return isxdigit(next);
}

void CssMinifier::handle_hex_color(char current, stringstream& output) {
    output << current;
    string hex_chars;
    for (int i = 0; i < 6; ++i) {
        char c = next_char + i;
        if (isxdigit(c)) {
            hex_chars += tolower(c);
        } else {
            break;
        }
    }
    if (hex_chars.size() == 6 && can_shorten_hex(hex_chars)) {
        output << hex_chars[0] << hex_chars[2] << hex_chars[4];
    } else {
        output << hex_chars;
    }
}

bool CssMinifier::can_shorten_hex(const string& hex) const {
    if (hex.size() != 6) return false;
    return hex[0] == hex[1] && hex[2] == hex[3] && hex[4] == hex[5];
}

bool CssMinifier::is_calc_function(const string& str) const {
    if (str.size() < 4) return false;
    size_t pos = str.size() - 4;
    return str.substr(pos) == "calc";
}

void CssMinifier::trim(string& str) const {
    size_t start = str.find_first_not_of(" \t\n\r");
    size_t end = str.find_last_not_of(" \t\n\r");
    if (start == string::npos || end == string::npos) {
        str = "";
    } else {
        str = str.substr(start, end - start + 1);
    }
}
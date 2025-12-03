#ifndef CSS_MINIFIER_H
#define CSS_MINIFIER_H

#include <string>
#include <sstream>

class CssMinifier {
private:
    enum class State {
        TEXT,
        SINGLE_QUOTE,
        DOUBLE_QUOTE,
        COMMENT_START,
        COMMENT,
        COMMENT_END
    };

    State state;
    char last_char;
    char next_char;
    bool in_calc;

    void process_char(char current, std::stringstream& output);
    void process_text_state(char current, std::stringstream& output);
    void process_single_quote_state(char current, std::stringstream& output);
    void process_double_quote_state(char current, std::stringstream& output);
    void process_comment_start_state(char current, std::stringstream& output);
    void process_comment_state(char current, std::stringstream& output);
    void process_comment_end_state(char current, std::stringstream& output);

    bool is_escaped(char prev) const;
    bool is_delimiter(char c) const;
    void handle_whitespace(std::stringstream& output);
    void handle_opening_parenthesis(char current, std::stringstream& output);
    void handle_closing_parenthesis(char current, std::stringstream& output);
    void handle_plus_minus(char current, std::stringstream& output);
    void handle_delimiter(char current, std::stringstream& output);
    bool is_zero_to_remove(char current, char prev, char next) const;
    void handle_zero_removal(char current, std::stringstream& output);
    bool is_leading_zero_to_remove(char prev, char next) const;
    void handle_leading_zero_removal(char current, std::stringstream& output);
    bool is_hex_color(char next) const;
    void handle_hex_color(char current, std::stringstream& output);
    bool can_shorten_hex(const std::string& hex) const;
    bool is_calc_function(const std::string& str) const;
    void trim(std::string& str) const;

public:
    CssMinifier();
    std::string minify(const std::string& css);
};

#endif // CSS_MINIFIER_H
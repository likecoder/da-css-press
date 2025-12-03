#ifndef CSS_COMPRESSOR_H
#define CSS_COMPRESSOR_H

#include <string>

class CSSCompressor {
public:
    CSSCompressor();
    ~CSSCompressor();
    
    std::string compress(const std::string& css);
    
private:
    enum State {
        STATE_NORMAL,
        STATE_SINGLE_QUOTE,
        STATE_DOUBLE_QUOTE,
        STATE_COMMENT,
        STATE_COMMENT_END,
        STATE_CALC
    };
    
    State current_state_;
    State previous_state_;
    std::string output_;
    std::string buffer_;
    bool need_space_;
    bool in_property_block_;
    int calc_parentheses_;
    
    void reset();
    void process_char(char c);
    void process_normal(char c);
    void process_single_quote(char c);
    void process_double_quote(char c);
    void process_comment(char c);
    void process_comment_end(char c);
    void process_calc(char c);
    
    void add_char(char c);
    void add_space();
    
    // 辅助函数
    bool is_whitespace(char c);
    bool is_separator(char c);
    bool is_numeric(char c);
    bool is_hex(char c);
    
    // 优化函数
    void optimize_zero_units();
    void optimize_decimals();
    void optimize_hex_colors();
};

#endif // CSS_COMPRESSOR_H
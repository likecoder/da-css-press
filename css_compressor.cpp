#include "css_compressor.h"
#include <algorithm>
#include <cctype>
#include <string>

CSSCompressor::CSSCompressor() : 
    current_state_(STATE_NORMAL),
    previous_state_(STATE_NORMAL),
    need_space_(false),
    in_property_block_(false),
    calc_parentheses_(0)
{}

CSSCompressor::~CSSCompressor() {}

std::string CSSCompressor::compress(const std::string& css) {
    reset();
    
    for (char c : css) {
        process_char(c);
    }
    
    // 移除最后一个分号
    if (!output_.empty() && output_.back() == ';') {
        output_.pop_back();
    }
    
    // 应用优化
    optimize_zero_units();
    optimize_decimals();
    optimize_hex_colors();
    
    return output_;
}

void CSSCompressor::reset() {
    current_state_ = STATE_NORMAL;
    previous_state_ = STATE_NORMAL;
    output_.clear();
    buffer_.clear();
    need_space_ = false;
    in_property_block_ = false;
    calc_parentheses_ = 0;
}

void CSSCompressor::process_char(char c) {
    switch (current_state_) {
        case STATE_NORMAL:
            process_normal(c);
            break;
        case STATE_SINGLE_QUOTE:
            process_single_quote(c);
            break;
        case STATE_DOUBLE_QUOTE:
            process_double_quote(c);
            break;
        case STATE_COMMENT:
            process_comment(c);
            break;
        case STATE_COMMENT_END:
            process_comment_end(c);
            break;
        case STATE_CALC:
            process_calc(c);
            break;
    }
}

void CSSCompressor::process_normal(char c) {
    if (c == '\'') {
        current_state_ = STATE_SINGLE_QUOTE;
        add_char(c);
    } else if (c == '"') {
        current_state_ = STATE_DOUBLE_QUOTE;
        add_char(c);
    } else if (c == '/' && !output_.empty() && output_.back() == '*') {
        // 修复：如果output_以*结尾，说明这是/*的开始
        output_.pop_back();
        current_state_ = STATE_COMMENT;
    } else if (c == '/' && !buffer_.empty() && buffer_.back() == '*') {
        // 缓冲区中以*结尾，说明这是/*的开始
        buffer_.pop_back();
        current_state_ = STATE_COMMENT;
    } else if (c == '/' && !output_.empty() && output_.back() == '/') {
        // 单行注释
        output_.pop_back();
    } else if (c == 'c' && !buffer_.empty() && buffer_.back() == 'a' && 
               output_.size() >= 2 && output_.substr(output_.size() - 2) == "lc") {
        // 检测到calc(
        previous_state_ = STATE_NORMAL;
        current_state_ = STATE_CALC;
        calc_parentheses_ = 1;
        add_char(c);
    } else if (is_whitespace(c)) {
        need_space_ = true;
    } else if (is_separator(c)) {
        process_separator(c);
    } else {
        if (need_space_) {
            add_space();
            need_space_ = false;
        }
        add_char(c);
    }
}

void CSSCompressor::process_separator(char c) {
    // 移除分隔符前后的空格
    if (need_space_) {
        need_space_ = false;
    }
    if (!output_.empty() && is_whitespace(output_.back())) {
        output_.pop_back();
    }
    
    // 处理特殊情况
    if (c == '{') {
        in_property_block_ = true;
    } else if (c == '}') {
        in_property_block_ = false;
        // 移除属性块中的最后一个分号
        if (!output_.empty() && output_.back() == ';') {
            output_.pop_back();
        }
    }
    
    add_char(c);
}

void CSSCompressor::process_single_quote(char c) {
    add_char(c);
    if (c == '\'') {
        current_state_ = STATE_NORMAL;
    }
}

void CSSCompressor::process_double_quote(char c) {
    add_char(c);
    if (c == '"') {
        current_state_ = STATE_NORMAL;
    }
}

void CSSCompressor::process_comment(char c) {
    if (c == '*') {
        current_state_ = STATE_COMMENT_END;
    }
}

void CSSCompressor::process_comment_end(char c) {
    if (c == '/') {
        current_state_ = STATE_NORMAL;
    } else if (c != '*') {
        current_state_ = STATE_COMMENT;
    }
}

void CSSCompressor::process_calc(char c) {
    add_char(c);
    
    if (c == '(') {
        calc_parentheses_++;
    } else if (c == ')') {
        calc_parentheses_--;
        if (calc_parentheses_ == 0) {
            current_state_ = STATE_NORMAL;
        }
    } else if ((c == '+' || c == '-') && calc_parentheses_ > 0) {
        // 在calc中保留加减运算符两侧的空格
        if (!output_.empty() && output_.back() != ' ') {
            output_.insert(output_.end() - 1, ' ');
        }
        need_space_ = true;
    }
}

void CSSCompressor::add_char(char c) {
    output_.push_back(c);
}

void CSSCompressor::add_space() {
    output_.push_back(' ');
}

bool CSSCompressor::is_whitespace(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f';
}

bool CSSCompressor::is_separator(char c) {
    return c == '{' || c == '}' || c == ':' || c == ';' || c == ',' || c == '(' || c == ')';
}

bool CSSCompressor::is_numeric(char c) {
    return std::isdigit(static_cast<unsigned char>(c)) || c == '.' || c == '+' || c == '-';
}

bool CSSCompressor::is_hex(char c) {
    return std::isdigit(static_cast<unsigned char>(c)) || 
           (std::tolower(static_cast<unsigned char>(c)) >= 'a' && 
            std::tolower(static_cast<unsigned char>(c)) <= 'f');
}

void CSSCompressor::optimize_zero_units() {
    std::string result;
    for (size_t i = 0; i < output_.size(); ++i) {
        if (output_[i] == '0' && i + 1 < output_.size()) {
            char next = output_[i + 1];
            if ((next >= 'a' && next <= 'z') || (next >= 'A' && next <= 'Z')) {
                // 零后面跟着单位，移除单位
                result.push_back('0');
                i++; // 跳过单位的第一个字符
                // 跳过所有后续的单位字符
                while (i + 1 < output_.size()) {
                    char c = output_[i + 1];
                    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '%') {
                        i++;
                    } else {
                        break;
                    }
                }
            } else {
                result.push_back(output_[i]);
            }
        } else {
            result.push_back(output_[i]);
        }
    }
    output_ = result;
}

void CSSCompressor::optimize_decimals() {
    std::string result;
    for (size_t i = 0; i < output_.size(); ++i) {
        if (output_[i] == '0' && i + 1 < output_.size() && output_[i + 1] == '.') {
            // 小于一的小数，去除前导零
            result.push_back('.');
            i++;
        } else {
            result.push_back(output_[i]);
        }
    }
    output_ = result;
}

void CSSCompressor::optimize_hex_colors() {
    std::string result;
    for (size_t i = 0; i < output_.size(); ++i) {
        // 检测#RRGGBB格式
        if (output_[i] == '#' && i + 7 <= output_.size()) {
            std::string hex = output_.substr(i, 7);
            // 检查是否所有字符都是十六进制
            bool is_valid_hex = true;
            for (size_t j = 1; j < hex.size(); ++j) {
                if (!is_hex(hex[j])) {
                    is_valid_hex = false;
                    break;
                }
            }
            if (is_valid_hex) {
                // 检查是否可以简写为#RGB
                if (hex[1] == hex[2] && hex[3] == hex[4] && hex[5] == hex[6]) {
                    result.push_back('#');
                    result.push_back(hex[1]);
                    result.push_back(hex[3]);
                    result.push_back(hex[5]);
                    i += 6; // 跳过剩余的6个字符
                    continue;
                }
            }
        }
        result.push_back(output_[i]);
    }
    output_ = result;
}

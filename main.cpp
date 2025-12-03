#include "css_compressor.h"
#include <iostream>
#include <fstream>
#include <string>

void print_usage() {
    std::cout << "CSS Compressor Tool\n";
    std::cout << "Usage:\n";
    std::cout << "  css-compressor <input_file> [output_file]\n";
    std::cout << "\n";
    std::cout << "Options:\n";
    std::cout << "  input_file   Path to the input CSS file\n";
    std::cout << "  output_file  Path to the output compressed CSS file (optional)\n";
    std::cout << "\n";
    std::cout << "If no output file is specified, the compressed CSS will be printed to stdout.\n";
}

std::string read_file(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open input file: " + filename);
    }
    
    std::string content((std::istreambuf_iterator<char>(file)), 
                         std::istreambuf_iterator<char>());
    
    file.close();
    return content;
}

void write_file(const std::string& filename, const std::string& content) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open output file: " + filename);
    }
    
    file << content;
    file.close();
}

int main(int argc, char* argv[]) {
    try {
        if (argc < 2 || argc > 3) {
            print_usage();
            return 1;
        }
        
        std::string input_file = argv[1];
        std::string output_file;
        
        if (argc == 3) {
            output_file = argv[2];
        }
        
        // 读取输入文件
        std::string css_content = read_file(input_file);
        
        // 压缩CSS
        CSSCompressor compressor;
        std::string compressed_content = compressor.compress(css_content);
        
        // 输出结果
        if (argc == 3) {
            write_file(output_file, compressed_content);
            std::cout << "CSS file compressed successfully: " << output_file << std::endl;
        } else {
            std::cout << compressed_content << std::endl;
        }
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}

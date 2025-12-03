#include "css_minifier.h"
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <stdexcept>

using namespace std;

void print_help() {
    cout << "CSS Press - Efficient CSS Minification Tool\n";
    cout << "Usage:\n";
    cout << "  css-press [options] [input-file]\n\n";
    cout << "Options:\n";
    cout << "  -o, --output <file>   Write output to file instead of stdout\n";
    cout << "  -h, --help            Show this help message\n";
    cout << "  -v, --version         Show version information\n\n";
    cout << "Examples:\n";
    cout << "  css-press style.css\n";
    cout << "  css-press style.css -o style.min.css\n";
    cout << "  cat style.css | css-press\n";
}

void print_version() {
    cout << "CSS Press v1.0.0\n";
    cout << "A fast CSS minifier with advanced optimization features\n";
}

string read_file(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Could not open file: " + filename);
    }
    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

int main(int argc, char* argv[]) {
    string input_file;
    string output_file;

    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            print_help();
            return 0;
        } else if (arg == "-v" || arg == "--version") {
            print_version();
            return 0;
        } else if (arg == "-o" || arg == "--output") {
            if (i + 1 < argc) {
                output_file = argv[++i];
            } else {
                cerr << "Error: -o option requires an argument\n";
                print_help();
                return 1;
            }
        } else if (input_file.empty()) {
            input_file = arg;
        } else {
            cerr << "Error: Unrecognized argument: " << arg << "\n";
            print_help();
            return 1;
        }
    }

    string css_content;
    try {
        if (input_file.empty()) {
            if (cin.rdbuf()->in_avail() == 0) {
                cerr << "Error: No input provided. Use -h for help.\n";
                return 1;
            }
            stringstream buffer;
            buffer << cin.rdbuf();
            css_content = buffer.str();
        } else {
            css_content = read_file(input_file);
        }

        CssMinifier minifier;
        string minified = minifier.minify(css_content);

        if (output_file.empty()) {
            cout << minified;
        } else {
            ofstream outfile(output_file);
            if (!outfile.is_open()) {
                throw runtime_error("Could not write to file: " + output_file);
            }
            outfile << minified;
        }
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
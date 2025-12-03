#include <iostream>
#include <string>
#include "css_compressor.h"

using namespace std;

int main() {
    string css;
    string line;
    
    cout << "请输入CSS代码（输入空行结束）：" << endl;
    while (getline(cin, line)) {
        if (line.empty()) {
            break;
        }
        css += line + "\n";
    }

    CSSCompressor compressor(css);
    string compressed = compressor.compress();

    cout << "\n压缩后的CSS代码：" << endl;
    cout << compressed << endl;

    return 0;
}
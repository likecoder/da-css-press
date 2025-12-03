#include <iostream>
#include <fstream>
#include <string>

// 只包含CSSCompressor类，不包含main函数
#include "src/main.cpp"

using namespace std;

void testCSSCompression() {
    // 读取示例CSS文件
    ifstream file("test/sample.css");
    if (!file.is_open()) {
        cout << "无法打开文件 test/sample.css" << endl;
        return;
    }

    string css((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();

    // 压缩CSS
    CSSCompressor compressor(css);
    string compressed = compressor.compress();

    // 输出结果
    cout << "原始CSS大小: " << css.size() << " 字节" << endl;
    cout << "压缩后CSS大小: " << compressed.size() << " 字节" << endl;
    cout << "压缩率: " << (1.0 - (double)compressed.size() / css.size()) * 100 << "%" << endl;
    cout << endl;
    cout << "压缩后的CSS代码:" << endl;
    cout << compressed << endl;

    // 保存到文件
    ofstream outFile("test/output.min.css");
    if (outFile.is_open()) {
        outFile << compressed;
        outFile.close();
        cout << endl;
        cout << "压缩结果已保存到 test/output.min.css" << endl;
    } else {
        cout << endl;
        cout << "无法保存文件 test/output.min.css" << endl;
    }
}

int main() {
    testCSSCompression();
    return 0;
}
#include <iostream>
#include <fstream>
#include <string>
#include "src/css_compressor.h"

using namespace std;

int main() {
    // 读取测试CSS文件
    ifstream file("test_css.txt");
    if (!file.is_open()) {
        cout << "无法打开测试文件 test_css.txt" << endl;
        return 1;
    }

    string css((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();

    cout << "原始CSS代码：" << endl;
    cout << css << endl;
    cout << "------------------------" << endl;

    // 压缩CSS
    CSSCompressor compressor(css);
    string compressed = compressor.compress();

    cout << "压缩后的CSS代码：" << endl;
    cout << compressed << endl;
    cout << "------------------------" << endl;

    // 计算压缩率
    double originalSize = css.size();
    double compressedSize = compressed.size();
    double compressionRate = 100.0 * (1 - compressedSize / originalSize);

    cout << "原始大小：" << originalSize << " 字节" << endl;
    cout << "压缩后大小：" << compressedSize << " 字节" << endl;
    cout << "压缩率：" << compressionRate << "%" << endl;

    return 0;
}
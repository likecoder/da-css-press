# CSS Press - Efficient CSS Minification Tool

A fast and efficient CSS minification tool written in C++ using a finite state machine algorithm.

## Features

1. **Basic Minification**
   - Remove all comments (single-line and multi-line)
   - Replace multiple whitespace characters with single spaces
   - Trim leading and trailing whitespace

2. **Smart Whitespace Removal**
   - Remove unnecessary whitespace around delimiters ({, }, :, ;, ,)
   - Remove trailing semicolons in property blocks

3. **String Preservation**
   - Accurately track single-quoted and double-quoted strings
   - Preserve whitespace and special characters within strings

4. **Numeric Optimization**
   - Remove units from zero values (e.g., 0px → 0)
   - Remove leading zeros from decimal values (e.g., 0.5 → .5)

5. **Color Optimization**
   - Shorten 6-digit hex colors to 3-digit when possible (e.g., #ffffff → #fff)

6. **Function Handling**
   - Special handling for calc() functions to preserve necessary whitespace around operators
   - Preserve function arguments and syntax

## Build Instructions

### Prerequisites
- CMake 3.10 or higher
- C++17 compatible compiler (GCC, Clang, MSVC)
- Google Test (for testing)

### Building

```bash
mkdir build
cd build
cmake ..
make
```

### Building on Windows

```bash
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019"
cmake --build . --config Release
```

## Usage

### Command Line Interface

```bash
css-press [options] [input-file]
```

### Options

- `-o, --output <file>`: Write output to file instead of stdout
- `-h, --help`: Show help message
- `-v, --version`: Show version information

### Examples

```bash
# Minify a file and output to stdout
css-press style.css

# Minify a file and write to output file
css-press style.css -o style.min.css

# Minify from stdin
cat style.css | css-press

# Minify from stdin and write to file
cat style.css | css-press -o style.min.css
```

## API Usage

```cpp
#include "css_minifier.h"
#include <string>

int main() {
    std::string css = R"(
        body {
            color: #ffffff;
            background: #000000;
            margin: 0px;
            padding: 0px;
        }
    )";

    CssMinifier minifier;
    std::string minified = minifier.minify(css);

    // Output: body{color:#fff;background:#000;margin:0;padding:0}
    std::cout << minified << std::endl;

    return 0;
}
```

## Testing

To run the test suite:

```bash
cd build
make test
```

Or run the test executable directly:

```bash
./tests/css_minifier_test
```

## Algorithm

CSS Press uses a finite state machine (FSM) to process CSS code character by character. This approach ensures efficient and accurate parsing while handling all edge cases including:

- String quoting
- Comment detection
- Function parsing
- Special operator handling (e.g., in calc())

### States

1. **TEXT**: Default state, processing regular CSS code
2. **SINGLE_QUOTE**: Inside single-quoted string
3. **DOUBLE_QUOTE**: Inside double-quoted string
4. **COMMENT_START**: Detected /* comment start
5. **COMMENT**: Inside multi-line comment
6. **COMMENT_END**: Detected */ comment end

## Performance

- Time complexity: O(n) - linear time processing
- Space complexity: O(n) - output buffer
- Handles large CSS files efficiently

## License

MIT License

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

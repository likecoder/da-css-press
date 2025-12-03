#include <gtest/gtest.h>
#include "css_minifier.h"

class CssMinifierTest : public ::testing::Test {
pprotected:
    CssMinifier minifier;
};

TEST_F(CssMinifierTest, BasicMinification) {
    const std::string input = R"(
        body {
            color: red;
            background: blue;
        }
    )";
    const std::string expected = "body{color:red;background:blue}";
    EXPECT_EQ(minifier.minify(input), expected);
}

TEST_F(CssMinifierTest, RemoveComments) {
    const std::string input = R"(
        /* This is a comment */
        body {
            color: red; /* Inline comment */
            /* Multi-line
               comment */
            background: blue;
        }
    )";
    const std::string expected = "body{color:red;background:blue}";
    EXPECT_EQ(minifier.minify(input), expected);
}

TEST_F(CssMinifierTest, PreserveStrings) {
    const std::string input = R"(
        .selector {
            font-family: "Times New Roman";
            content: 'Hello World';
            background: url('image with spaces.jpg');
        }
    )";
    const std::string expected = ".selector{font-family:"Times New Roman";content:'Hello World';background:url('image with spaces.jpg')}";
    EXPECT_EQ(minifier.minify(input), expected);
}

TEST_F(CssMinifierTest, OptimizeNumbers) {
    const std::string input = R"(
        .box {
            margin: 0px 10px 0em 0%;
            padding: 0.5em 0.0em 1.0em;
            width: 0px;
            opacity: 0.5;
        }
    )";
    const std::string expected = ".box{margin:0 10px 0 0;padding:.5em 0 1em;width:0;opacity:.5}";
    EXPECT_EQ(minifier.minify(input), expected);
}

TEST_F(CssMinifierTest, OptimizeHexColors) {
    const std::string input = R"(
        .colors {
            color: #ffffff;
            background: #ff0000;
            border: 1px solid #aabbcc;
            text-shadow: 1px 1px 1px #111111;
        }
    )";
    const std::string expected = ".colors{color:#fff;background:#f00;border:1px solid #abc;text-shadow:1px 1px 1px #111}";
    EXPECT_EQ(minifier.minify(input), expected);
}

TEST_F(CssMinifierTest, PreserveCalcFunctions) {
    const std::string input = R"(
        .container {
            width: calc(100% - 20px);
            height: calc(50vh + 10px);
            margin: calc(2rem - 5px) auto;
        }
    )";
    const std::string expected = ".container{width:calc(100% - 20px);height:calc(50vh + 10px);margin:calc(2rem - 5px) auto}";
    EXPECT_EQ(minifier.minify(input), expected);
}

TEST_F(CssMinifierTest, RemoveTrailingSemicolons) {
    const std::string input = R"(
        .test {
            color: red;
            background: blue;
        }
        .another {
            font-size: 12px;
        }
    )";
    const std::string expected = ".test{color:red;background:blue}.another{font-size:12px}";
    EXPECT_EQ(minifier.minify(input), expected);
}

TEST_F(CssMinifierTest, HandleComplexSelectors) {
    const std::string input = R"(
        .class1, .class2, .class3 {
            property: value;
        }
        #id1 > .child, #id2 + .sibling {
            another: value;
        }
    )";
    const std::string expected = ".class1,.class2,.class3{property:value}#id1>.child,#id2+.sibling{another:value}";
    EXPECT_EQ(minifier.minify(input), expected);
}

TEST_F(CssMinifierTest, PreserveImportant) {
    const std::string input = R"(
        .important {
            color: red !important;
            background: blue ! important;
        }
    )";
    const std::string expected = ".important{color:red!important;background:blue!important}";
    EXPECT_EQ(minifier.minify(input), expected);
}

TEST_F(CssMinifierTest, TrimWhitespace) {
    const std::string input = R"(

        	   .test {
            color: red;
        }

        	
    )";
    const std::string expected = ".test{color:red}";
    EXPECT_EQ(minifier.minify(input), expected);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
#include <gtest/gtest.h>

#include "boolexpr.h"
#include <string>
#include <vector>

TEST(isLinear, linear) {
  std::vector<std::string> testcases;
  testcases.push_back("1");
  testcases.push_back("x1");
  testcases.push_back("~x3");
  testcases.push_back("x1 + x3");
  testcases.push_back("x1 + x2 + 1");

  for (auto const& testcase : testcases) {
    BooleanExpression expr(testcase.c_str());
    EXPECT_EQ(expr.isLinear(), true);
  }
}

TEST(isLinear, notLinear) {
  std::vector<std::string> testcases;
  testcases.push_back("x1 & x2");
  testcases.push_back("x1 > x2");
  testcases.push_back("x1 + x1 & x2");
  testcases.push_back("x1 | x2");
  testcases.push_back("x1 = x2 & ~x3");

  for (auto const& testcase : testcases) {
    BooleanExpression expr(testcase.c_str());
    EXPECT_EQ(expr.isLinear(), false);
  }
}

TEST(isRetainZero, retainZero) {
  std::vector<std::string> testcases;
  testcases.push_back("x1");
  testcases.push_back("x1 v x2");
  testcases.push_back("x1 & x2");
  testcases.push_back("x1 + x2");
  testcases.push_back("x1 + (x2 & ~x3)");

  for (auto const& testcase : testcases) {
    BooleanExpression expr(testcase.c_str());
    EXPECT_EQ(expr.isRetainZero(), true);
  }
}

TEST(isRetainZero, notRetainZero) {
  std::vector<std::string> testcases;
  testcases.push_back("~x1");
  testcases.push_back("x1 v ~x2");
  testcases.push_back("x1 | x2");
  testcases.push_back("~x1 + x2");
  testcases.push_back("x1 + (x2 v ~x3)");

  for (auto const& testcase : testcases) {
    BooleanExpression expr(testcase.c_str());
    EXPECT_EQ(expr.isRetainZero(), false);
  }
}

TEST(isRetainOne, retainOne) {
  std::vector<std::string> testcases;
  testcases.push_back("x1");
  testcases.push_back("x1 v ~x2");
  testcases.push_back("x1 v x2");
  testcases.push_back("x1 & x2");
  testcases.push_back("x1 + ~x2");

  for (auto const& testcase : testcases) {
    BooleanExpression expr(testcase.c_str());
    EXPECT_EQ(expr.isRetainOne(), true);
  }
}

TEST(isRetainOne, notRetainOne) {
  std::vector<std::string> testcases;
  testcases.push_back("~x1");
  testcases.push_back("x1 & ~x2");
  testcases.push_back("x1 + x2");
  testcases.push_back("x1 | x2");
  testcases.push_back("x1 ^ x2");

  for (auto const& testcase : testcases) {
    BooleanExpression expr(testcase.c_str());
    EXPECT_EQ(expr.isRetainOne(), false);
  }
}

TEST(isMonotonous, monotonous) {
  std::vector<std::string> testcases;
  testcases.push_back("x1");
  testcases.push_back("x1 & x2");
  testcases.push_back("x1 v x2");
  testcases.push_back("~(x1 | x2)");
  testcases.push_back("~(x1 > ~x2)");

  for (auto const& testcase : testcases) {
    BooleanExpression expr(testcase.c_str());
    EXPECT_EQ(expr.isMonotonous(), true);
  }
}

TEST(isMonotonous, notMonotonous) {
  std::vector<std::string> testcases;
  testcases.push_back("~x1");
  testcases.push_back("x1 & ~x2");
  testcases.push_back("~x1 v x2");
  testcases.push_back("x1 | x2");
  testcases.push_back("x1 > x2");

  for (auto const& testcase : testcases) {
    BooleanExpression expr(testcase.c_str());
    EXPECT_EQ(expr.isMonotonous(), false);
  }
}

TEST(isSelfSame, selfSame) {
  std::vector<std::string> testcases;
  testcases.push_back("x1");
  testcases.push_back("~x3");
  testcases.push_back("(x1 & x2) v (x1 & x3) v (x2 & x3)");

  for (auto const& testcase : testcases) {
    BooleanExpression expr(testcase.c_str());
    EXPECT_EQ(expr.isSelfSame(), true);
  }
}

TEST(isSelfSame, notSelfSame) {
  std::vector<std::string> testcases;
  testcases.push_back("x1 & x2");
  testcases.push_back("x1 v ~x3");
  testcases.push_back("x1 | x2");
  testcases.push_back("x1 > ~x2");
  testcases.push_back("x1 + x2");

  for (auto const& testcase : testcases) {
    BooleanExpression expr(testcase.c_str());
    EXPECT_EQ(expr.isSelfSame(), false);
  }
}

struct TestCase {
  std::string in;
  std::string out;
};

TEST(correctness, cnf) {
  std::vector<TestCase> testcases;
  testcases.push_back(TestCase{"x1", "(x1)"});
  testcases.push_back(TestCase{"x1 & x2", "(x1 v x2) & (x1 v ~x2) & (~x1 v x2)"});
  testcases.push_back(TestCase{"x1 + x2", "(x1 v x2) & (~x1 v ~x2)"});
  testcases.push_back(TestCase{"x1 > ~x2", "(~x1 v ~x2)"});
  testcases.push_back(TestCase{"x1 = x2", "(x1 v ~x2) & (~x1 v x2)"});

  for (auto const& testcase : testcases) {
    BooleanExpression expr(testcase.in.c_str());
    EXPECT_EQ(expr.cnf(), testcase.out);
  }
}

TEST(correctness, dnf) {
  std::vector<TestCase> testcases;
  testcases.push_back(TestCase{"x1", "(x1)"});
  testcases.push_back(TestCase{"x1 v x2", "(~x1 & x2) v (x1 & ~x2) v (x1 & x2)"});
  testcases.push_back(TestCase{"x1 + x2", "(~x1 & x2) v (x1 & ~x2)"});
  testcases.push_back(TestCase{"x1 > ~x2", "(~x1 & ~x2) v (~x1 & x2) v (x1 & ~x2)"});
  testcases.push_back(TestCase{"x1 = x2", "(~x1 & ~x2) v (x1 & x2)"});

  for (auto const& testcase : testcases) {
    BooleanExpression expr(testcase.in.c_str());
    EXPECT_EQ(expr.dnf(), testcase.out);
  }
}

TEST(correctness, zhegalkin) {
  std::vector<TestCase> testcases;
  testcases.push_back(TestCase{"x1", "(x1)"});
  testcases.push_back(TestCase{"x1 v x2", "(x2) + (x1) + (x1 & x2)"});
  testcases.push_back(TestCase{"x1 + x2", "(x2) + (x1)"});
  testcases.push_back(TestCase{"x1 > x2", "1 + (x1) + (x1 & x2)"});
  testcases.push_back(TestCase{"x1 = x2", "1 + (x2) + (x1)"});

  for (auto const& testcase : testcases) {
    BooleanExpression expr(testcase.in.c_str());
    EXPECT_EQ(expr.zhegalkin(), testcase.out);
  }
}

struct TestCaseIsFullSystem {
  std::vector<std::string> in;
  bool out;
};

TEST(correctness, isFullSystemTest) {
  std::vector<TestCaseIsFullSystem> testcases;
  testcases.push_back(TestCaseIsFullSystem{{"x1"}, false});
  testcases.push_back(TestCaseIsFullSystem{{"x1 v x2", "x1 & x2", "~x1"}, true});
  testcases.push_back(TestCaseIsFullSystem{{"x1 > x2", "x1 = x2", "~x3", "x1 & x2", "x1 v x4"}, true});
  testcases.push_back(TestCaseIsFullSystem{{"x1 v x2", "x1 & x3"}, false});
  testcases.push_back(TestCaseIsFullSystem{{"x1 | x2", "x1 & x4"}, true});

  for (auto const& testcase : testcases) {  
    std::vector<BooleanExpression> expressions;
    for (auto const& func : testcase.in) {
      expressions.push_back(BooleanExpression(func.c_str()));
    }
    EXPECT_EQ(isFullSystem(expressions), testcase.out);
  }
}

#include "pch.h"
#include <iostream>
#include <gtest/gtest.h>
#include <stdexcept>

class Calculator {
public:
    int add(int a, int b) {
        return a + b;
    }
    long long multiply(int a, int b) {
        if (a > 10000 || b > 10000) {
            return multiply_with_check(a, b);
        }
        return (long long)a * b;
    }
    double divide(double a, double b) {
        if (b == 0.0) {
            throw std::invalid_argument("Division by zero is not allowed.");
        }
        return a / b;
    }
    bool is_even(int n) {
        return n % 2 == 0;
    }
private:
    long long multiply_with_check(int a, int b) {
        return (long long)a * b;
    }
};
class CalculatorTest : public ::testing::Test {
protected:
    Calculator calc;
};
TEST_F(CalculatorTest, Add_Positive_Large) {
    EXPECT_EQ(200000, calc.add(100000, 100000));
}

TEST_F(CalculatorTest, Add_Positive_Small) {
    EXPECT_EQ(5, calc.add(2, 3));
}

TEST_F(CalculatorTest, Add_Zero_Result) {
    EXPECT_EQ(0, calc.add(5, -5));
}

TEST_F(CalculatorTest, Add_Negative) {
    EXPECT_EQ(-10, calc.add(-3, -7));
}

TEST_F(CalculatorTest, Add_One_Zero) {
    EXPECT_EQ(10, calc.add(10, 0));
}

TEST_F(CalculatorTest, Multiply_Uses_Stub) {
    EXPECT_EQ(50005, calc.multiply(10001, 5));
}

TEST_F(CalculatorTest, Multiply_No_Stub) {
    EXPECT_EQ(500, calc.multiply(100, 5));
}

TEST_F(CalculatorTest, Multiply_Boundary_Max) {
    // Boundary Test (10000, limita superioar?)
    EXPECT_EQ(100000000, calc.multiply(10000, 10000));
}

TEST_F(CalculatorTest, Multiply_By_Zero_Negative_Test) {
    EXPECT_EQ(0, calc.multiply(9999, 0)); // Test Negativ
}


// Teste pentru divide (Decision Coverage & Teste Negative)


TEST_F(CalculatorTest, Divide_Positive) {
    // Decizia FALSE (b != 0)
    EXPECT_DOUBLE_EQ(2.5, calc.divide(5.0, 2.0));
}

TEST_F(CalculatorTest, Divide_By_Zero_Negative_Test) {
    // Decizia TRUE (b == 0.0) -> Test Negativ cu excep?ie
    EXPECT_THROW(calc.divide(10.0, 0.0), std::invalid_argument);
}

TEST_F(CalculatorTest, Divide_Boundary_Near_Zero) {
    // Boundary Test (aproape de zero)
    EXPECT_DOUBLE_EQ(100000.0, calc.divide(10.0, 0.0001));
}

// Teste pentru is_even (Decision Coverage & Boundary)


TEST_F(CalculatorTest, IsEven_Positive_Even) {
    // Decizia TRUE (par)
    EXPECT_TRUE(calc.is_even(10));
}

TEST_F(CalculatorTest, IsEven_Positive_Odd) {
    // Decizia FALSE (impar)
    EXPECT_FALSE(calc.is_even(11));
}

TEST_F(CalculatorTest, IsEven_Zero_Boundary) {
    // Boundary Test (zero)
    EXPECT_TRUE(calc.is_even(0));
}

TEST_F(CalculatorTest, IsEven_One_Boundary) {
    // Boundary Test (unu)
    EXPECT_FALSE(calc.is_even(1));
}

TEST_F(CalculatorTest, IsEven_Negative_Even) {
    // Clas? de Echivalen?? (negativ)
    EXPECT_TRUE(calc.is_even(-4));
}
TEST_F(CalculatorTest, Multiply_Negative_Overflow_Bug) {

    long long expected_result = 2500000000LL;
    long long actual_result = calc.multiply(-50000, -50000);

    EXPECT_EQ(expected_result, actual_result)
        << "Bug detectat: Inmultirea a esuat din cauza overflow-ului de int inainte de cast!";
}
// Func?ia main


int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
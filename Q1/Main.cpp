/* Create a RationalNumber(fractions) class like the one in Exercise 9.6.
Provide the following capabilities:
a. Create the class as a template class
b. Create a constructor that prevents a 0 denominator in a fraction, reduces or simplifies
fractions that are not in reduced form and avoids negative denominators.
c. Overload the addition, subtraction, multiplication and division operators for this class.
d. Overload the relational and equality operators for this class. */

#include <iostream>
#include <string>
#include <stdexcept>

template <typename T>
class RationalNumber
{
private:
    T numerator;
    T denominator;

    void simplify()
    {
        T a = numerator;
        T b = denominator;

        if (a < 0)
        {
            a = -a;
        }

        while (b != 0)
        {
            T remainder = a % b;
            a = b;
            b = remainder;
        }

        numerator = numerator / a;
        denominator = denominator / a;
    }

public:
    // Constructor //
    RationalNumber(T num = 0, T den = 1)
    {
        if (den == 0)
        {
            throw std::runtime_error("Denominator cannot be zero.");
        }

        numerator = num;
        denominator = den;

        if (denominator < 0)
        {
            numerator = -numerator;
            denominator = -denominator;
        }

        simplify();
    }

    // Return fraction as a string //
    std::string toRationalString() const
    {
        return std::to_string(numerator) + "/" + std::to_string(denominator);
    }

    // Return fraction as a double //
    double toDouble() const
    {
        return static_cast<double>(numerator) / denominator;
    }

    // Addition operator //
    RationalNumber operator+(const RationalNumber& rhs) const
    {
        T num = numerator * rhs.denominator + rhs.numerator * denominator;
        T den = denominator * rhs.denominator;

        return RationalNumber(num, den);
    }

    // Subtraction operator // 
    RationalNumber operator-(const RationalNumber& rhs) const
    {
        T num = numerator * rhs.denominator - rhs.numerator * denominator;
        T den = denominator * rhs.denominator;

        return RationalNumber(num, den);
    }

    // Multiplication operator //
    RationalNumber operator*(const RationalNumber& rhs) const
    {
        T num = numerator * rhs.numerator;
        T den = denominator * rhs.denominator;

        return RationalNumber(num, den);
    }

    // Division operator //
    RationalNumber operator/(const RationalNumber& rhs) const
    {
        T num = numerator * rhs.denominator;
        T den = denominator * rhs.numerator;

        return RationalNumber(num, den);
    }

    // Equal to //
    bool operator==(const RationalNumber& rhs) const
    {
        return numerator == rhs.numerator && denominator == rhs.denominator;
    }

    // Not equal to //
    bool operator!=(const RationalNumber& rhs) const
    {
        return numerator != rhs.numerator || denominator != rhs.denominator;
    }

    // Greater than //
    bool operator>(const RationalNumber& rhs) const
    {
        return numerator * rhs.denominator > rhs.numerator * denominator;
    }
    
    // Less than // 
    bool operator<(const RationalNumber& rhs) const
    {
        return numerator * rhs.denominator < rhs.numerator * denominator;
    }

    // Greater than or equal to //
    bool operator>=(const RationalNumber& rhs) const
    {
        return numerator * rhs.denominator >= rhs.numerator * denominator;
    }

    // Less than or equal to //
    bool operator<=(const RationalNumber& rhs) const
    {
        return numerator * rhs.denominator <= rhs.numerator * denominator;
    }
};

int main()
{
    RationalNumber<int> fraction1(2, 4);
    RationalNumber<int> fraction2(1, 4);
    RationalNumber<int> fraction3(4, -8);
    RationalNumber<int> fraction4(4, 8);

    // Constructor and simplification
    std::cout << "FRACTIONS\n_________" << std::endl;

    std::cout << "Fraction 1: " << fraction1.toRationalString() << std::endl;
    std::cout << "Fraction 2: " << fraction2.toRationalString() << std::endl;
    std::cout << "Fraction 3: " << fraction3.toRationalString() << std::endl;
    std::cout << "Fraction 4: " << fraction4.toRationalString() << std::endl;

    // Arithmetic operators
    std::cout << "\nARITHMETIC OPERATORS\n____________________" << std::endl;

    RationalNumber<int> addition = fraction1 + fraction2;
    RationalNumber<int> subtraction = fraction1 - fraction2;
    RationalNumber<int> multiplication = fraction1 * fraction2;
    RationalNumber<int> division = fraction1 / fraction2;

    std::cout << "Addition: " << addition.toRationalString() << std::endl;
    std::cout << "Subtraction: " << subtraction.toRationalString() << std::endl;
    std::cout << "Multiplication: " << multiplication.toRationalString() << std::endl;
    std::cout << "Division: " << division.toRationalString() << std::endl;

    // Comparison operators
    std::cout << "\nCOMPARISON OPERATORS\n____________________" << std::endl;

    std::cout << "Equal: " << (fraction1 == fraction4) << std::endl;
    std::cout << "Not equal: " << (fraction1 != fraction2) << std::endl;
    std::cout << "Greater than: " << (fraction1 > fraction2) << std::endl;
    std::cout << "Less than: " << (fraction1 < fraction2) << std::endl;
    std::cout << "Greater or equal: " << (fraction1 >= fraction4) << std::endl;
    std::cout << "Less or equal: " << (fraction1 <= fraction2) << std::endl;

    // Decimal conversion
    std::cout << "\nDECIMAL CONVERSION\n____________________" << std::endl;

    std::cout << fraction1.toDouble() << std::endl;

    // Exception handling
    std::cout << "\nEXCEPTION HANDLING\n____________________" << std::endl;

    try
    {
        RationalNumber<int> invalidFraction(5, 0);
    }
    catch (const std::runtime_error& error)
    {
        std::cout << error.what() << std::endl;
    }

    return 0;
}
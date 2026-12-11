#include <iostream>
#include <stdexcept>

class Fraction
{
private:
    int numerator_;
    int denominator_;

    static int gcd(int a, int b)
    {
        if (a < 0) { a = -a; }
        if (b < 0) { b = -b; }
        while (b != 0)
        {
            int remainder = b;
            b = a % b;
            a = remainder;
        }
        return a;
    }

    void normalize()
    {
        if (denominator_ == 0)
        {
            throw std::invalid_argument("Denominator cannot be zero");
        }
        if (denominator_ < 0)
        {
            numerator_ = -numerator_;
            denominator_ = -denominator_;
        }
        int common_divisor = gcd(numerator_, denominator_);
        if (common_divisor != 0)
        {
            numerator_ /= common_divisor;
            denominator_ /= common_divisor;
        }
    }

public:
    Fraction(int numerator, int denominator)
    {
        numerator_ = numerator;
        denominator_ = denominator;
        normalize();
    }

    bool operator==(const Fraction& rhs) const
    {
        return numerator_ * rhs.denominator_ == rhs.numerator_ * denominator_;
    }
    bool operator<(const Fraction& rhs) const
    {
        return numerator_ * rhs.denominator_ < rhs.numerator_ * denominator_;
    }
    bool operator!=(const Fraction& rhs) const { return !(*this == rhs); }
    bool operator>(const Fraction& rhs) const  { return rhs < *this; }
    bool operator<=(const Fraction& rhs) const { return !(rhs < *this); }
    bool operator>=(const Fraction& rhs) const { return !(*this < rhs); }

    Fraction operator+(const Fraction& rhs) const
    {
        return Fraction(numerator_ * rhs.denominator_ + rhs.numerator_ * denominator_,
                        denominator_ * rhs.denominator_);
    }
    Fraction operator-(const Fraction& rhs) const
    {
        return Fraction(numerator_ * rhs.denominator_ - rhs.numerator_ * denominator_,
                        denominator_ * rhs.denominator_);
    }
    Fraction operator*(const Fraction& rhs) const
    {
        return Fraction(numerator_ * rhs.numerator_, denominator_ * rhs.denominator_);
    }
    Fraction operator/(const Fraction& rhs) const
    {
        return Fraction(numerator_ * rhs.denominator_, denominator_ * rhs.numerator_);
    }

    Fraction operator-() const
    {
        return Fraction(-numerator_, denominator_);
    }

    Fraction& operator++()
    {
        numerator_ += denominator_;
        return *this;
    }

    Fraction operator++(int)
    {
        Fraction old = *this;
        numerator_ += denominator_;
        return old;
    }

    Fraction& operator--()
    {
        numerator_ -= denominator_;
        return *this;
    }

    Fraction operator--(int)
    {
        Fraction old = *this;
        numerator_ -= denominator_;
        return old;
    }

    friend std::ostream& operator<<(std::ostream& os, const Fraction& f)
    {
        return os << f.numerator_ << "/" << f.denominator_;
    }
};

int main()
{
    int n1, d1, n2, d2;
    std::cout << "Введите числитель дроби 1: ";
    std::cin >> n1;
    std::cout << "Введите знаменатель дроби 1: ";
    std::cin >> d1;
    std::cout << "Введите числитель дроби 2: ";
    std::cin >> n2;
    std::cout << "Введите знаменатель дроби 2: ";
    std::cin >> d2;

    Fraction f1(n1, d1);
    Fraction f2(n2, d2);

    std::cout << f1 << " + " << f2 << " = " << f1 + f2 << '\n';
    std::cout << f1 << " - " << f2 << " = " << f1 - f2 << '\n';
    std::cout << f1 << " * " << f2 << " = " << f1 * f2 << '\n';
    std::cout << f1 << " / " << f2 << " = " << f1 / f2 << '\n';

    Fraction old = f1;
    std::cout << "++" << old << " * " << f2 << " = " << ++f1 * f2 << '\n';
    std::cout << "Значение дроби 1 = " << f1 << '\n';

    old = f1;
    std::cout << old << "-- * " << f2 << " = " << f1-- * f2 << '\n';
    std::cout << "Значение дроби 1 = " << f1 << '\n';

    return 0;
}
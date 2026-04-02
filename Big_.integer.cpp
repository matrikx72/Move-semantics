#include <iostream>
#include <string>
#include <algorithm>

class big_integer {
public:
    std::string digits; 

    explicit big_integer(const std::string& s) : digits(normalize(s)) {}

    big_integer(big_integer&& other) noexcept
        : digits(std::move(other.digits)) {
    }   

    big_integer& operator=(big_integer&& other) noexcept {
        if (this != &other) {
            digits = std::move(other.digits);
        }
        return *this;
    }

    big_integer(const big_integer&) = delete;
    big_integer& operator=(const big_integer&) = delete;

    friend big_integer operator+(const big_integer& a, const big_integer& b) {
        std::string res;
        const std::string& x = a.digits;
        const std::string& y = b.digits;

        int i = static_cast<int>(x.size()) - 1;
        int j = static_cast<int>(y.size()) - 1;
        int carry = 0;

        while (i >= 0 || j >= 0 || carry) {
            int dx = (i >= 0) ? x[i] - '0' : 0;
            int dy = (j >= 0) ? y[j] - '0' : 0;
            int sum = dx + dy + carry;
            res.push_back(static_cast<char>('0' + (sum % 10)));
            carry = sum / 10;
            --i;
            --j;
        }

        std::reverse(res.begin(), res.end());
        return big_integer(res);
    }

    friend big_integer operator*(const big_integer& a, int m) {
        if (m == 0) return big_integer("0");
        if (m == 1) return big_integer(a.digits);

        std::string res;
        int carry = 0;
        for (int i = static_cast<int>(a.digits.size()) - 1; i >= 0; --i) {
            int d = a.digits[i] - '0';
            long long prod = 1LL * d * m + carry;
            res.push_back(static_cast<char>('0' + (prod % 10)));
            carry = static_cast<int>(prod / 10);
        }
        while (carry > 0) {
            res.push_back(static_cast<char>('0' + (carry % 10)));
            carry /= 10;
        }
        std::reverse(res.begin(), res.end());
        return big_integer(res);
    }

    friend std::ostream& operator<<(std::ostream& os, const big_integer& n) {
        return os << n.digits;
    }

private:
    static std::string normalize(const std::string& s) {
        std::string t = s;
        t.erase(0, t.find_first_not_of('0'));
        if (t.empty()) t = "0";
        return t;
    }
};

int main() 
{
    auto number1 = big_integer("114575");
    auto number2 = big_integer("78524");
    auto result = number1 + number2;
    std::cout << result << std::endl;

    auto result2 = result * 3;
    std::cout << result2 << std::endl;

    big_integer tmp("999");
    big_integer moved = std::move(tmp); 
    std::cout << moved << std::endl;

    return 0;
}


#include <iostream>

// Primary template (recursive case)
template<int N>
struct Factorial {
    static constexpr int value =
        N * Factorial<N - 1>::value;
};

// Explicit specialization (base case)
template<>
struct Factorial<0> {
    static constexpr int value = 1;
};

// Compile-time assertions
static_assert(Factorial<0>::value == 1);
static_assert(Factorial<1>::value == 1);
static_assert(Factorial<8>::value == 40320);

int main() {
    std::cout << "0! = " << Factorial<0>::value << '\n';
    std::cout << "1! = " << Factorial<1>::value << '\n';
    std::cout << "8! = " << Factorial<8>::value << '\n';

    return 0;
}

/*
  g++ -std=c++17 -O0 factorial.cpp -o factorial
  ./factorial
*/

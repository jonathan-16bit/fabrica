# C++ Template Metaprogramming — From First Principles

## 1. Introduction to Metaprogramming

Ordinary programming involves writing programs that manipulate data.
Metaprogramming involves writing programs that manipulate, construct or
specialize programs themselves.

In C++, metaprogramming allows us to perform computations during compilation,
construct types, generate specialized functions and enforce constraints before
the program is ever executed.

Conceptually, a C++ source file can contain two kinds of logic:

- Logic describing what the program should do at runtime.
- Logic describing what the compiler should compute or construct at compile time.

The compiler does not necessarily generate additional source code and insert it
into the original source file. Rather, it performs these operations on its
internal representations of the program.

The original source file remains unchanged.

The results of metaprogramming can take several forms:

- A computed constant.
- A newly instantiated type.
- A specialized function.
- A compile-time validation result.
- A selection between different implementations.

For example, we could compute the factorial of 5 during compilation and have
the executable simply use the resulting value, 120.

Alternatively, we could construct a specialized sorting function during
compilation that sorts data supplied at runtime.

The former is compile-time computation; the latter is a form of compile-time
code generation. These are related but distinct ideas.

## 2. Templates

### 2.1. Motivation

Consider a function that adds two integers.

```cpp
int add(int a, int b) {
    return a + b;
}
```

If we wanted to perform the same operation on two doubles, we could write:

```cpp
double add(double a, double b) {
    return a + b;
}
```

However, the underlying logic remains identical. Only the types change.

Ordinary functions allow us to parameterize values. Can we also
parameterize the types themselves?

Templates allow us to do precisely that.

```cpp
template<typename T>
T add(T a, T b) {
    return a + b;
}
```

Here:

- `template` declares a template.
- `typename T` introduces a parameter representing a type.
- `T` can subsequently be used wherever a type is required.

We can now write:

```cpp
add<int>(2, 3);
add<double>(2.5, 3.5);
```

The compiler instantiates the corresponding function specializations.

Conceptually, these correspond to the two concrete functions that we
previously wrote manually.

This process is called **template instantiation**.

A template is essentially a parameterized blueprint from which the compiler
can construct concrete functions or types.

### 2.2. Class and Struct Templates

Just as functions can be parameterized, structs and classes can also be
parameterized.

Consider an ordinary struct:

```cpp
struct Box {
    int value;
};
```

Every object of type `Box` contains an integer.

To generalize this abstraction to other types:

```cpp
template<typename T>
struct Box {
    T value;
};
```

We can now write:

```cpp
Box<int> a;
Box<double> b;
Box<char> c;
```

Conceptually, these correspond to:

```cpp
struct BoxInt {
    int value;
};

struct BoxDouble {
    double value;
};

struct BoxChar {
    char value;
};
```

`Box<int>`, `Box<double>` and `Box<char>` are distinct types, despite
originating from the same template.

The template itself describes a family of types rather than a single
concrete type.

## 3. Parameterizing Templates with Values

### 3.1. Constant Template Parameters

Templates need not exclusively accept types as parameters. They can also
accept certain compile-time values.

Consider:

```cpp
template<int N>
struct Array {
    int data[N];
};
```

Here, `N` is an integer template parameter whose value must be known
during compilation.

It is called a **non-type template parameter (NTTP)**, also known as a
constant template parameter.

We can instantiate the template with different values:

```cpp
Array<5> a;
Array<10> b;
```

Conceptually, these correspond to:

```cpp
struct Array5 {
    int data[5];
};

struct Array10 {
    int data[10];
};
```

`Array<5>` and `Array<10>` are distinct types.

### 3.2. Why is this Practically Useful?

Parameterizing an array by its size is not merely an exercise intended
to facilitate metaprogramming. It is a useful abstraction in itself.

Consider two possible array designs.

A runtime-sized array abstraction:

```cpp
struct Array {
    int size;
    int* data;
};
```

Objects of the same type can manage arrays of different sizes. The size
is information associated with an individual object.

A compile-time-sized array abstraction:

```cpp
template<int N>
struct Array {
    int data[N];
};
```

Here, the size is part of the type itself.

The compiler knows exactly how many elements the object contains when
constructing its type. The elements can be stored directly inside the
object without requiring a separate dynamic allocation.

Assuming an integer occupies 4 bytes:

- `Array<5>` contains 20 bytes of array elements.
- `Array<10>` contains 40 bytes of array elements.

The C++ standard library already provides such an abstraction through
`std::array`, which parameterizes both the element type and the size.

```cpp
#include <array>

std::array<int, 5> a;
std::array<int, 10> b;
std::array<double, 20> c;
```

The trade-off is that the size must be known during compilation and
cannot change during the lifetime of the array.

### 3.3. Moving Information into the Type System

Another interesting application is representing matrices.

```cpp
template<int Rows, int Cols>
struct Matrix {
    double data[Rows][Cols];
};
```

```cpp
Matrix<2, 3> A;
Matrix<3, 4> B;
```

The dimensions of each matrix become part of its type.

Consequently, we could design a matrix multiplication function that only
accepts matrices with compatible dimensions.

An invalid multiplication could then result in a compilation error
rather than a runtime error.

This illustrates a fundamental idea:

**Templates allow us to move information that would otherwise exist at
runtime into the type system.**

Doing so allows the compiler to reason about that information before
execution.

## 4. Static Members

### 4.1. Ordinary Data Members

Consider:

```cpp
struct Number {
    int value;
};
```

We can construct two objects:

```cpp
Number a{5};
Number b{10};
```

Both objects have the same type, but each possesses its own copy of `value`.

```text
         Type: Number
            /     \
           /       \
      Object a    Object b
      value = 5   value = 10
```

The type describes what information each object should contain.

### 4.2. Static Data Members

Now consider:

```cpp
struct Number {
    inline static int value = 5;
};
```

The `static` keyword changes the relationship between the member and
the objects.

Instead of each object possessing its own copy of `value`, there is a
single shared member associated with the type itself.

```cpp
Number a;
Number b;

Number::value = 10;

std::cout << a.value; // 10
std::cout << b.value; // 10
```

```text
         Type: Number
         value = 10
            /     \
           /       \
      Object a    Object b
```

In fact, we do not need to create any objects to access the static member.

```cpp
std::cout << Number::value;
```

The `::` operator is called the scope resolution operator. Here, it allows
us to access a member associated with the type.

A static data member is not stored separately inside every object.

### 4.3. Practical Applications

Static data members are useful for:

- Maintaining shared state.
- Maintaining object counters.
- Storing class-wide configuration.
- Defining constants associated with an abstraction.

Static members are not inherently related to metaprogramming. They can
also be used for ordinary runtime programming.

Note: `inline` allows us to define and initialize this static data member
directly inside the struct, including when the definition appears in
multiple translation units. Inline variables were introduced in C++17.

## 5. Constant Expressions and constexpr

### 5.1. Motivation

Consider the previous definition:

```cpp
struct Number {
    inline static int value = 5;
};
```

Although `value` is initialized to 5, it is an ordinary mutable variable.
Its value could change during execution.

Now consider:

```cpp
struct Number {
    static constexpr int value = 5;
};
```

For a variable, `constexpr` establishes that:

- Its initializer must satisfy constant-expression requirements.
- The variable is constant and cannot subsequently be modified.
- In this example, its value can be used in contexts that require
  compile-time constants.

The two keywords serve different purposes:

- `static` associates the member with the type rather than individual objects.
- `constexpr` imposes constant-expression initialization requirements
  and makes the variable constant.

A static constexpr data member is also implicitly inline since C++17.

### 5.2. Why are Constant Expressions Useful?

Certain C++ constructs require values to be known during compilation.

For instance:

```cpp
int arr[Number::value];
```

```cpp
std::array<int, Number::value> arr;
```

```cpp
static_assert(Number::value == 5);
```

These work because `Number::value` is usable as a constant expression.

An ordinary mutable static int would not satisfy these requirements,
even if initialized to 5.

It is worth noting that some suitably initialized const variables can
also be used in constant expressions. constexpr explicitly imposes
constant-expression initialization requirements.

### 5.3. Practical Applications

Consider a chessboard abstraction:

```cpp
struct ChessBoard {
    static constexpr int rows = 8;
    static constexpr int cols = 8;
    static constexpr int squares = rows * cols;

    int board[squares];
};
```

Every chessboard has 64 squares. There is no reason to store that
information separately inside each object.

It is instead a constant property associated with the abstraction itself.

```cpp
std::cout << ChessBoard::squares; // 64
```

The compiler can compute `rows * cols` during compilation and use
the result to determine the size of the underlying array.

The standard library also makes extensive use of this mechanism.

```cpp
std::numeric_limits<int>::digits
std::numeric_limits<int>::is_signed
```

These expose compile-time information associated with a particular type.

## 6. Encoding Values into Types

### 6.1. Combining Templates and Static Constants

Consider:

```cpp
struct Number {
    static constexpr int value = 5;
};
```

Instead of hardcoding the value to 5, we can parameterize it.

```cpp
template<int N>
struct Number {
    static constexpr int value = N;
};
```

We can now write:

```cpp
Number<5>::value;  // 5
Number<10>::value; // 10
Number<15>::value; // 15
```

Each template specialization is a distinct type with its own associated
constant.

Conceptually:

```cpp
struct Number5 {
    static constexpr int value = 5;
};

struct Number10 {
    static constexpr int value = 10;
};

struct Number15 {
    static constexpr int value = 15;
};
```

### 6.2. What Does this Mean Logically?

Originally, we had one type and multiple objects representing
different values.

```cpp
struct Number {
    int value;
};

Number a{5};
Number b{10};
```

Now, we have multiple types representing different values.

```cpp
Number<5>
Number<10>
Number<15>
```

We do not even need to create objects of these types to access their
associated values.

Mathematically, we have constructed a mapping from integers to types:

```text
5  -> Number<5>
10 -> Number<10>
15 -> Number<15>
```

We have effectively encoded a value into a type.

We can verify that these are distinct types using the standard library.

```cpp
#include <type_traits>

static_assert(
    !std::is_same_v<Number<5>, Number<10>>
);
```

### 6.3. Is this Abstraction Practically Useful?

Unlike the fixed-size array example, this particular abstraction is
primarily useful for metaprogramming.

In fact, the C++ standard library already provides a generalized
version of it:

```cpp
std::integral_constant<int, 5>
```

Its associated value member is also a static constexpr constant.

Encoding values into types allows us to use mechanisms of the type
system, such as template specialization and type checking, to
manipulate those values.

This becomes particularly interesting when we start performing
computations through templates.

## 7. Using Templates to Perform Computations

### 7.1. A Simple Computation

Consider:

```cpp
template<int N>
struct Double {
    static constexpr int value = N * 2;
};
```

When we write:

```cpp
Double<5>::value
```

The compiler instantiates the corresponding specialization and
determines the constant's value.

Conceptually:

```cpp
struct Double5 {
    static constexpr int value = 5 * 2;
};
```

The result is 10.

Although we are technically defining a struct template, we can think
of it as representing a mathematical function:

```text
D(n) = 2n
```

The template parameter serves as the input, while the static constant
serves as the output.

We are effectively repurposing a class template as a computational
mechanism.

### 7.2. Composition of Computations

Because the output is itself a constant expression, it can serve as
the input to another template.

```cpp
Double<Double<5>::value>::value
```

The compiler must resolve the inner computation before resolving
the outer one.

```text
Double<Double<5>::value>::value
= Double<10>::value
= 20
```

This is analogous to mathematical function composition:

```text
D(D(5)) = 20
```

This is one of the reasons why constexpr is important in this context.

The output of a computation remains usable as the input to subsequent
compile-time computations.

### 7.3. Dependencies Between Templates

We can also define one template in terms of another.

```cpp
template<int N>
struct Quadruple {
    static constexpr int value =
        Double<N>::value * 2;
};
```

When we write:

```cpp
Quadruple<5>::value
```

The compiler encounters a dependency on `Double<5>::value`.

```text
Quadruple<5>::value
= Double<5>::value * 2
= (5 * 2) * 2
= 20
```

This gives rise to an important observation:

**The instantiation of one template can require the instantiation
of another template.**

This is the mechanism that makes recursive template computations
possible.

## 8. Recursive Template Instantiation

### 8.1. A Template Depending on Itself

If a template can depend on another template, can it also depend
on a different specialization of itself?

Consider the mathematical recurrence for factorial:

```text
F(n) = n * F(n - 1)
```

We can express this relationship using templates.

```cpp
template<int N>
struct Factorial {
    static constexpr int value =
        N * Factorial<N - 1>::value;
};
```

Notice that `Factorial<N>` depends on `Factorial<N - 1>`.

More precisely, one specialization of a template depends on another
specialization of that same template.

When we write:

```cpp
Factorial<3>::value
```

The compiler encounters the following dependencies:

```text
Factorial<3>::value
= 3 * Factorial<2>::value
= 3 * 2 * Factorial<1>::value
= 3 * 2 * 1 * Factorial<0>::value
```

However, nothing tells the compiler to stop at zero.

It continues attempting to resolve:

```text
Factorial<0>
Factorial<-1>
Factorial<-2>
...
```

Eventually, compilation fails, typically because the compiler's
template instantiation depth limit is exceeded.

This is analogous to ordinary recursion without a terminating condition.

We need a base case.

## 9. Template Specialization

### 9.1. Motivation

Suppose we have the following general template:

```cpp
template<int N>
struct Number {
    static constexpr int value = N;
};
```

However, suppose we want `Number<0>` to behave differently from
the other specializations.

We can provide a separate definition specifically for that
template argument.

```cpp
template<>
struct Number<0> {
    static constexpr int value = 100;
};
```

This is called **explicit template specialization**.

The original, general template is called the **primary template**.

The compiler selects the appropriate definition based on the supplied
template arguments.

| Expression        | Definition used         | Result |
|-------------------|-------------------------|--------|
| Number<5>::value   | Primary template        | 5      |
| Number<3>::value   | Primary template        | 3      |
| Number<0>::value   | Explicit specialization | 100    |

### 9.2. Understanding the Syntax

In the primary template:

```cpp
template<int N>
struct Number
```

N is an unspecified parameter that must be provided when using
the template.

However, in:

```cpp
template<>
struct Number<0>
```

We are defining the behaviour of one particular specialization,
`Number<0>`.

There are no unspecified template parameters remaining.

Hence, `template<>` is empty.

We can think of explicit specialization as defining an exception
to a general rule.

### 9.3. Connection to Pattern Matching

Template specialization is conceptually similar to pattern matching
in functional programming.

For example, in OCaml:

```ocaml
let number n =
  match n with
  | 0 -> 100
  | n -> n
```

Different rules are selected depending on the input.

In template metaprogramming, specialization allows us to express
similar ideas through the compiler's template selection rules.

This makes it particularly suitable for expressing recursive
mathematical definitions.

## 10. Implementing Factorial Using Template Metaprogramming

### 10.1. Mathematical Definition

Factorial can be defined recursively over the natural numbers:

```text
F(0) = 1
F(n) = n * F(n - 1), for n > 0
```

There are two components:

- A general recursive rule.
- A base case.

We can represent the recursive rule using a primary template
and the base case using explicit specialization.

### 10.2. Implementation

```cpp
template<int N>
struct Factorial {
    static constexpr int value =
        N * Factorial<N - 1>::value;
};

template<>
struct Factorial<0> {
    static constexpr int value = 1;
};
```

The primary template establishes the recursive dependency.

The explicit specialization terminates the recursion by providing
a definition for `Factorial<0>` that does not depend on another
specialization.

### 10.3. Understanding the Computation

Consider:

```cpp
Factorial<4>::value
```

The compiler must resolve the following dependencies:

```text
Factorial<4>
    |
    v
Factorial<3>
    |
    v
Factorial<2>
    |
    v
Factorial<1>
    |
    v
Factorial<0>  (base case)
```

Once the base case is reached, the constants can be resolved.

```text
Factorial<0>::value = 1
Factorial<1>::value = 1 * 1 = 1
Factorial<2>::value = 2 * 1 = 2
Factorial<3>::value = 3 * 2 = 6
Factorial<4>::value = 4 * 6 = 24
```

Equivalently:

```text
Factorial<4>::value
= 4 * Factorial<3>::value
= 4 * 3 * Factorial<2>::value
= 4 * 3 * 2 * Factorial<1>::value
= 4 * 3 * 2 * 1 * Factorial<0>::value
= 4 * 3 * 2 * 1 * 1
= 24
```

Five distinct types are involved in this computation.

Each has its own associated static constexpr member called value.

Not a single object of these types needs to be constructed.

The computation is performed through template instantiation and
constant-expression evaluation, rather than ordinary runtime
function calls.

### 10.4. Complete Example

```cpp
#include <iostream>

template<int N>
struct Factorial {
    static constexpr int value =
        N * Factorial<N - 1>::value;
};

template<>
struct Factorial<0> {
    static constexpr int value = 1;
};

int main() {
    std::cout << Factorial<5>::value << '\n';
}
```

Output:

```text
120
```

By the time the program begins execution, the factorial computation
has already been resolved.

Conceptually, the runtime behaviour is equivalent to:

```cpp
int main() {
    std::cout << 120 << '\n';
}
```

The executable does not need to perform the factorial computation
at runtime.

### 10.5. Limitations

This implementation assumes:

- The template argument is non-negative.
- The computed result is representable by int.
- The computation fits within the compiler's resource limits.

Negative arguments do not reach the base case.

Sufficiently large arguments can cause signed integer overflow during
constant evaluation, resulting in a compilation error.

Compile-time computation is not free computation. We are shifting
the computational cost from runtime to compile time.

## 11. Verifying Computations at Compile Time

C++ provides `static_assert`, which allows us to verify conditions
during compilation.

```cpp
static_assert(Factorial<0>::value == 1);
static_assert(Factorial<5>::value == 120);
static_assert(Factorial<6>::value == 720);
```

Unlike an ordinary runtime assertion, a static assertion is checked
by the compiler.

For example:

```cpp
static_assert(Factorial<5>::value == 100);
```

This results in a compilation error.

We can therefore write programs whose computations and tests are
performed entirely during compilation.

```cpp
template<int N>
struct Factorial {
    static constexpr int value =
        N * Factorial<N - 1>::value;
};

template<>
struct Factorial<0> {
    static constexpr int value = 1;
};

static_assert(Factorial<5>::value == 120);

int main() {}
```

The main function has nothing to do.

Successful compilation itself establishes that the assertion holds.

This does not prove that our factorial implementation is correct for
all possible inputs. It only verifies the particular cases asserted.

## 12. Template Metaprogramming as a Computational Model

### 12.1. Computational Primitives

We have gradually constructed a mechanism for computation using
features of the C++ type system.

| Ordinary programming     | Template metaprogramming         |
|--------------------------|----------------------------------|
| Function definition      | Class template                   |
| Function parameter       | Template parameter               |
| Function application     | Template instantiation           |
| Return value             | Static constant member           |
| Conditional base case    | Template specialization          |
| Recursive function calls | Recursive template instantiation |
| Function composition     | Composition of templates         |
| Runtime assertion        | static_assert                    |

These are conceptual correspondences, rather than exact equivalences.

Notice that none of these individual language features was introduced
exclusively for performing mathematical computations at compile time.

- Templates allow us to parameterize definitions.
- Static members allow us to associate information with types.
- Constant expressions allow us to use computed values during compilation.
- Specialization allows us to provide alternative definitions for
  particular arguments.

Combining these mechanisms gives us a computational model.

### 12.2. Connection to Functional Programming

Traditional template metaprogramming shares several characteristics
with functional programming:

- Immutable inputs and computed constants.
- Recursion as a mechanism for repeated computation.
- Specialization as a mechanism analogous to pattern matching.
- Composition of computations.
- Declarative definitions of relationships between inputs and outputs.

Compare the factorial metaprogram with its OCaml counterpart:

```ocaml
let rec factorial n =
  match n with
  | 0 -> 1
  | n -> n * factorial (n - 1)
```

```cpp
template<int N>
struct Factorial {
    static constexpr int value =
        N * Factorial<N - 1>::value;
};

template<>
struct Factorial<0> {
    static constexpr int value = 1;
};
```

Both implementations express the same recursive mathematical
relationship through a general rule and a base case.

The C++ template system is Turing-complete in the theoretical sense,
subject to practical compiler resource limits.

It is capable of expressing computations far more sophisticated
than factorial.

### 12.3. Why Not Simply Use constexpr Functions?

Modern C++ provides considerably simpler ways to perform numerical
compile-time computations.

```cpp
constexpr int factorial(int n) {
    return n == 0 ? 1 : n * factorial(n - 1);
}
```

```cpp
static_assert(factorial(5) == 120);
```

A constexpr function can be evaluated at compile time when used
in a suitable constant-expression context, but it can also be
called at runtime.

A consteval function, introduced in C++20, requires immediate calls
to produce compile-time constant results.

```cpp
consteval int factorial(int n) {
    return n == 0 ? 1 : n * factorial(n - 1);
}
```

For ordinary numerical compile-time computation, these mechanisms
are often preferable to recursive templates.

However, exploring traditional template metaprogramming is valuable
because it demonstrates how computation can emerge from the rules
of a type system.

Templates can also manipulate and produce types, which goes beyond
merely computing numerical values.

The fundamental insight is that a language mechanism originally
intended to parameterize definitions can itself become a means
of expressing computation.

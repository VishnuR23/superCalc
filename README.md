
# MathForge — A Modern C++ Math Engine (Symbolic + Algebra + Linear Algebra)

**MathForge** is a C++20 project that demonstrates strong OOP, clean architecture, and practical math features:

- 🧠 **Symbolic Expressions** with an AST hierarchy, Visitor-friendly APIs, evaluation, simplification, and differentiation.
- ✏️ **Parser** for infix math (`+ - * / ^`, parentheses, symbols, numbers).
- 🧮 **Polynomials** over doubles: add/mul/div, derivative, GCD (Euclidean), evaluation, root finding (Newton for real roots).
- 🧱 **Matrix** class: Gaussian elimination, determinant, inverse, rank, and linear system solving.
- 🧪 **Tests** and a **Demo** app with examples.

## Build & Run

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j
./demo
ctest
```

## Design Highlights (OOP Principles)

- **Abstractions & Polymorphism:** `Expr` base class with concrete nodes `Number`, `Symbol`, `Sum`, `Product`, `Power`.
- **Value Objects:** `Polynomial`, `Matrix` encapsulate invariants and operations.
- **Single Responsibility:** Parsing, algebra, and linear algebra separated into modules.
- **Immutability by Convention:** Expression nodes are managed via `std::shared_ptr<const Expr>`; operations return new nodes.
- **Extensibility:** Add new operations (e.g., `Sin`, `Log`) without changing existing clients.

## Example

- Parse and differentiate: `d/dx ((x^2 + 3*x + 2) * (x - 1))`
- Polynomial GCD and factor-ish decomposition.
- Solve linear system `Ax = b`, compute `det(A)` and `A^{-1}`.

---

> Educational project. Not a production CAS. Clean, readable code you can discuss in interviews.

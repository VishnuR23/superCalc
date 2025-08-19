
#include "mathforge/expr.hpp"
#include "mathforge/parser.hpp"
#include "mathforge/polynomial.hpp"
#include "mathforge/matrix.hpp"
#include <iostream>

using namespace mf;

int main(){
    std::cout << "=== MathForge Demo ===\n\n";

    auto e = parse("((x^2 + 3*x + 2) * (x - 1))");
    auto de = e->diff("x")->simplify();
    std::cout << "Expr: " << e->str() << "\n";
    std::cout << "d/dx : " << de->str() << "\n";
    Env env{{"x", 2.0}};
    std::cout << "Eval at x=2: " << e->eval(env) << "\n\n";

    Polynomial p1({2,3,1});
    Polynomial p2({-1,1});
    auto prod = p1 * p2;
    auto d    = prod.deriv();
    auto g    = Polynomial::gcd(prod, d);
    std::cout << "p1(x) = " << p1.str() << "\n";
    std::cout << "p2(x) = " << p2.str() << "\n";
    std::cout << "p1*p2 = " << prod.str() << "\n";
    std::cout << "(p1*p2)' = " << d.str() << "\n";
    std::cout << "gcd(p1*p2, (p1*p2)') = " << g.str() << "\n\n";

    Matrix A(3,3);
    A(0,0)=2; A(0,1)=1; A(0,2)=3;
    A(1,0)=0; A(1,1)=1; A(1,2)=4;
    A(2,0)=5; A(2,1)=2; A(2,2)=0;

    std::cout << "A =\n" << A.str() << "\n";
    std::cout << "det(A) = " << A.det() << "\n";
    auto inv = A.inverse();
    std::cout << "A^{-1} =\n" << inv.str() << "\n";
    std::vector<double> b = {7, 9, 1};
    auto x = A.solve(b);
    std::cout << "Solve A x = b with b=[7,9,1]^T -> x = [";
    for (size_t i=0;i<x.size();++i) std::cout << x[i] << (i+1==x.size()?"]\n":" , ");
    std::cout << "rank(A) = " << A.rank() << "\n";

    return 0;
}

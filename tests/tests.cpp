
#include "mathforge/expr.hpp"
#include "mathforge/parser.hpp"
#include "mathforge/polynomial.hpp"
#include "mathforge/matrix.hpp"
#include <cassert>
#include <iostream>
#include <cmath>

using namespace mf;

int main(){
    auto e = parse("2*x + 3");
    Env env{{"x", 5.0}};
    assert( mf::is_close(e->eval(env), 13.0) );

    Polynomial a({-1, 1});
    Polynomial b({1, 1});
    auto g = Polynomial::gcd(a*b, a);
    assert(g.degree()==1);

    Matrix M(2,2);
    M(0,0)=1; M(0,1)=2; M(1,0)=3; M(1,1)=4;
    auto inv = M.inverse();
    Matrix P(2,2);
    for (int i=0;i<2;++i) for (int j=0;j<2;++j){
        double s=0; for (int k=0;k<2;++k) s += M(i,k)*inv(k,j);
        P(i,j)=s;
    }
    assert(std::fabs(P(0,0)-1.0) < 1e-8);

    std::cout << "All tests passed.\n";
    return 0;
}

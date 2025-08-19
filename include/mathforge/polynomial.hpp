
#pragma once
#include <vector>
#include <string>
#include <sstream>
#include <stdexcept>
#include <cmath>
#include <algorithm>

namespace mf {

struct Polynomial {
    // coefficients low->high: c0 + c1 x + c2 x^2 ...
    std::vector<double> c;

    Polynomial() = default;
    explicit Polynomial(std::vector<double> coeffs): c(std::move(coeffs)) { normalize(); }

    static Polynomial constant(double a){ return Polynomial({a}); }
    static Polynomial monomial(int k, double a){ std::vector<double> v(k+1, 0.0); v[k]=a; return Polynomial(v); }

    int degree() const { return (int)c.size()-1; }
    void normalize(){
        while (c.size()>1 && std::fabs(c.back())<1e-12) c.pop_back();
        if (c.empty()) c.push_back(0.0);
    }

    double eval(double x) const {
        double s=0.0; for (int i=degree(); i>=0; --i) s = s*x + c[i]; return s;
    }

    std::string str(const std::string& var="x") const {
        std::ostringstream oss;
        for (int i=degree(); i>=0; --i){
            double a = c[i];
            if (std::fabs(a)<1e-12) continue;
            if (i!=degree()) oss << (a>=0 ? " + " : " - ");
            else if (a<0) oss << "-";
            double aa = std::fabs(a);
            if (i==0) oss << aa;
            else {
                if (!std::fabs(aa-1.0)<1e-12) oss << aa << "*";
                oss << var; if (i>1) oss << "^" << i;
            }
        }
        if (oss.str().empty()) return "0";
        return oss.str();
    }

    Polynomial operator+(const Polynomial& r) const {
        std::vector<double> out(std::max(c.size(), r.c.size()), 0.0);
        for (size_t i=0;i<out.size();++i){
            double a = i<c.size()?c[i]:0.0;
            double b = i<r.c.size()?r.c[i]:0.0;
            out[i]=a+b;
        }
        return Polynomial(out);
    }
    Polynomial operator-(const Polynomial& r) const {
        std::vector<double> out(std::max(c.size(), r.c.size()), 0.0);
        for (size_t i=0;i<out.size();++i){
            double a = i<c.size()?c[i]:0.0;
            double b = i<r.c.size()?r.c[i]:0.0;
            out[i]=a-b;
        }
        return Polynomial(out);
    }
    Polynomial operator*(const Polynomial& r) const {
        std::vector<double> out(c.size()+r.c.size()-1, 0.0);
        for (size_t i=0;i<c.size();++i)
            for (size_t j=0;j<r.c.size();++j)
                out[i+j] += c[i]*r.c[j];
        return Polynomial(out);
    }
    Polynomial deriv() const {
        if (degree()==0) return constant(0);
        std::vector<double> out(degree(), 0.0);
        for (int i=1;i<(int)c.size();++i) out[i-1] = c[i]*i;
        return Polynomial(out);
    }

    // Polynomial long division: returns (q, r) s.t. *this = q*div + r
    std::pair<Polynomial, Polynomial> divmod(const Polynomial& div) const {
        if (div.degree()==0 && std::fabs(div.c[0])<1e-12) throw std::runtime_error("divide by zero polynomial");
        Polynomial rem = *this;
        std::vector<double> q(std::max(0, degree()-div.degree()+1), 0.0);
        while (rem.degree() >= div.degree() && !(rem.degree()==0 && std::fabs(rem.c[0])<1e-12)){
            int k = rem.degree() - div.degree();
            double coeff = rem.c.back()/div.c.back();
            q[k] = coeff;
            // subtract coeff * x^k * div
            for (int i=0;i<=div.degree();++i){
                rem.c[i+k] -= coeff * div.c[i];
            }
            rem.normalize();
        }
        return { Polynomial(q), rem };
    }

    static Polynomial gcd(Polynomial a, Polynomial b){
        // Euclidean algorithm
        while (!(b.degree()==0 && std::fabs(b.c[0])<1e-12)){
            auto qr = a.divmod(b);
            a = b; b = qr.second;
        }
        // normalize leading coefficient to 1 if possible
        if (std::fabs(a.c.back())>1e-12){
            double lead = a.c.back();
            for (auto& x : a.c) x /= lead;
        }
        a.normalize();
        return a;
    }
};

} // namespace mf


#pragma once
#include <memory>
#include <string>
#include <map>
#include <vector>
#include <sstream>
#include <stdexcept>
#include <cmath>

namespace mf {

struct Expr;
using E = std::shared_ptr<const Expr>;
using Env = std::map<std::string, double>;

struct Expr : std::enable_shared_from_this<Expr> {
    virtual ~Expr() = default;
    virtual std::string str() const = 0;
    virtual double eval(const Env& env) const = 0;
    virtual E simplify() const = 0;
    virtual E diff(const std::string& var) const = 0;
};

struct Number : Expr {
    double value;
    explicit Number(double v): value(v) {}
    std::string str() const override;
    double eval(const Env&) const override { return value; }
    E simplify() const override;
    E diff(const std::string&) const override { return num(0.0); }
};

struct Symbol : Expr {
    std::string name;
    explicit Symbol(std::string n): name(std::move(n)) {}
    std::string str() const override { return name; }
    double eval(const Env& env) const override;
    E simplify() const override { return shared_from_this(); }
    E diff(const std::string& var) const override { return num(name==var ? 1.0 : 0.0); }
};

struct Sum : Expr {
    std::vector<E> terms;
    explicit Sum(std::vector<E> t): terms(std::move(t)) {}
    std::string str() const override;
    double eval(const Env& env) const override;
    E simplify() const override;
    E diff(const std::string& var) const override;
};

struct Product : Expr {
    std::vector<E> factors;
    explicit Product(std::vector<E> f): factors(std::move(f)) {}
    std::string str() const override;
    double eval(const Env& env) const override;
    E simplify() const override;
    E diff(const std::string& var) const override; // product rule
};

struct Power : Expr {
    E base;
    E exponent;
    Power(E b, E e): base(std::move(b)), exponent(std::move(e)) {}
    std::string str() const override;
    double eval(const Env& env) const override;
    E simplify() const override;
    E diff(const std::string& var) const override; // general power rule
};

// Factory helpers
inline E num(double v) { return std::make_shared<Number>(v); }
inline E sym(const std::string& n) { return std::make_shared<Symbol>(n); }
E sum(std::vector<E> ts);
E prod(std::vector<E> fs);
E pow(E b, E e);

// Utility
inline bool is_close(double a, double b, double eps=1e-12){ return std::fabs(a-b) < eps; }

} // namespace mf

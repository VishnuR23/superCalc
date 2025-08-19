
#include "mathforge/expr.hpp"
#include <algorithm>

namespace mf {

std::string Number::str() const {
    std::ostringstream oss; oss << value; return oss.str();
}
E Number::simplify() const { return std::make_shared<Number>(*this); }

double Symbol::eval(const Env& env) const {
    auto it = env.find(name);
    if (it==env.end()) throw std::runtime_error("Missing variable: " + name);
    return it->second;
}

std::string Sum::str() const {
    std::ostringstream oss;
    for (size_t i=0;i<terms.size();++i){
        if (i) oss << " + ";
        oss << terms[i]->str();
    }
    return oss.str();
}
double Sum::eval(const Env& env) const {
    double s=0; for (auto& t: terms) s += t->eval(env); return s;
}
E Sum::simplify() const {
    std::vector<E> flat;
    double constant = 0.0;
    for (auto& t : terms){
        auto ts = t->simplify();
        if (auto p = dynamic_cast<const Sum*>(ts.get())){
            for (auto& u : p->terms) flat.push_back(u);
        } else if (auto n = dynamic_cast<const Number*>(ts.get())){
            constant += n->value;
        } else flat.push_back(ts);
    }
    if (!is_close(constant,0.0)) flat.push_back(num(constant));
    if (flat.empty()) return num(0.0);
    if (flat.size()==1) return flat[0];
    return std::make_shared<Sum>(flat);
}
E Sum::diff(const std::string& var) const {
    std::vector<E> d;
    d.reserve(terms.size());
    for (auto& t : terms) d.push_back(t->diff(var));
    return sum(std::move(d))->simplify();
}

std::string Product::str() const {
    std::ostringstream oss;
    for (size_t i=0;i<factors.size();++i){
        if (i) oss << " * ";
        oss << factors[i]->str();
    }
    return oss.str();
}
double Product::eval(const Env& env) const {
    double p=1.0; for (auto& f: factors) p *= f->eval(env); return p;
}
E Product::simplify() const {
    std::vector<E> flat;
    double constant = 1.0;
    for (auto& f : factors){
        auto fs = f->simplify();
        if (auto p = dynamic_cast<const Product*>(fs.get())){
            for (auto& u : p->factors) flat.push_back(u);
        } else if (auto n = dynamic_cast<const Number*>(fs.get())){
            constant *= n->value;
        } else flat.push_back(fs);
    }
    if (is_close(constant,0.0)) return num(0.0);
    if (!is_close(constant,1.0)) flat.push_back(num(constant));
    if (flat.empty()) return num(1.0);
    if (flat.size()==1) return flat[0];
    return std::make_shared<Product>(flat);
}
E Product::diff(const std::string& var) const {
    std::vector<E> terms;
    for (size_t i=0;i<factors.size();++i){
        std::vector<E> fs;
        fs.reserve(factors.size());
        for (size_t j=0;j<factors.size();++j){
            if (i==j) fs.push_back(factors[j]->diff(var));
            else fs.push_back(factors[j]);
        }
        terms.push_back(prod(std::move(fs)));
    }
    return sum(std::move(terms))->simplify();
}

std::string Power::str() const {
    std::ostringstream oss; oss << "(" << base->str() << ")^(" << exponent->str() << ")"; return oss.str();
}
double Power::eval(const Env& env) const {
    return std::pow(base->eval(env), exponent->eval(env));
}
E Power::simplify() const {
    auto b = base->simplify();
    auto e = exponent->simplify();
    if (auto nb = dynamic_cast<const Number*>(b.get())){
        if (auto ne = dynamic_cast<const Number*>(e.get())){
            return num(std::pow(nb->value, ne->value));
        }
    }
    if (auto ne = dynamic_cast<const Number*>(e.get())){
        if (is_close(ne->value,1.0)) return b;
        if (is_close(ne->value,0.0)) return num(1.0);
    }
    return std::make_shared<Power>(b,e);
}
E Power::diff(const std::string& var) const {
    auto f = base; auto g = exponent;
    auto fp = f->diff(var);
    E out;
    if (auto nf = dynamic_cast<const Number*>(f.get())){
        double ln = std::log(nf->value);
        out = prod({ pow(f,g), sum({ prod({ num(ln), g->diff(var) }), prod({ g, fp, pow(f, num(-1)) }) }) });
    } else {
        out = prod({ pow(f,g), sum({ g->diff(var), prod({ g, fp, pow(f, num(-1)) }) }) });
    }
    return out->simplify();
}

// factories
E sum(std::vector<E> ts){ return std::make_shared<Sum>(std::move(ts)); }
E prod(std::vector<E> fs){ return std::make_shared<Product>(std::move(fs)); }
E pow(E b, E e){ return std::make_shared<Power>(std::move(b), std::move(e)); }

} // namespace mf

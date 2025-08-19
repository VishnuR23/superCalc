
#include "mathforge/parser.hpp"
#include <cctype>
#include <vector>
#include <stdexcept>

namespace mf {

static int prec(char op){
    switch(op){
        case '^': return 4;
        case '*': case '/': return 3;
        case '+': case '-': return 2;
        default: return 0;
    }
}
static bool right_assoc(char op){ return op=='^'; }

E parse(const std::string& s){
    std::vector<std::string> output;
    std::vector<char> ops;
    for (size_t i=0;i<s.size();){
        if (std::isspace((unsigned char)s[i])){ ++i; continue; }
        if (std::isdigit((unsigned char)s[i]) || (s[i]=='.')){
            size_t j=i+1;
            while (j<s.size() && (std::isdigit((unsigned char)s[j]) || s[j]=='.')) ++j;
            output.push_back(s.substr(i, j-i)); i=j; continue;
        }
        if (std::isalpha((unsigned char)s[i])){
            size_t j=i+1;
            while (j<s.size() && (std::isalnum((unsigned char)s[j]) || s[j]=='_')) ++j;
            output.push_back(s.substr(i, j-i)); i=j; continue;
        }
        char c = s[i];
        if (c=='('){ ops.push_back(c); ++i; continue; }
        if (c==')'){
            while (!ops.empty() && ops.back()!='('){ output.push_back(std::string(1, ops.back())); ops.pop_back(); }
            if (ops.empty()) throw std::runtime_error("Mismatched )");
            ops.pop_back(); ++i; continue;
        }
        if (c=='+'||c=='-'||c=='*'||c=='/'||c=='^'){
            while (!ops.empty()){
                char top=ops.back();
                if (top=='(') break;
                if ( (prec(top)>prec(c)) || (prec(top)==prec(c) && !right_assoc(c)) ){
                    output.push_back(std::string(1,top)); ops.pop_back();
                } else break;
            }
            ops.push_back(c); ++i; continue;
        }
        throw std::runtime_error(std::string("Unexpected char: ")+c);
    }
    while (!ops.empty()){
        if (ops.back()=='(') throw std::runtime_error("Mismatched (");
        output.push_back(std::string(1, ops.back())); ops.pop_back();
    }

    std::vector<E> st;
    auto pop2 = [&](){ auto b=st.back(); st.pop_back(); auto a=st.back(); st.pop_back(); return std::pair{a,b}; };
    for (auto& tok : output){
        if (tok.size()==1 && std::string("+-*/^").find(tok[0])!=std::string::npos){
            auto [a,b] = pop2();
            switch(tok[0]){
                case '+': st.push_back(sum({a,b})); break;
                case '-': st.push_back(sum({a, prod({ num(-1), b }) })); break;
                case '*': st.push_back(prod({a,b})); break;
                case '/': st.push_back(prod({a, pow(b, num(-1))})); break;
                case '^': st.push_back(pow(a,b)); break;
            }
        } else if (!tok.empty() && (std::isdigit((unsigned char)tok[0]) || tok[0]=='.')){
            st.push_back(num(std::stod(tok)));
        } else {
            st.push_back(sym(tok));
        }
    }
    if (st.size()!=1) throw std::runtime_error("Parse error");
    return st.back()->simplify();
}

} // namespace mf

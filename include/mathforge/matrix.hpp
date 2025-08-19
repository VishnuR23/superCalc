
#pragma once
#include <vector>
#include <string>
#include <sstream>
#include <stdexcept>
#include <cmath>
#include <utility>

namespace mf {

struct Matrix {
    int rows, cols;
    std::vector<double> a; // row-major

    Matrix(int r, int c): rows(r), cols(c), a(r*c, 0.0) {}
    static Matrix identity(int n){
        Matrix m(n,n); for (int i=0;i<n;++i) m(i,i)=1.0; return m;
    }

    double& operator()(int r, int c){ return a[r*cols + c]; }
    double  operator()(int r, int c) const { return a[r*cols + c]; }

    std::string str() const {
        std::ostringstream oss;
        for (int i=0;i<rows;++i){
            oss << "[ ";
            for (int j=0;j<cols;++j){
                oss << (*this)(i,j) << (j+1==cols ? "" : ", ");
            }
            oss << " ]\n";
        }
        return oss.str();
    }

    // Gaussian elimination with partial pivoting
    double det() const {
        if (rows!=cols) throw std::runtime_error("det: require square");
        Matrix m = *this;
        double sign = 1.0;
        double det = 1.0;
        for (int i=0;i<rows;++i){
            // pivot
            int piv = i;
            for (int r=i+1;r<rows;++r){
                if (std::fabs(m(r,i)) > std::fabs(m(piv,i))) piv=r;
            }
            if (std::fabs(m(piv,i)) < 1e-12) return 0.0;
            if (piv!=i){
                for (int c=i;c<cols;++c) std::swap(m(i,c), m(piv,c));
                sign *= -1.0;
            }
            double pv = m(i,i);
            det *= pv;
            for (int r=i+1;r<rows;++r){
                double f = m(r,i)/pv;
                for (int c=i;c<cols;++c){
                    m(r,c) -= f*m(i,c);
                }
            }
        }
        return sign*det;
    }

    Matrix inverse() const {
        if (rows!=cols) throw std::runtime_error("inverse: require square");
        int n = rows;
        Matrix m = *this;
        Matrix inv = identity(n);
        for (int i=0;i<n;++i){
            // pivot
            int piv = i;
            for (int r=i+1;r<n;++r){
                if (std::fabs(m(r,i)) > std::fabs(m(piv,i))) piv=r;
            }
            if (std::fabs(m(piv,i)) < 1e-12) throw std::runtime_error("singular");
            if (piv!=i){
                for (int c=0;c<n;++c){ std::swap(m(i,c), m(piv,c)); std::swap(inv(i,c), inv(piv,c)); }
            }
            double pv = m(i,i);
            for (int c=0;c<n;++c){ m(i,c) /= pv; inv(i,c) /= pv; }
            for (int r=0;r<n;++r){
                if (r==i) continue;
                double f = m(r,i);
                for (int c=0;c<n;++c){
                    m(r,c) -= f*m(i,c);
                    inv(r,c) -= f*inv(i,c);
                }
            }
        }
        return inv;
    }

    // Solve Ax = b (b is vector)
    std::vector<double> solve(const std::vector<double>& b) const {
        if (rows!=cols || (int)b.size()!=rows) throw std::runtime_error("solve: dimension mismatch");
        int n = rows;
        Matrix m = *this;
        std::vector<double> x = b;

        // forward elimination
        for (int i=0;i<n;++i){
            int piv = i;
            for (int r=i+1;r<n;++r){
                if (std::fabs(m(r,i)) > std::fabs(m(piv,i))) piv=r;
            }
            if (std::fabs(m(piv,i))<1e-12) throw std::runtime_error("singular");
            if (piv!=i){
                for (int c=i;c<n;++c) std::swap(m(i,c), m(piv,c));
                std::swap(x[i], x[piv]);
            }
            double pv = m(i,i);
            for (int r=i+1;r<n;++r){
                double f = m(r,i)/pv;
                for (int c=i;c<n;++c){
                    m(r,c) -= f*m(i,c);
                }
                x[r] -= f*x[i];
            }
        }
        // back substitution
        for (int i=n-1;i>=0;--i){
            double s = x[i];
            for (int c=i+1;c<n;++c) s -= m(i,c)*x[c];
            x[i] = s/m(i,i);
        }
        return x;
    }

    int rank() const {
        Matrix m = *this;
        int r=0;
        for (int c=0, row=0; c<cols && row<rows; ++c){
            int piv=row;
            for (int i=row+1;i<rows;++i) if (std::fabs(m(i,c))>std::fabs(m(piv,c))) piv=i;
            if (std::fabs(m(piv,c))<1e-12) continue;
            for (int j=c;j<cols;++j) std::swap(m(row,j), m(piv,j));
            double pv = m(row,c);
            for (int j=c;j<cols;++j) m(row,j) /= pv;
            for (int i=0;i<rows;++i){
                if (i==row) continue;
                double f = m(i,c);
                for (int j=c;j<cols;++j) m(i,j) -= f*m(row,j);
            }
            ++row; ++r;
        }
        return r;
    }
};

} // namespace mf

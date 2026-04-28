#include <iostream>
#include <stdexcept>
#include <vector>
using namespace std;

template <typename NumT>
class convergence_failure : public exception {
 public:
  const NumT value;
  convergence_failure(const NumT& v) : value(v) {};
  virtual const char* what() const throw() { return "Convergence failure"; }
};

template <typename NumT>
class Polynomial {
 private:
  vector<NumT> v;
  void deleteZero() {
    Polynomial temp(*this);
    typename vector<NumT>::reverse_iterator it = v.rbegin();
    while (it != v.rend()) {
      if (*it == NumT()) {
        ++it;
        v.pop_back();
      } else {
        break;
      }
    }
  }

 public:
  Polynomial() : v() {};

  void addTerm(const NumT& c, unsigned p) {
    if (p >= v.size()) {
      v.resize(p + 1, NumT());
    }
    v[p] += c;
    deleteZero();
  }

  Polynomial operator-() const {
    Polynomial temp(*this);
    typename vector<NumT>::iterator it = temp.v.begin();
    while (it != temp.v.end()) {
      *it = -*it;
      ++it;
    }
    return temp;
  }

  Polynomial operator+(const Polynomial& rhs) const {
    Polynomial temp(*this);
    typename vector<NumT>::const_iterator it = rhs.v.begin();
    while (it != rhs.v.end()) {
      temp.addTerm(*it, it - rhs.v.begin());
      ++it;
    }
    return temp;
  }
  Polynomial operator-(const Polynomial& rhs) const { return *this + (-rhs); }
  Polynomial operator*(const Polynomial& rhs) const {
    Polynomial temp;
    typename vector<NumT>::const_iterator it1 = v.begin();
    while (it1 != v.end()) {
      typename vector<NumT>::const_iterator it2 = rhs.v.begin();
      while (it2 != rhs.v.end()) {
        // c=*it, p=it-v.begin, (c1*c2)x^(p1+p2)
        temp.addTerm(*it1 * *it2, it1 - v.begin() + it2 - rhs.v.begin());
        ++it2;
      }
      ++it1;
    }
    return temp;
  }
  Polynomial operator*(const NumT& n) const {
    Polynomial temp(*this);
    typename vector<NumT>::iterator it = temp.v.begin();
    while (it != temp.v.end()) {
      *it = n * *it;
      ++it;
    }
    return temp;
  }

  Polynomial& operator+=(const Polynomial& rhs) {
    *this = *this + rhs;
    return *this;
  }
  Polynomial& operator-=(const Polynomial& rhs) {
    *this = *this - rhs;
    return *this;
  }
  Polynomial& operator*=(const Polynomial& rhs) {
    *this = *this * rhs;
    return *this;
  }
  Polynomial& operator*=(const NumT& rhs) {
    *this = *this * rhs;
    return *this;
  }

  bool operator==(const Polynomial& rhs) const {
    if (v.size() != rhs.v.size()) {
      return false;
    }
    for (size_t i = 0; i < v.size(); i++) {
      if (v[i] != rhs.v[i]) {
        return false;
      }
    }
    return true;
  }
  bool operator!=(const Polynomial& rhs) const { return !(*this == rhs); }

  template <typename N>
  friend std::ostream& operator<<(std::ostream& os, const Polynomial<N>& p);

  NumT eval(const NumT& x) const {
    NumT ans = NumT();
    for (size_t i = 0; i < v.size(); i++) {
      ans += v[i] * pow(x, i);
    }
    return ans;
  }
  NumT operator()(const NumT& x) const { return eval(x); }
  Polynomial derivative() const {
    Polynomial ans;
    for (size_t i = 1; i < v.size(); i++) {
      ans.addTerm(NumT(i) * v[i], i - 1);
    }
    return ans;
  }

  template <typename T>
  friend class Polynomial;
  template <typename OtherNumT>
  Polynomial<OtherNumT> convert() const {
    Polynomial<OtherNumT> ans;
    for (size_t i = 1; i < v.size(); i++) {
      OtherNumT newCoefficient(v[i]);
      ans.addTerm(newCoefficient, i);
    }
    return ans;
  }

  template <typename ToleranceT>
  NumT findZero(NumT x, unsigned maxSteps, const ToleranceT& tolerance,
                const ToleranceT& deriv_tolerance) {
    Polynomial<NumT> deriv = derivative();
    for (unsigned stepsLeft = maxSteps; stepsLeft > 0; stepsLeft--) {
      NumT y = eval(x);
      NumT z = deriv.eval(x);
      // std::cout << stepsLeft << " step remaining x= " << x << ", f(x) = " <<
      // y
      //           << ", f'(x) = " << z << "\n";
      if (z == NumT()) {
        throw convergence_failure<NumT>(x);
      }
      x = x - y / z;  // x=x - f(x)/f'(x)
      if (std::abs(eval(x)) <= tolerance) {
        return x;
      }
    }
    throw convergence_failure<NumT>(x);
  }
};

template <typename N>
std::ostream& operator<<(std::ostream& os, const Polynomial<N>& p) {
  if (p.v.empty()) {
    os << N();
  } else {
    typename vector<N>::const_reverse_iterator it = p.v.rbegin();
    while (it != p.v.rend()) {
      if (*it != N()) {
        if (it != p.v.rbegin()) {
          os << " + ";
        }
        os << *it << "*x^" << p.v.size() - 1 - distance(p.v.rbegin(), it);
        ;
      }
      ++it;
    }
  }
  return os;
}

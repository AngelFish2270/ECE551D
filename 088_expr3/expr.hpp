#include <sstream>
#include <string>
using namespace std;

class Expression {
 public:
  Expression() {};
  virtual ~Expression() {};
  virtual string toString() const = 0;
  virtual long evaluate() const = 0;
};

class NumExpression : public Expression {
 private:
  long num;

 public:
  NumExpression(long num) : num(num) {};
  virtual string toString() const {
    stringstream s;
    s << num;
    return s.str();
  }
  virtual long evaluate() const { return num; };
};

class TwoExpression : public Expression {
 protected:
  char op;
  Expression* lhs;
  Expression* rhs;

 public:
  TwoExpression(char op, Expression* lhs, Expression* rhs)
      : op(op), lhs(lhs), rhs(rhs) {}
  virtual ~TwoExpression() {
    delete lhs;
    delete rhs;
  }
  virtual string toString() const {
    stringstream s;
    s << "(" << lhs->toString() << " " << op << " " << rhs->toString() << ")";
    return s.str();
  }
  virtual long evaluate() const = 0;
};

class PlusExpression : public TwoExpression {
 public:
  PlusExpression(Expression* lhs, Expression* rhs)
      : TwoExpression('+', lhs, rhs) {}
  virtual long evaluate() const { return lhs->evaluate() + rhs->evaluate(); }
};

class MinusExpression : public TwoExpression {
 public:
  MinusExpression(Expression* lhs, Expression* rhs)
      : TwoExpression('-', lhs, rhs) {}
  virtual long evaluate() const { return lhs->evaluate() - rhs->evaluate(); }
};

class TimesExpression : public TwoExpression {
 public:
  TimesExpression(Expression* lhs, Expression* rhs)
      : TwoExpression('*', lhs, rhs) {}
  virtual long evaluate() const { return lhs->evaluate() * rhs->evaluate(); }
};

class DivExpression : public TwoExpression {
 public:
  DivExpression(Expression* lhs, Expression* rhs)
      : TwoExpression('/', lhs, rhs) {}
  virtual long evaluate() const { return lhs->evaluate() / rhs->evaluate(); }
};
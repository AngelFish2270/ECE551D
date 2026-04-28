#ifndef __T_MATRIX_H___
#define __T_MATRIX_H___

#include <assert.h>

#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;

template <typename T>
class Matrix {
 private:
  int numRows;
  int numColumns;
  vector<vector<T> > rows;

 public:
  Matrix() : numRows(0), numColumns(0), rows() {}
  Matrix(int r, int c)
      : numRows(r), numColumns(c), rows(vector<vector<T> >(r)) {
    for (int i = 0; i < r; i++) {
      rows[i] = vector<T>(c);
    }
  }

  int getRows() const { return numRows; }
  int getColumns() const { return numColumns; }

  vector<T>& operator[](int index) {
    assert(0 <= index && index < numRows);
    return rows[index];
  }
  const vector<T>& operator[](int index) const {
    assert(0 <= index && index < numRows);
    return rows[index];
  }

  bool operator==(const Matrix& rhs) const {
    if (numRows != rhs.numRows || numColumns != rhs.numColumns) {
      return false;
    }
    for (int i = 0; i < numRows; i++) {
      for (int j = 0; j < numColumns; j++) {
        if (rows[i][j] != rhs[i][j]) {
          return false;
        }
      }
    }
    return true;
  }
  Matrix operator+(const Matrix& rhs) const {
    assert(numRows == rhs.numRows);
    assert(numColumns == rhs.numColumns);
    Matrix ans(*this);
    for (int i = 0; i < numRows; i++) {
      for (int j = 0; j < numColumns; j++) {
        ans[i][j] += rhs[i][j];
      }
    }
    return ans;
  }
};

template <typename T>
std::ostream& operator<<(std::ostream& s, const Matrix<T>& rhs) {
  s << "[ ";
  for (int i = 0; i < rhs.getRows(); i++) {
    if (i != 0) {
      s << ",\n";
    }
    s << "{";
    for (int j = 0; j < rhs.getColumns(); j++) {
      if (j != 0) {
        s << ", ";
      }
      s << rhs[i][j];
    }
    s << "}";
  }
  s << " ]";
  return s;
}
#endif

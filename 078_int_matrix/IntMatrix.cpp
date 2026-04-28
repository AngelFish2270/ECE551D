#include "IntMatrix.h"

IntMatrix::IntMatrix() : numRows(0), numColumns(0), rows(NULL) {}
IntMatrix::IntMatrix(int r, int c) : numRows(r), numColumns(c), rows(NULL) {
  rows = new IntArray*[r];
  for (int i = 0; i < numRows; i++) {
    rows[i] = new IntArray(c);
  }
}
IntMatrix::IntMatrix(const IntMatrix& rhs)
    : numRows(rhs.numRows), numColumns(rhs.numColumns), rows(NULL) {
  rows = new IntArray*[numRows];
  for (int i = 0; i < numRows; i++) {
    rows[i] = new IntArray(rhs[i]);
  }
}
IntMatrix::~IntMatrix() {
  for (int i = 0; i < numRows; i++) {
    delete rows[i];
  }
  delete[] rows;
}
IntMatrix& IntMatrix::operator=(const IntMatrix& rhs) {
  if (this != &rhs) {
    IntMatrix temp(rhs);
    std::swap(numRows, temp.numRows);
    std::swap(numColumns, temp.numColumns);
    std::swap(rows, temp.rows);
  }
  return *this;
}

int IntMatrix::getRows() const { return numRows; }
int IntMatrix::getColumns() const { return numColumns; }

IntArray& IntMatrix::operator[](int index) {
  assert(0 <= index && index < numRows);
  return *rows[index];
}
const IntArray& IntMatrix::operator[](int index) const {
  assert(0 <= index && index < numRows);
  return *rows[index];
}

bool IntMatrix::operator==(const IntMatrix& rhs) const {
  if (numRows != rhs.numRows || numColumns != rhs.numColumns) {
    return false;
  }
  for (int i = 0; i < numRows; i++) {
    for (int j = 0; j < numColumns; j++) {
      if ((*this)[i] != rhs[i]) {
        return false;
      }
    }
  }
  return true;
}

IntMatrix IntMatrix::operator+(const IntMatrix& rhs) const {
  assert(numRows == rhs.numRows);
  assert(numColumns == rhs.numColumns);
  IntMatrix ans(*this);
  for (int i = 0; i < numRows; i++) {
    for (int j = 0; j < numColumns; j++) {
      ans[i][j] += rhs[i][j];
    }
  }
  return ans;
}

std::ostream& operator<<(std::ostream& s, const IntMatrix& rhs) {
  s << "[ ";
  for (int i = 0; i < rhs.getRows(); i++) {
    if (i != 0) {
      s << ",\n";
    }
    s << rhs[i];
  }
  s << " ]";
  return s;
}

#include <iostream>
#include <ctime>
#include <compare>
#include <cstdlib>

class SimpleMatrix {
    size_t rows = 0;
    size_t columns = 0;
    size_t sizeNumber = 0;

    size_t **arr;
    void deleteMatrix();
public:
    class ProxyRow {
        size_t* rowPtr;
        size_t total_columns;
    public:

        ProxyRow(size_t* rowPtr, size_t columns) : rowPtr(rowPtr), total_columns(columns) {}

        size_t& operator[](size_t j) {
            if (j >= total_columns) throw std::out_of_range("Out of range!");
            return rowPtr[j];
        }

        size_t operator[](size_t j) const {
            if (j >= total_columns) throw std::out_of_range("Out of range!");
            return rowPtr[j];
        }
    };

    SimpleMatrix();
    SimpleMatrix(size_t rows, size_t columns);
    SimpleMatrix(const SimpleMatrix& obj);
    SimpleMatrix(SimpleMatrix&& obj) noexcept;
    ~SimpleMatrix();

    size_t size();
    void FullFillMatrix(size_t value);
    void FullFillRandomMatrix(size_t limit);

    friend std::ostream& operator<<(std::ostream& os, const SimpleMatrix& matrix);
    SimpleMatrix& operator= (const SimpleMatrix& obj);
    SimpleMatrix& operator= (SimpleMatrix&& obj) noexcept;
    std::strong_ordering operator<=>(const SimpleMatrix& obj) const;
    bool operator==(const SimpleMatrix& obj) const;
    ProxyRow operator[](size_t i);
    ProxyRow operator[](size_t i) const;
};

bool SimpleMatrix::operator==(const SimpleMatrix& obj) const {
    if (this->rows != obj.rows || this->columns != obj.columns) return false;

    for (size_t k = 0; k < rows * columns; ++k) {
        size_t i = k / columns;
        size_t j = k % columns;
        if (this->arr[i][j] != obj.arr[i][j]) return false;
    }
    return true;
}

void SimpleMatrix::deleteMatrix() {
    for (size_t k = 0; k < rows ; ++k) {
        delete[] arr[k];
    }
    delete[] arr;
}

std::strong_ordering SimpleMatrix::operator<=>(const SimpleMatrix &obj) const {
    auto cmp_rows = this->rows <=> obj.rows;
    if (cmp_rows != 0) return cmp_rows;

    auto cmp_columns = this->columns <=> obj.columns;
    if (cmp_columns != 0) return cmp_columns;

    for (size_t k = 0; k < rows * columns; ++k) {
        size_t i = k / columns;
        size_t j = k % columns;

        auto cmp_el = this->arr[i][j] <=> obj.arr[i][j];
        if (cmp_el != 0) return cmp_el;
    }
    return std::strong_ordering::equal;
}

SimpleMatrix& SimpleMatrix::operator= (const SimpleMatrix& obj) {
    if (this == &obj) return *this;

    deleteMatrix();

    this->rows = obj.rows;
    this->columns = obj.columns;
    this->sizeNumber = obj.sizeNumber;

    arr = new size_t *[rows];
    for (size_t i = 0; i < rows; ++i) {
        arr[i] = new size_t[columns];
    }

    for (size_t k = 0; k < obj.rows * obj.columns; ++k) {
        size_t i = k / columns;
        size_t j = k % columns;
        this->arr[i][j] = obj.arr[i][j];
    }
    return *this;
}

SimpleMatrix &SimpleMatrix::operator=(SimpleMatrix &&obj) noexcept {
    if (*this == obj) return *this;

    deleteMatrix();

    this->rows = obj.rows;
    this->columns = obj.columns;
    this->sizeNumber = obj.sizeNumber;

    this->arr = obj.arr;

    obj.arr = nullptr;

    obj.rows = 0;
    obj.columns = 0;
    obj.sizeNumber = 0;

    return *this;
}

SimpleMatrix::ProxyRow SimpleMatrix::operator[](size_t i) {
    if (i >= rows) throw std::out_of_range("Out of range");
    return ProxyRow(arr[i], columns);
}

SimpleMatrix::ProxyRow SimpleMatrix::operator[](size_t i) const {
    if (i >= rows) throw std::out_of_range("Out of range");
    return ProxyRow(arr[i], columns);
}

SimpleMatrix::SimpleMatrix() {
    this->rows = 0;
    this->columns = 0;

    sizeNumber = rows * columns;
    arr = new size_t *[rows];

    for (size_t i = 0; i < rows; ++i) {
        arr[i] = new size_t[columns];
    }
}

SimpleMatrix::SimpleMatrix(size_t rows, size_t columns) {
    this->rows = rows;
    this->columns = columns;

    sizeNumber = rows * columns;
    arr = new size_t *[rows];

    for (size_t i = 0; i < rows; ++i) {
        arr[i] = new size_t[columns];
    }
}

SimpleMatrix::SimpleMatrix(const SimpleMatrix& other) {
    this->rows = other.rows;
    this->columns = other.columns;
    this->sizeNumber = other.sizeNumber;

    arr = new size_t *[rows];
    for (size_t i = 0; i < rows; ++i) {
        arr[i] = new size_t[columns];
    }

    for (size_t k = 0; k < other.rows * other.columns; ++k) {
        size_t i = k / columns;
        size_t j = k % columns;
        arr[i][j] = other.arr[i][j];
    }
}

SimpleMatrix::SimpleMatrix(SimpleMatrix &&obj) noexcept {
    this->rows = obj.rows;
    this->columns = obj.columns;
    this->sizeNumber = obj.sizeNumber;

    this->arr = obj.arr;

    obj.arr = nullptr;
    obj.rows = 0;
    obj.columns = 0;
    obj.sizeNumber = 0;
}

SimpleMatrix::~SimpleMatrix() {
    if (arr == nullptr) return;

    deleteMatrix();
}

size_t SimpleMatrix::size() {
    return sizeNumber;
}

void SimpleMatrix::FullFillMatrix(size_t value) {
    for (size_t k = 0; k < rows * columns; ++k) {
        size_t i = k / columns;
        size_t j = k % columns;
        arr[i][j] = value;
    }
}

void SimpleMatrix::FullFillRandomMatrix(size_t limit) {
    for (size_t k = 0; k < rows * columns; ++k) {
        size_t i = k / columns;
        size_t j = k % columns;
        arr[i][j] = rand() % limit;
    }
}

std::ostream &operator<<(std::ostream &os, const SimpleMatrix &matrix) {
    for (size_t k = 0; k < matrix.rows * matrix.columns; ++k) {
        size_t i = k / matrix.columns;
        size_t j = k % matrix.columns;
        os << matrix.arr[i][j] << ' ';
        if ((k + 1) % matrix.columns == 0) os << "\n";
    }
    return os;
}

int main() {
    std::ios_base::sync_with_stdio(false);

    srand(time(NULL));

    // Your code
}
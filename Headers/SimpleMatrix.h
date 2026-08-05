//
// Created by konor on 8/5/26.
//

#ifndef SIMPLEMATRIX_SIMPLEMATRIX_H
#define SIMPLEMATRIX_SIMPLEMATRIX_H

#include <iostream>
#include <compare>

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


#endif //SIMPLEMATRIX_SIMPLEMATRIX_H

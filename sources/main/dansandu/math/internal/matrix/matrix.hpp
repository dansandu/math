#pragma once

#include "dansandu/journey/exception.hpp"
#include "dansandu/math/common.hpp"
#include "dansandu/math/internal/matrix/common.hpp"
#include "dansandu/math/internal/matrix/data_storage_constant_view.hpp"
#include "dansandu/math/internal/matrix/data_storage_heap.hpp"
#include "dansandu/math/internal/matrix/data_storage_stack.hpp"
#include "dansandu/math/internal/matrix/data_storage_view.hpp"

#include <algorithm>
#include <sstream>

namespace dansandu::math::matrix
{

template<typename T = double, size_type M = dynamic, size_type N = dynamic>
using Matrix = MatrixImplementation<T, M, N, getDataStorageStrategy<T>(M, N)>;

template<typename T = double, size_type M = dynamic, size_type N = dynamic>
using MatrixView = MatrixImplementation<T, M, N, DataStorageStrategy::view>;

template<typename T = double, size_type M = dynamic, size_type N = dynamic>
using ConstantMatrixView = MatrixImplementation<T, M, N, DataStorageStrategy::constantView>;

template<typename T, size_type M, size_type N, size_type MM, size_type NN>
using StaticMatrix =
    MatrixImplementation<T, M != dynamic ? M : MM, N != dynamic ? N : NN, getDataStorageStrategy<T>(M, N)>;

template<typename T, size_type M, size_type N, DataStorageStrategy S>
class MatrixImplementation
{
public:
    static_assert(M >= 0 || M == dynamic, "matrix static rows must be positive or dynamic");
    static_assert(N >= 0 || N == dynamic, "matrix static columns must be positive or dynamic");
    static_assert((M == 0) == (N == 0), "zero static rows imply zero static columns and vice-versa");

    using value_type = T;
    using iterator = typename DataStorage<T, M, N, S>::iterator;
    using const_iterator = typename DataStorage<T, M, N, S>::const_iterator;

    static constexpr auto staticRowCount = M;

    static constexpr auto staticColumnCount = N;

    static constexpr auto dataStorageStrategy = S;

    MatrixImplementation(const MatrixImplementation& other) = default;

    MatrixImplementation(MatrixImplementation&& other) noexcept = default;

    MatrixImplementation& operator=(const MatrixImplementation& other) = default;

    MatrixImplementation& operator=(MatrixImplementation&& other) noexcept = default;

    MatrixImplementation()
        requires(isContainer(S))
    {
    }

    template<size_type L>
        requires(isContainer(S) && isVectorOfLength(M, N, L))
    explicit MatrixImplementation(const T (&array)[L]) : dataStorage_{array}
    {
    }

    template<size_type MM, size_type NN>
        requires(isContainer(S) && dimensionsMatch(M, N, MM, NN))
    explicit MatrixImplementation(const T (&array)[MM][NN]) : dataStorage_{array}
    {
    }

    MatrixImplementation(size_type rows, size_type columns, const T& fillValue = 0)
        requires(isContainer(S))
        : dataStorage_{rows, columns, fillValue}
    {
    }

    MatrixImplementation(size_type rows, size_type columns, std::vector<T> buffer)
        requires(isHeapContainer(S))
        : dataStorage_{rows, columns, std::move(buffer)}
    {
    }

    template<typename IteratorBegin, typename IteratorEnd>
        requires(isContainer(S))
    MatrixImplementation(size_type rows, size_type columns, IteratorBegin sourceBegin, IteratorEnd sourceEnd)
        : dataStorage_{rows, columns, sourceBegin, sourceEnd}
    {
    }

    MatrixImplementation(size_type viewRowCount, size_type viewColumnCount, size_type sourceRowCount,
                         size_type sourceColumnCount, T* viewBegin, ReferenceTracker* const referenceTracker)
        requires(isView(S))
        : dataStorage_{viewRowCount, viewColumnCount, sourceRowCount, sourceColumnCount, viewBegin, referenceTracker}
    {
    }

    MatrixImplementation(size_type viewRowCount, size_type viewColumnCount, size_type sourceRowCount,
                         size_type sourceColumnCount, const T* viewBegin, ReferenceTracker* const referenceTracker)
        requires(isConstantView(S))
        : dataStorage_{viewRowCount, viewColumnCount, sourceRowCount, sourceColumnCount, viewBegin, referenceTracker}
    {
    }

    template<size_type MM, size_type NN, DataStorageStrategy SS>
        requires(isContainer(S) && dimensionsMatch(M, N, MM, NN) && isDifferentInstantiation(M, N, S, MM, NN, SS))
    explicit MatrixImplementation(const MatrixImplementation<T, MM, NN, SS>& other)
        : dataStorage_{other.rowCount(), other.columnCount(), other.cbegin(), other.cend()}
    {
    }

    template<size_type MM, size_type NN, DataStorageStrategy SS>
        requires(isView(S) && isContainer(SS) && dimensionsMatch(M, N, MM, NN) &&
                 isDifferentInstantiation(M, N, S, MM, NN, SS))
    MatrixImplementation(MatrixImplementation<T, MM, NN, SS>& other)
        : dataStorage_{other.rowCount(),          other.columnCount(), other.sourceRowCount(),
                       other.sourceColumnCount(), other.data(),        other.referenceTracker()}
    {
    }

    template<size_type MM, size_type NN, DataStorageStrategy SS>
        requires((isConstantView(S) || (isView(S) && isView(SS))) && dimensionsMatch(M, N, MM, NN) &&
                 isDifferentInstantiation(M, N, S, MM, NN, SS))
    MatrixImplementation(const MatrixImplementation<T, MM, NN, SS>& other)
        : dataStorage_{other.rowCount(),          other.columnCount(), other.sourceRowCount(),
                       other.sourceColumnCount(), other.data(),        other.referenceTracker()}
    {
    }

    template<size_type MM, size_type NN, DataStorageStrategy SS>
        requires(isView(S) && dimensionsMatch(M, N, MM, NN))
    void deepCopy(const MatrixImplementation<T, MM, NN, SS>& other) const
    {
        if constexpr (isDynamicMatrix(M, N) || isDynamicMatrix(MM, NN))
        {
            if (!matrixDimensionsMatch(*this, other))
            {
                THROW(std::logic_error, "cannot copy matrices ", rowCount(), "x", columnCount(), " and ",
                      other.rowCount(), "x", other.columnCount(), " -- matrix dimensions do not match");
            }
        }
        std::copy(other.cbegin(), other.cend(), begin());
    }

    template<size_type MM, size_type NN, DataStorageStrategy SS>
        requires(isContainer(S) && dimensionsMatch(M, N, MM, NN))
    auto& operator+=(const MatrixImplementation<T, MM, NN, SS>& other)
    {
        if constexpr (isDynamicMatrix(M, N) || isDynamicMatrix(MM, NN))
        {
            if (!matrixDimensionsMatch(*this, other))
            {
                THROW(std::logic_error, "cannot add matrices ", rowCount(), "x", columnCount(), " and ",
                      other.rowCount(), "x", other.columnCount(), " -- matrix dimensions do not match");
            }
        }
        std::transform(cbegin(), cend(), other.cbegin(), begin(),
                       [](const auto& left, const auto& right) { return left + right; });
        return *this;
    }

    template<size_type MM, size_type NN, DataStorageStrategy SS>
        requires(isView(S) && dimensionsMatch(M, N, MM, NN))
    auto& operator+=(const MatrixImplementation<T, MM, NN, SS>& other) const
    {
        if constexpr (isDynamicMatrix(M, N) || isDynamicMatrix(MM, NN))
        {
            if (!matrixDimensionsMatch(*this, other))
            {
                THROW(std::logic_error, "cannot add matrices ", rowCount(), "x", columnCount(), " and ",
                      other.rowCount(), "x", other.columnCount(), " -- matrix dimensions do not match");
            }
        }
        std::transform(cbegin(), cend(), other.cbegin(), begin(),
                       [](const auto& left, const auto& right) { return left + right; });
        return *this;
    }

    template<size_type MM, size_type NN, DataStorageStrategy SS>
        requires(isContainer(S) && dimensionsMatch(M, N, MM, NN))
    auto& operator-=(const MatrixImplementation<T, MM, NN, SS>& other)
    {
        if constexpr (isDynamicMatrix(M, N) || isDynamicMatrix(MM, NN))
        {
            if (!matrixDimensionsMatch(*this, other))
            {
                THROW(std::logic_error, "cannot subtract matrices ", rowCount(), "x", columnCount(), " and ",
                      other.rowCount(), "x", other.columnCount(), " -- matrix dimensions do not match");
            }
        }
        std::transform(cbegin(), cend(), other.cbegin(), begin(),
                       [](const auto& left, const auto& right) { return left - right; });
        return *this;
    }

    template<size_type MM, size_type NN, DataStorageStrategy SS>
        requires(isView(S) && dimensionsMatch(M, N, MM, NN))
    auto& operator-=(const MatrixImplementation<T, MM, NN, SS>& other) const
    {
        if constexpr (isDynamicMatrix(M, N) || isDynamicMatrix(MM, NN))
        {
            if (!matrixDimensionsMatch(*this, other))
            {
                THROW(std::logic_error, "cannot subtract matrices ", rowCount(), "x", columnCount(), " and ",
                      other.rowCount(), "x", other.columnCount(), " -- matrix dimensions do not match");
            }
        }
        std::transform(cbegin(), cend(), other.cbegin(), begin(),
                       [](const auto& left, const auto& right) { return left - right; });
        return *this;
    }

    template<typename U>
        requires(isContainer(S) && CompoundMatrixScalar<T, U>)
    auto& operator+=(const U& scalar)
    {
        std::transform(cbegin(), cend(), begin(),
                       [scalar = static_cast<T>(scalar)](const auto& element) { return element + scalar; });
        return *this;
    }

    template<typename U>
        requires(isView(S) && CompoundMatrixScalar<T, U>)
    auto& operator+=(const U& scalar) const
    {
        std::transform(cbegin(), cend(), begin(),
                       [scalar = static_cast<T>(scalar)](const auto& element) { return element + scalar; });
        return *this;
    }

    template<typename U>
        requires(isContainer(S) && CompoundMatrixScalar<T, U>)
    auto& operator-=(const U& scalar)
    {
        std::transform(cbegin(), cend(), begin(),
                       [scalar = static_cast<T>(scalar)](const auto& element) { return element - scalar; });
        return *this;
    }

    template<typename U>
        requires(isView(S) && CompoundMatrixScalar<T, U>)
    auto& operator-=(const U& scalar) const
    {
        std::transform(cbegin(), cend(), begin(),
                       [scalar = static_cast<T>(scalar)](const auto& element) { return element - scalar; });
        return *this;
    }

    template<typename U>
        requires(isContainer(S) && CompoundMatrixScalar<T, U>)
    auto& operator*=(const U& scalar)
    {
        std::transform(cbegin(), cend(), begin(),
                       [scalar = static_cast<T>(scalar)](const auto& element) { return element * scalar; });
        return *this;
    }

    template<typename U>
        requires(isView(S) && CompoundMatrixScalar<T, U>)
    auto& operator*=(const U& scalar) const
    {
        std::transform(cbegin(), cend(), begin(),
                       [scalar = static_cast<T>(scalar)](const auto& element) { return element * scalar; });
        return *this;
    }

    template<typename U>
        requires(isContainer(S) && CompoundMatrixScalar<T, U>)
    auto& operator/=(const U& scalar)
    {
        std::transform(cbegin(), cend(), begin(),
                       [scalar = static_cast<T>(scalar)](const auto& element) { return element / scalar; });
        return *this;
    }

    template<typename U>
        requires(isView(S) && CompoundMatrixScalar<T, U>)
    auto& operator/=(const U& scalar) const
    {
        std::transform(cbegin(), cend(), begin(),
                       [scalar = static_cast<T>(scalar)](const auto& element) { return element / scalar; });
        return *this;
    }

    auto operator-() const
    {
        auto copy = Matrix<T, M, N>{*this};
        std::transform(cbegin(), cend(), copy.begin(), [](const auto& element) { return -element; });
        return copy;
    }

    auto& operator()(size_type row, size_type column)
        requires(isContainer(S) && !isNullMatrix(M, N))
    {
        if (canSubscript(rowCount(), columnCount(), row, column))
        {
            return unsafeSubscript(row, column);
        }
        else
        {
            THROW(std::out_of_range, "cannot index the (", row, ", ", column, ") element in a ", rowCount(), "x",
                  columnCount(), " matrix");
        }
    }

    auto& operator()(size_type row, size_type column) const
        requires(isView(S) && !isNullMatrix(M, N))
    {
        if (canSubscript(rowCount(), columnCount(), row, column))
        {
            return unsafeSubscript(row, column);
        }
        else
        {
            THROW(std::out_of_range, "cannot index the (", row, ", ", column, ") element in a ", rowCount(), "x",
                  columnCount(), " matrix");
        }
    }

    const auto& operator()(size_type row, size_type column) const
        requires(!isView(S) && !isNullMatrix(M, N))
    {
        if (canSubscript(rowCount(), columnCount(), row, column))
        {
            return unsafeSubscript(row, column);
        }
        else
        {
            THROW(std::out_of_range, "cannot index the (", row, ", ", column, ") element in a ", rowCount(), "x",
                  columnCount(), " matrix");
        }
    }

    auto& operator()(size_type coordinate)
        requires(isContainer(S) && isVector(M, N))
    {
        if (canSubscript(rowCount(), columnCount(), coordinate))
        {
            return unsafeSubscript(coordinate);
        }
        else
        {
            THROW(std::out_of_range, "cannot index the ", coordinate, "th element of a ", rowCount(), "x",
                  columnCount(), " matrix");
        }
    }

    auto& operator()(size_type coordinate) const
        requires(isView(S) && isVector(M, N))
    {
        if (canSubscript(rowCount(), columnCount(), coordinate))
        {
            return unsafeSubscript(coordinate);
        }
        else
        {
            THROW(std::out_of_range, "cannot index the ", coordinate, "th element of a ", rowCount(), "x",
                  columnCount(), " matrix");
        }
    }

    const auto& operator()(size_type coordinate) const
        requires(!isView(S) && isVector(M, N))
    {
        if (canSubscript(rowCount(), columnCount(), coordinate))
        {
            return unsafeSubscript(coordinate);
        }
        else
        {
            THROW(std::out_of_range, "cannot index the ", coordinate, "th element of a ", rowCount(), "x",
                  columnCount(), " matrix");
        }
    }

    auto rowCount() const
    {
        return dataStorage_.rowCount();
    }

    auto columnCount() const
    {
        return dataStorage_.columnCount();
    }

    auto sourceRowCount() const
    {
        return dataStorage_.sourceRowCount();
    }

    auto sourceColumnCount() const
    {
        return dataStorage_.sourceColumnCount();
    }

    auto length() const
        requires(isVector(M, N))
    {
        if (rowCount() == 1 || columnCount() == 1)
        {
            return rowCount() * columnCount();
        }
        else
        {
            THROW(std::logic_error, "cannot get the length of a matrix that is not a vector");
        }
    }

    auto& unsafeSubscript(size_type row, size_type column)
        requires(isContainer(S))
    {
        return dataStorage_.unsafeSubscript(row, column);
    }

    auto& unsafeSubscript(size_type row, size_type column) const
        requires(isView(S))
    {
        return dataStorage_.unsafeSubscript(row, column);
    }

    const auto& unsafeSubscript(size_type row, size_type column) const
        requires(!isView(S))
    {
        return dataStorage_.unsafeSubscript(row, column);
    }

    auto& unsafeSubscript(size_type coordinate)
        requires(isContainer(S))
    {
        return dataStorage_.unsafeSubscript(coordinate);
    }

    auto& unsafeSubscript(size_type coordinate) const
        requires(isView(S))
    {
        return dataStorage_.unsafeSubscript(coordinate);
    }

    const auto& unsafeSubscript(size_type coordinate) const
        requires(!isView(S))
    {
        return dataStorage_.unsafeSubscript(coordinate);
    }

    auto& x()
        requires(isContainer(S) && isVectorOfMinimumLength(M, N, 1))
    {
        if (canSubscript(rowCount(), columnCount(), 0))
        {
            return unsafeSubscript(0);
        }
        else
        {
            THROW(std::out_of_range, "cannot get the x coordinate of a ", rowCount(), "x", columnCount(), " matrix");
        }
    }

    auto& x() const
        requires(isView(S) && isVectorOfMinimumLength(M, N, 1))
    {
        if (canSubscript(rowCount(), columnCount(), 0))
        {
            return unsafeSubscript(0);
        }
        else
        {
            THROW(std::out_of_range, "cannot get the x coordinate of a ", rowCount(), "x", columnCount(), " matrix");
        }
    }

    const auto& x() const
        requires(!isView(S) && isVectorOfMinimumLength(M, N, 1))
    {
        if (canSubscript(rowCount(), columnCount(), 0))
        {
            return unsafeSubscript(0);
        }
        else
        {
            THROW(std::out_of_range, "cannot get the x coordinate of a ", rowCount(), "x", columnCount(), " matrix");
        }
    }

    auto& y()
        requires(isContainer(S) && isVectorOfMinimumLength(M, N, 2))
    {
        if (canSubscript(rowCount(), columnCount(), 1))
        {
            return unsafeSubscript(1);
        }
        else
        {
            THROW(std::out_of_range, "cannot get the y coordinate of a ", rowCount(), "x", columnCount(), " matrix");
        }
    }

    auto& y() const
        requires(isView(S) && isVectorOfMinimumLength(M, N, 2))
    {
        if (canSubscript(rowCount(), columnCount(), 1))
        {
            return unsafeSubscript(1);
        }
        else
        {
            THROW(std::out_of_range, "cannot get the y coordinate of a ", rowCount(), "x", columnCount(), " matrix");
        }
    }

    const auto& y() const
        requires(!isView(S) && isVectorOfMinimumLength(M, N, 2))
    {
        if (canSubscript(rowCount(), columnCount(), 1))
        {
            return unsafeSubscript(1);
        }
        else
        {
            THROW(std::out_of_range, "cannot get the y coordinate of a ", rowCount(), "x", columnCount(), " matrix");
        }
    }

    auto& z()
        requires(isContainer(S) && isVectorOfMinimumLength(M, N, 3))
    {
        if (canSubscript(rowCount(), columnCount(), 2))
        {
            return unsafeSubscript(2);
        }
        else
        {
            THROW(std::out_of_range, "cannot get the z coordinate of a ", rowCount(), "x", columnCount(), " matrix");
        }
    }

    auto& z() const
        requires(isView(S) && isVectorOfMinimumLength(M, N, 3))
    {
        if (canSubscript(rowCount(), columnCount(), 2))
        {
            return unsafeSubscript(2);
        }
        else
        {
            THROW(std::out_of_range, "cannot get the z coordinate of a ", rowCount(), "x", columnCount(), " matrix");
        }
    }

    const auto& z() const
        requires(!isView(S) && isVectorOfMinimumLength(M, N, 3))
    {
        if (canSubscript(rowCount(), columnCount(), 2))
        {
            return unsafeSubscript(2);
        }
        else
        {
            THROW(std::out_of_range, "cannot get the z coordinate of a ", rowCount(), "x", columnCount(), " matrix");
        }
    }

    auto& w()
        requires(isContainer(S) && isVectorOfMinimumLength(M, N, 4))
    {
        if (canSubscript(rowCount(), columnCount(), 3))
        {
            return unsafeSubscript(3);
        }
        else
        {
            THROW(std::out_of_range, "cannot get the w coordinate of a ", rowCount(), "x", columnCount(), " matrix");
        }
    }

    auto& w() const
        requires(isView(S) && isVectorOfMinimumLength(M, N, 4))
    {
        if (canSubscript(rowCount(), columnCount(), 3))
        {
            return unsafeSubscript(3);
        }
        else
        {
            THROW(std::out_of_range, "cannot get the w coordinate of a ", rowCount(), "x", columnCount(), " matrix");
        }
    }

    const auto& w() const
        requires(!isView(S) && isVectorOfMinimumLength(M, N, 4))
    {
        if (canSubscript(rowCount(), columnCount(), 3))
        {
            return unsafeSubscript(3);
        }
        else
        {
            THROW(std::out_of_range, "cannot get the w coordinate of a ", rowCount(), "x", columnCount(), " matrix");
        }
    }

    auto begin()
        requires(isContainer(S))
    {
        return dataStorage_.begin();
    }

    auto end()
        requires(isContainer(S))
    {
        return dataStorage_.end();
    }

    auto begin() const
    {
        return dataStorage_.begin();
    }

    auto end() const
    {
        return dataStorage_.end();
    }

    auto cbegin() const
    {
        return dataStorage_.cbegin();
    }

    auto cend() const
    {
        return dataStorage_.cend();
    }

    auto data()
        requires(isContainer(S))
    {
        return dataStorage_.data();
    }

    auto data() const
    {
        return dataStorage_.data();
    }

    auto referenceTracker() const
    {
        return dataStorage_.referenceTracker();
    }

    void toStream(std::ostream& stream) const
    {
        const auto printRow = [&](const size_type row)
        {
            stream << "[";
            if (columnCount() > 0)
            {
                stream << unsafeSubscript(row, 0);
            }
            for (auto column = 1; column < columnCount(); ++column)
            {
                stream << ", " << unsafeSubscript(row, column);
            }
            stream << "]";
        };

        stream << "[";
        if (rowCount() > 0)
        {
            printRow(0);
        }
        for (auto row = 1; row < rowCount(); ++row)
        {
            stream << ", ";
            printRow(row);
        }
        stream << "]";
    }

    std::string toString() const
    {
        auto stream = std::ostringstream{};
        toStream(stream);
        return stream.str();
    }

private:
    DataStorage<T, M, N, S> dataStorage_;
};

template<typename T, size_type M, size_type N, DataStorageStrategy S, size_type MM, size_type NN,
         DataStorageStrategy SS>
    requires(dimensionsMatch(M, N, MM, NN) && std::is_integral_v<T>)
bool operator==(const MatrixImplementation<T, M, N, S>& a, const MatrixImplementation<T, MM, NN, SS>& b)
{
    if constexpr (isDynamicMatrix(M, N) || isDynamicMatrix(MM, NN))
    {
        if (!matrixDimensionsMatch(a, b))
        {
            THROW(std::logic_error, "cannot compare matrices ", a.rowCount(), "x", a.columnCount(), " and ",
                  b.rowCount(), "x", b.columnCount(), " -- matrix dimensions do not match");
        }
    }
    return std::equal(a.cbegin(), a.cend(), b.cbegin());
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, size_type MM, size_type NN,
         DataStorageStrategy SS>
    requires(dimensionsMatch(M, N, MM, NN) && std::is_integral_v<T>)
bool operator!=(const MatrixImplementation<T, M, N, S>& a, const MatrixImplementation<T, MM, NN, SS>& b)
{
    return !(a == b);
}

// Matrices are ordered element-wise: a predicate holds only if it holds for every pair of corresponding elements. The
// order is partial, so !(a < b) doesn't imply a >= b. For example, neither [1, 3] <= [2, 2] nor [1, 3] >= [2, 2] holds.
template<typename T, size_type M, size_type N, DataStorageStrategy S, size_type MM, size_type NN,
         DataStorageStrategy SS, typename Predicate>
bool allElementsSatisfy(const MatrixImplementation<T, M, N, S>& left, const MatrixImplementation<T, MM, NN, SS>& right,
                        Predicate predicate)
{
    if constexpr (isDynamicMatrix(M, N) || isDynamicMatrix(MM, NN))
    {
        if (!matrixDimensionsMatch(left, right))
        {
            THROW(std::logic_error, "cannot compare matrices ", left.rowCount(), "x", left.columnCount(), " and ",
                  right.rowCount(), "x", right.columnCount(), " -- matrix dimensions do not match");
        }
    }
    return std::equal(left.cbegin(), left.cend(), right.cbegin(), predicate);
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, size_type MM, size_type NN,
         DataStorageStrategy SS>
    requires(dimensionsMatch(M, N, MM, NN))
bool operator<(const MatrixImplementation<T, M, N, S>& left, const MatrixImplementation<T, MM, NN, SS>& right)
{
    return allElementsSatisfy(left, right, [](const auto& a, const auto& b) { return a < b; });
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, size_type MM, size_type NN,
         DataStorageStrategy SS>
    requires(dimensionsMatch(M, N, MM, NN))
bool operator>(const MatrixImplementation<T, M, N, S>& left, const MatrixImplementation<T, MM, NN, SS>& right)
{
    return allElementsSatisfy(left, right, [](const auto& a, const auto& b) { return a > b; });
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, size_type MM, size_type NN,
         DataStorageStrategy SS>
    requires(dimensionsMatch(M, N, MM, NN))
bool operator<=(const MatrixImplementation<T, M, N, S>& left, const MatrixImplementation<T, MM, NN, SS>& right)
{
    return allElementsSatisfy(left, right, [](const auto& a, const auto& b) { return a <= b; });
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, size_type MM, size_type NN,
         DataStorageStrategy SS>
    requires(dimensionsMatch(M, N, MM, NN))
bool operator>=(const MatrixImplementation<T, M, N, S>& left, const MatrixImplementation<T, MM, NN, SS>& right)
{
    return allElementsSatisfy(left, right, [](const auto& a, const auto& b) { return a >= b; });
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, size_type MM, size_type NN,
         DataStorageStrategy SS>
    requires(N == MM || N == dynamic || MM == dynamic)
auto operator*(const MatrixImplementation<T, M, N, S>& a, const MatrixImplementation<T, MM, NN, SS>& b)
{
    if constexpr (N == dynamic || MM == dynamic)
    {
        if (a.columnCount() != b.rowCount())
        {
            THROW(std::logic_error, "cannot multiply a ", a.rowCount(), "x", a.columnCount(), " matrix with ",
                  b.rowCount(), "x", b.columnCount(), " -- matrix dimensions do not match");
        }
    }
    auto result = Matrix<T, M, NN>{a.rowCount(), b.columnCount()};
    for (auto m = 0; m < a.rowCount(); ++m)
    {
        for (auto p = 0; p < b.columnCount(); ++p)
        {
            for (auto n = 0; n < a.columnCount(); ++n)
            {
                result.unsafeSubscript(m, p) += a.unsafeSubscript(m, n) * b.unsafeSubscript(n, p);
            }
        }
    }
    return result;
}

template<typename R, typename T, size_type M, size_type N, DataStorageStrategy S>
auto promotedCopy(const MatrixImplementation<T, M, N, S>& matrix)
{
    if constexpr (std::is_same_v<R, T>)
    {
        return Matrix<T, M, N>{matrix};
    }
    else
    {
        auto result = Matrix<R, M, N>{matrix.rowCount(), matrix.columnCount()};
        std::transform(matrix.cbegin(), matrix.cend(), result.begin(),
                       [](const auto& element) { return static_cast<R>(element); });
        return result;
    }
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, typename U>
    requires(MatrixScalar<T, U>)
auto operator+(const MatrixImplementation<T, M, N, S>& matrix, const U& scalar)
{
    auto result = promotedCopy<PromotedElement<T, U>>(matrix);
    return result += scalar;
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, typename U>
    requires(MatrixScalar<T, U>)
auto operator+(const U& scalar, const MatrixImplementation<T, M, N, S>& matrix)
{
    auto result = promotedCopy<PromotedElement<T, U>>(matrix);
    return result += scalar;
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, typename U>
    requires(MatrixScalar<T, U>)
auto operator-(const MatrixImplementation<T, M, N, S>& matrix, const U& scalar)
{
    auto result = promotedCopy<PromotedElement<T, U>>(matrix);
    return result -= scalar;
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, typename U>
    requires(MatrixScalar<T, U>)
auto operator-(const U& scalar, const MatrixImplementation<T, M, N, S>& matrix)
{
    auto result = promotedCopy<PromotedElement<T, U>>(matrix);
    std::transform(result.cbegin(), result.cend(), result.begin(),
                   [scalar = static_cast<PromotedElement<T, U>>(scalar)](const auto& element)
                   { return scalar - element; });
    return result;
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, typename U>
    requires(MatrixScalar<T, U>)
auto operator*(const MatrixImplementation<T, M, N, S>& matrix, const U& scalar)
{
    auto result = promotedCopy<PromotedElement<T, U>>(matrix);
    return result *= scalar;
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, typename U>
    requires(MatrixScalar<T, U>)
auto operator*(const U& scalar, const MatrixImplementation<T, M, N, S>& matrix)
{
    auto result = promotedCopy<PromotedElement<T, U>>(matrix);
    return result *= scalar;
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, size_type MM, size_type NN,
         DataStorageStrategy SS>
    requires(dimensionsMatch(M, N, MM, NN))
auto operator+(const MatrixImplementation<T, M, N, S>& a, const MatrixImplementation<T, MM, NN, SS>& b)
{
    auto result = StaticMatrix<T, M, N, MM, NN>{a};
    return result += b;
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, size_type MM, size_type NN,
         DataStorageStrategy SS>
    requires(dimensionsMatch(M, N, MM, NN))
auto operator-(const MatrixImplementation<T, M, N, S>& a, const MatrixImplementation<T, MM, NN, SS>& b)
{
    auto result = StaticMatrix<T, M, N, MM, NN>{a};
    return result -= b;
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, typename U>
    requires(MatrixScalar<T, U>)
auto operator/(const MatrixImplementation<T, M, N, S>& matrix, const U& scalar)
{
    auto result = promotedCopy<PromotedElement<T, U>>(matrix);
    return result /= scalar;
}

template<typename T>
auto identity(const size_type rows, const size_type columns)
{
    auto result = Matrix<T>{rows, columns};
    const auto diagonal = std::min(rows, columns);
    for (auto i = 0; i < diagonal; ++i)
    {
        result(i, i) = 1;
    }
    return result;
}

template<typename T>
auto identity(const size_type rows)
{
    return identity<T>(rows, rows);
}

template<typename T, size_type M, size_type N = M>
auto identity()
{
    auto result = Matrix<T, M, N>{};
    const auto diagonal = std::min(M, N);
    for (auto i = 0; i < diagonal; ++i)
    {
        result(i, i) = 1;
    }
    return result;
}

template<typename T, size_type M, size_type N, DataStorageStrategy S>
auto abs(const MatrixImplementation<T, M, N, S>& matrix)
{
    auto result = Matrix<T, M, N>{matrix};

    for (auto& element : result)
    {
        using std::abs;
        element = abs(element);
    }

    return result;
}

template<typename T, size_type M, size_type N, DataStorageStrategy S>
    requires(isVector(M, N))
auto magnitude(const MatrixImplementation<T, M, N, S>& matrix)
{
    if constexpr (M == dynamic || N == dynamic)
    {
        if (matrix.rowCount() != 1 && matrix.columnCount() != 1)
        {
            THROW(std::logic_error, "cannot get the magnitude of non-vector matrix ", matrix.rowCount(), "x",
                  matrix.columnCount());
        }
    }
    auto sum = static_cast<T>(0);
    for (const auto element : matrix)
    {
        sum += element * element;
    }
    return std::sqrt(sum);
}

template<typename T, size_type M, size_type N, DataStorageStrategy S>
    requires(isVector(M, N))
auto normalized(const MatrixImplementation<T, M, N, S>& matrix)
{
    if constexpr (M == dynamic || N == dynamic)
    {
        if (matrix.rowCount() != 1 && matrix.columnCount() != 1)
        {
            THROW(std::logic_error, "cannot get the norm of non-vector matrix ", matrix.rowCount(), "x",
                  matrix.columnCount());
        }
    }
    auto sum = static_cast<T>(0);
    for (const auto element : matrix)
    {
        sum += element * element;
    }
    return matrix * (1 / std::sqrt(sum));
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, size_type MM, size_type NN,
         DataStorageStrategy SS>
    requires(vectorsOfEqualLength(M, N, MM, NN))
auto dotProduct(const MatrixImplementation<T, M, N, S>& a, const MatrixImplementation<T, MM, NN, SS>& b)
{
    if constexpr (isDynamicMatrix(M, N) || isDynamicMatrix(MM, NN))
    {
        if (!vectorsOfEqualLength(a, b))
        {
            THROW(std::logic_error, "cannot get the dot product of matrices ", a.rowCount(), "x", a.columnCount(),
                  " and ", b.rowCount(), "x", b.columnCount());
        }
    }
    auto sum = static_cast<T>(0);
    auto left = a.cbegin();
    auto right = b.cbegin();
    while (left != a.cend())
    {
        sum += *left++ * *right++;
    }
    return sum;
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, size_type MM, size_type NN,
         DataStorageStrategy SS>
    requires(vectorsOfEqualLength(M, N, MM, NN))
auto distance(const MatrixImplementation<T, M, N, S>& a, const MatrixImplementation<T, MM, NN, SS>& b)
{
    if constexpr (isDynamicMatrix(M, N) || isDynamicMatrix(MM, NN))
    {
        if (!vectorsOfEqualLength(a, b))
        {
            THROW(std::logic_error, "cannot get the distance of matrices ", a.rowCount(), "x", a.columnCount(), " and ",
                  b.rowCount(), "x", b.columnCount());
        }
    }
    auto sum = static_cast<T>(0);
    auto left = a.cbegin();
    auto leftEnd = a.cend();
    auto right = b.cbegin();
    while (left != leftEnd)
    {
        const auto difference = *left - *right;
        sum += difference * difference;
        ++left;
        ++right;
    }
    return std::sqrt(sum);
}

template<typename T, size_type M, size_type N, DataStorageStrategy S, size_type MM, size_type NN,
         DataStorageStrategy SS>
    requires(vectorsOfLength3(M, N, MM, NN))
auto crossProduct(const MatrixImplementation<T, M, N, S>& a, const MatrixImplementation<T, MM, NN, SS>& b)
{
    if constexpr (isDynamicMatrix(M, N) || isDynamicMatrix(MM, NN))
    {
        if (!(vectorsOfEqualLength(a, b) && a.length() == 3))
        {
            THROW(std::logic_error, "cannot get the cross product of matrices ", a.rowCount(), "x", a.columnCount(),
                  " and ", b.rowCount(), "x", b.columnCount());
        }
    }

    const auto x = a.unsafeSubscript(1) * b.unsafeSubscript(2) - a.unsafeSubscript(2) * b.unsafeSubscript(1);
    const auto y = a.unsafeSubscript(2) * b.unsafeSubscript(0) - a.unsafeSubscript(0) * b.unsafeSubscript(2);
    const auto z = a.unsafeSubscript(0) * b.unsafeSubscript(1) - a.unsafeSubscript(1) * b.unsafeSubscript(0);

    return Matrix<T, 3, 1>{{x, y, z}};
}

template<typename T, size_type M, size_type N, DataStorageStrategy S>
auto transposed(const MatrixImplementation<T, M, N, S>& matrix)
{
    auto result = Matrix<T, N, M>{matrix.columnCount(), matrix.rowCount()};
    for (auto i = 0; i < matrix.rowCount(); ++i)
    {
        for (auto j = 0; j < matrix.columnCount(); ++j)
        {
            result(j, i) = matrix(i, j);
        }
    }
    return result;
}

template<typename T, size_type M, size_type N, DataStorageStrategy S>
std::ostream& operator<<(std::ostream& stream, const MatrixImplementation<T, M, N, S>& matrix)
{
    matrix.toStream(stream);
    return stream;
}

}

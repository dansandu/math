#pragma once

#include "dansandu/journey/exception.hpp"
#include "dansandu/journey/logging.hpp"
#include "dansandu/math/common.hpp"
#include "dansandu/math/internal/matrix/common.hpp"
#include "dansandu/math/internal/matrix/dimensionality_storage.hpp"
#include "dansandu/math/internal/matrix/reference_tracker.hpp"

#include <vector>

namespace dansandu::math::matrix
{

template<typename T, size_type M, size_type N>
class DataStorage<T, M, N, DataStorageStrategy::heap> : private DimensionalityStorage<T, M, N>
{
public:
    using iterator = typename std::vector<T>::iterator;
    using const_iterator = typename std::vector<T>::const_iterator;

    DataStorage()
    {
        if constexpr (M != dynamic && N != dynamic && M != 0 && N != 0)
        {
            data_ = std::vector<T>(M * N, 0);
        }
    }

    template<size_type L>
        requires(isVectorOfLength(M, N, L))
    explicit DataStorage(const T (&array)[L]) : data_{array, array + L}
    {
        if constexpr (N == L)
        {
            DimensionalityStorage<T, M, N>::setRowCount(1);
        }
        else
        {
            DimensionalityStorage<T, M, N>::setRowCount(L);
        }

        if constexpr (M == 1)
        {
            DimensionalityStorage<T, M, N>::setColumnCount(L);
        }
        else
        {
            DimensionalityStorage<T, M, N>::setColumnCount(1);
        }
    }

    template<size_type MM, size_type NN>
        requires(dimensionsMatch(M, N, MM, NN))
    explicit DataStorage(const T (&array)[MM][NN]) : DimensionalityStorage<T, M, N>{MM, NN}
    {
        data_.reserve(MM * NN);
        for (auto row = 0; row < MM; ++row)
        {
            for (auto column = 0; column < NN; ++column)
            {
                data_.push_back(array[row][column]);
            }
        }
    }

    DataStorage(size_type rows, size_type columns, const T& fillValue) : DimensionalityStorage<T, M, N>{rows, columns}
    {
        if (rows < 0 || columns < 0 || (M != dynamic && M != rows) || (N != dynamic && N != columns))
        {
            THROW(std::logic_error, "Matrix dimensions do not match: target matrix ", rowCount(), "x", columnCount(),
                  ", source matrix ", rows, "x", columns);
        }
        data_ = std::vector<T>(rowCount() * columnCount(), fillValue);
    }

    template<typename IteratorBegin, typename IteratorEnd>
    DataStorage(size_type rows, size_type columns, IteratorBegin sourceBegin, IteratorEnd sourceEnd)
        : DimensionalityStorage<T, M, N>{rows, columns}
    {
        if (rows < 0 || columns < 0 || (M != dynamic && M != rows) || (N != dynamic && N != columns))
        {
            THROW(std::logic_error, "Matrix dimensions do not match: target matrix ", rowCount(), "x", columnCount(),
                  ", source matrix ", rows, "x", columns);
        }
        data_.reserve(rowCount() * columnCount());
        auto sourceIterator = sourceBegin;
        for (auto i = 0; i < rowCount() * columnCount(); ++i)
        {
            if (sourceIterator == sourceEnd)
            {
                THROW(std::out_of_range, "source underflows matrix");
            }
            data_.push_back(*sourceIterator++);
        }
        if (sourceIterator != sourceEnd)
        {
            THROW(std::out_of_range, "source overflows matrix");
        }
    }

    DataStorage(size_type rows, size_type columns, std::vector<T>&& buffer)
        : DimensionalityStorage<T, M, N>{rows, columns}, data_{std::move(buffer)}
    {
        if (rows < 0 || columns < 0 || (M != dynamic && M != rows) || (N != dynamic && N != columns))
        {
            THROW(std::logic_error, "Matrix dimensions do not match: target matrix ", rowCount(), "x", columnCount(),
                  ", source matrix ", rows, "x", columns);
        }

        if (rowCount() * columnCount() != static_cast<size_type>(data_.size()))
        {
            THROW(std::out_of_range, "buffer size ", data_.size(), " doesn't match matrix dimensions ", rows, "x",
                  columns);
        }
    }

    DataStorage(const DataStorage& other) : DimensionalityStorage<T, M, N>{other}, data_{other.data_}
    {
    }

    // Views referencing the other matrix are invalidated, because they keep tracking the other matrix which no longer
    // owns the data.
    DataStorage(DataStorage&& other) noexcept : DimensionalityStorage<T, M, N>{other}, data_{std::move(other.data_)}
    {
        other.resetToDefault();

        ++other.referenceTracker_.generation;
    }

    ~DataStorage() noexcept
    {
        checkNoViewsReference(referenceTracker_);
    }

    // Views referencing this matrix are invalidated because the data address and dimensions might change. The
    // reference count is unchanged because the invalidated views are still alive and will decrement it on destruction.
    DataStorage& operator=(const DataStorage& other)
    {
        if (this != &other)
        {
            DimensionalityStorage<T, M, N>::operator=(other);

            data_ = other.data_;

            ++referenceTracker_.generation;
        }

        return *this;
    }

    // Views referencing either matrix are invalidated. The reference counts are not exchanged because each view keeps
    // tracking the matrix it was created from.
    DataStorage& operator=(DataStorage&& other) noexcept
    {
        if (this != &other)
        {
            DimensionalityStorage<T, M, N>::operator=(other);

            data_ = std::move(other.data_);

            other.resetToDefault();

            ++referenceTracker_.generation;
            ++other.referenceTracker_.generation;
        }

        return *this;
    }

    auto& unsafeSubscript(size_type row, size_type column)
    {
        return data_[getIndex(row, column)];
    }

    const auto& unsafeSubscript(size_type row, size_type column) const
    {
        return data_[getIndex(row, column)];
    }

    auto& unsafeSubscript(size_type coordinate)
    {
        return data_[getIndex(coordinate)];
    }

    const auto& unsafeSubscript(size_type coordinate) const
    {
        return data_[getIndex(coordinate)];
    }

    auto rowCount() const
    {
        return DimensionalityStorage<T, M, N>::rowCount();
    }

    auto columnCount() const
    {
        return DimensionalityStorage<T, M, N>::columnCount();
    }

    auto sourceRowCount() const
    {
        return DimensionalityStorage<T, M, N>::rowCount();
    }

    auto sourceColumnCount() const
    {
        return DimensionalityStorage<T, M, N>::columnCount();
    }

    auto begin()
    {
        return data_.begin();
    }

    auto end()
    {
        return data_.end();
    }

    auto begin() const
    {
        return data_.begin();
    }

    auto end() const
    {
        return data_.end();
    }

    auto cbegin() const
    {
        return data_.cbegin();
    }

    auto cend() const
    {
        return data_.cend();
    }

    auto data()
    {
        return data_.data();
    }

    auto data() const
    {
        return data_.data();
    }

    auto referenceTracker() const
    {
        return &referenceTracker_;
    }

private:
    // Leaves a moved-from matrix in the default constructed state. A fully static matrix cannot change its dimensions,
    // so its data is replaced with zeros to keep the data size consistent with the dimensions.
    void resetToDefault() noexcept
    {
        DimensionalityStorage<T, M, N>::setRowCount(0);
        DimensionalityStorage<T, M, N>::setColumnCount(0);

        if constexpr (M != dynamic && N != dynamic)
        {
            data_ = std::vector<T>(M * N, 0);
        }
        else
        {
            data_.clear();
        }
    }

    auto getIndex(size_type row, size_type column) const
    {
        return row * columnCount() + column;
    }

    auto getIndex(size_type index) const
    {
        return index;
    }

    std::vector<T> data_;
    mutable ReferenceTracker referenceTracker_;
};

}

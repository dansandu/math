#pragma once

#include "dansandu/journey/exception.hpp"
#include "dansandu/math/common.hpp"
#include "dansandu/math/internal/matrix/common.hpp"
#include "dansandu/math/internal/matrix/dimensionality_storage.hpp"
#include "dansandu/math/internal/matrix/matrix_view_iterator.hpp"
#include "dansandu/math/internal/matrix/reference_tracker.hpp"

namespace dansandu::math::matrix
{

template<typename T, size_type M, size_type N>
class DataStorage<T, M, N, DataStorageStrategy::view> : private DimensionalityStorage<T, M, N>
{
public:
    using iterator = MatrixViewIterator<T>;
    using const_iterator = ConstantMatrixViewIterator<T>;

    DataStorage(size_type viewRowCount, size_type viewColumnCount, size_type sourceRowCount,
                size_type sourceColumnCount, T* viewBegin, ReferenceTracker* const referenceTracker)
        : DimensionalityStorage<T, M, N>{viewRowCount, viewColumnCount},
          viewBegin_{viewBegin},
          sourceRowCount_{sourceRowCount},
          sourceColumnCount_{sourceColumnCount},
          referenceTracker_{referenceTracker},
          generation_{referenceTracker->generation}
    {
        ++referenceTracker_->referenceCount;
    }

    DataStorage(const DataStorage& other)
        : DimensionalityStorage<T, M, N>{other.rowCount(), other.columnCount()},
          viewBegin_{other.viewBegin_},
          sourceRowCount_{other.sourceRowCount_},
          sourceColumnCount_{other.sourceColumnCount_},
          referenceTracker_{other.referenceTracker_},
          generation_{other.generation_}
    {
        ++referenceTracker_->referenceCount;
    }

    DataStorage(DataStorage&& other) noexcept
        : DimensionalityStorage<T, M, N>{other.rowCount(), other.columnCount()},
          viewBegin_{other.viewBegin_},
          sourceRowCount_{other.sourceRowCount_},
          sourceColumnCount_{other.sourceColumnCount_},
          referenceTracker_{other.referenceTracker_},
          generation_{other.generation_}
    {
        ++referenceTracker_->referenceCount;
    }

    ~DataStorage() noexcept
    {
        --referenceTracker_->referenceCount;
    }

    DataStorage& operator=(const DataStorage& other)
    {
        --referenceTracker_->referenceCount;

        DimensionalityStorage<T, M, N>::operator=(other);

        viewBegin_ = other.viewBegin_;
        sourceRowCount_ = other.sourceRowCount_;
        sourceColumnCount_ = other.sourceColumnCount_;
        referenceTracker_ = other.referenceTracker_;
        generation_ = other.generation_;

        ++referenceTracker_->referenceCount;

        return *this;
    }

    DataStorage& operator=(DataStorage&& other) noexcept
    {
        --referenceTracker_->referenceCount;

        DimensionalityStorage<T, M, N>::operator=(other);

        viewBegin_ = other.viewBegin_;
        sourceRowCount_ = other.sourceRowCount_;
        sourceColumnCount_ = other.sourceColumnCount_;
        referenceTracker_ = other.referenceTracker_;
        generation_ = other.generation_;

        ++referenceTracker_->referenceCount;

        return *this;
    }

    auto& unsafeSubscript(size_type row, size_type column) const
    {
        checkViewIsValid(referenceTracker_, generation_);
        return viewBegin_[getIndex(row, column)];
    }

    auto& unsafeSubscript(size_type coordinate) const
    {
        checkViewIsValid(referenceTracker_, generation_);
        return viewBegin_[getIndex(coordinate)];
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
        return sourceRowCount_;
    }

    auto sourceColumnCount() const
    {
        return sourceColumnCount_;
    }

    auto begin() const
    {
        checkViewIsValid(referenceTracker_, generation_);
        return MatrixViewIterator<T>{viewBegin_, columnCount(), sourceColumnCount_};
    }

    auto end() const
    {
        checkViewIsValid(referenceTracker_, generation_);
        return MatrixViewIterator<T>{viewBegin_, columnCount(), sourceColumnCount_} + rowCount() * columnCount();
    }

    auto cbegin() const
    {
        checkViewIsValid(referenceTracker_, generation_);
        return ConstantMatrixViewIterator<T>{viewBegin_, columnCount(), sourceColumnCount_};
    }

    auto cend() const
    {
        checkViewIsValid(referenceTracker_, generation_);
        return ConstantMatrixViewIterator<T>{viewBegin_, columnCount(), sourceColumnCount_} +
               rowCount() * columnCount();
    }

    auto data() const
    {
        checkViewIsValid(referenceTracker_, generation_);
        return viewBegin_;
    }

    auto referenceTracker() const
    {
        return referenceTracker_;
    }

private:
    auto getIndex(size_type row, size_type column) const
    {
        return row * sourceColumnCount_ + column;
    }

    auto getIndex(size_type index) const
    {
        if (rowCount() == 1)
        {
            return index;
        }
        else
        {
            return index * sourceColumnCount_;
        }
    }

    T* viewBegin_;
    size_type sourceRowCount_;
    size_type sourceColumnCount_;
    ReferenceTracker* referenceTracker_;
    std::size_t generation_;
};

}

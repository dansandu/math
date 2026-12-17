#include "dansandu/math/matrix.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

using dansandu::math::matrix::ConstantMatrixView;
using dansandu::math::matrix::DataStorageStrategy;
using dansandu::math::matrix::Matrix;
using dansandu::math::matrix::MatrixView;
using dansandu::math::matrix::Slicer;

TEST_CLASS(MatrixStaticConstructionTest)
{
public:
    TEST_METHOD(storage_strategy_depends_on_size)
    {
        REQUIRE(Matrix<int, 2, 3>::dataStorageStrategy == DataStorageStrategy::stack);

        REQUIRE(Matrix<int, 3, 4>::dataStorageStrategy == DataStorageStrategy::heap);
    }

    TEST_METHOD(default_null_matrix)
    {
        const auto matrix = Matrix<int, 0, 0>{};

        REQUIRE(matrix.rowCount() == 0);

        REQUIRE(matrix.columnCount() == 0);

        REQUIRE(getElements(matrix) == std::vector<int>{});
    }

    TEST_METHOD(default_stack_matrix_is_filled_with_zeros)
    {
        const auto matrix = Matrix<int, 2, 3>{};

        REQUIRE(matrix.rowCount() == 2);

        REQUIRE(matrix.columnCount() == 3);

        REQUIRE(getElements(matrix) == std::vector<int>(6, 0));
    }

    TEST_METHOD(default_heap_matrix_is_filled_with_zeros)
    {
        const auto matrix = Matrix<int, 3, 4>{};

        REQUIRE(matrix.rowCount() == 3);

        REQUIRE(matrix.columnCount() == 4);

        REQUIRE(getElements(matrix) == std::vector<int>(12, 0));
    }

    TEST_METHOD(column_vector_from_array)
    {
        const auto matrix = Matrix<int, 4, 1>{{11, 13, 17, 23}};

        REQUIRE(matrix.rowCount() == 4);

        REQUIRE(matrix.columnCount() == 1);

        REQUIRE(matrix.length() == 4);

        REQUIRE(getElements(matrix) == std::vector<int>{{11, 13, 17, 23}});
    }

    TEST_METHOD(row_vector_from_array)
    {
        const auto matrix = Matrix<int, 1, 3>{{11, 13, 17}};

        REQUIRE(matrix.rowCount() == 1);

        REQUIRE(matrix.columnCount() == 3);

        REQUIRE(matrix.length() == 3);

        REQUIRE(getElements(matrix) == std::vector<int>{{11, 13, 17}});
    }

    TEST_METHOD(stack_matrix_from_two_dimensional_array)
    {
        const auto matrix = Matrix<int, 2, 3>{{{1, 2, 3}, {11, 12, 13}}};

        REQUIRE(matrix.rowCount() == 2);

        REQUIRE(matrix.columnCount() == 3);

        REQUIRE(getElements(matrix) == std::vector<int>{{1, 2, 3, 11, 12, 13}});
    }

    TEST_METHOD(heap_matrix_from_two_dimensional_array)
    {
        const auto matrix = Matrix<int, 3, 4>{{{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}}};

        REQUIRE(matrix.rowCount() == 3);

        REQUIRE(matrix.columnCount() == 4);

        REQUIRE(getElements(matrix) == std::vector<int>{{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}});
    }

    TEST_METHOD(fill)
    {
        const auto matrix = Matrix<int, 3, 2>{3, 2, 17};

        REQUIRE(matrix.rowCount() == 3);

        REQUIRE(matrix.columnCount() == 2);

        REQUIRE(getElements(matrix) == std::vector<int>(6, 17));
    }

    TEST_METHOD(fill_with_mismatched_dimensions_throws)
    {
        REQUIRE_THROW(std::logic_error, (Matrix<int, 3, 2>{2, 2, 17}));

        REQUIRE_THROW(std::logic_error, (Matrix<int, 3, 4>{3, 3, 17}));
    }

    TEST_METHOD(range)
    {
        const auto expected = std::vector<int>{{1, 2, 3, 4, 5, 6, 7, 8}};

        const auto matrix = Matrix<int, 2, 4>{2, 4, expected.cbegin(), expected.cend()};

        REQUIRE(matrix.rowCount() == 2);

        REQUIRE(matrix.columnCount() == 4);

        REQUIRE(getElements(matrix) == expected);
    }

    TEST_METHOD(range_with_mismatched_dimensions_throws)
    {
        const auto source = std::vector<int>{{1, 2, 3, 4}};

        REQUIRE_THROW(std::logic_error, (Matrix<int, 2, 2>{1, 4, source.cbegin(), source.cend()}));
    }

    TEST_METHOD(range_that_underflows_the_matrix_throws)
    {
        const auto source = std::vector<int>{{1, 2, 3}};

        REQUIRE_THROW(std::out_of_range, (Matrix<int, 2, 2>{2, 2, source.cbegin(), source.cend()}));
    }

    TEST_METHOD(range_that_overflows_the_matrix_throws)
    {
        const auto source = std::vector<int>{{1, 2, 3, 4, 5}};

        REQUIRE_THROW(std::out_of_range, (Matrix<int, 2, 2>{2, 2, source.cbegin(), source.cend()}));
    }

    TEST_METHOD(copy_container_to_container)
    {
        const auto matrix = Matrix<int, 2, 3>{original_};

        REQUIRE(matrix.rowCount() == 2);

        REQUIRE(matrix.columnCount() == 3);

        REQUIRE(getElements(matrix) == std::vector<int>{{1, 2, 3, 4, 5, 6}});
    }

    TEST_METHOD(copy_container_to_view)
    {
        const auto view = ConstantMatrixView<int, 2, 3>{original_};

        REQUIRE(view.rowCount() == 2);

        REQUIRE(view.columnCount() == 3);

        REQUIRE(view.data() == original_.data());

        REQUIRE(getElements(view) == std::vector<int>{{1, 2, 3, 4, 5, 6}});
    }

    TEST_METHOD(copy_view_to_container)
    {
        const auto view = Slicer<1, 1, 1, 2>::slice(original_);

        const auto matrix = Matrix<int, 1, 2>{view};

        REQUIRE(matrix.rowCount() == 1);

        REQUIRE(matrix.columnCount() == 2);

        REQUIRE(getElements(matrix) == std::vector<int>{{5, 6}});
    }

    TEST_METHOD(copy_view_to_view)
    {
        const auto view = Slicer<1, 1, 1, 2>::slice(original_);

        const auto copy = ConstantMatrixView<int, 1, 2>{view};

        REQUIRE(copy.rowCount() == 1);

        REQUIRE(copy.columnCount() == 2);

        REQUIRE(copy.data() == view.data());

        REQUIRE(getElements(copy) == std::vector<int>{{5, 6}});
    }

    TEST_METHOD(move_container_to_container)
    {
        REQUIRE(std::is_nothrow_move_constructible_v<Matrix<int, 2, 3>>);

        auto original = Matrix<int, 2, 3>{{{1, 2, 3}, {4, 5, 6}}};

        const auto matrix = Matrix<int, 2, 3>{std::move(original)};

        REQUIRE(matrix.rowCount() == 2);

        REQUIRE(matrix.columnCount() == 3);

        REQUIRE(getElements(matrix) == std::vector<int>{{1, 2, 3, 4, 5, 6}});
    }

    TEST_METHOD(move_heap_container_leaves_the_source_filled_with_zeros)
    {
        REQUIRE(std::is_nothrow_move_constructible_v<Matrix<int, 3, 4>>);

        auto original = Matrix<int, 3, 4>{{{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}}};

        const auto matrix = Matrix<int, 3, 4>{std::move(original)};

        REQUIRE(getElements(matrix) == std::vector<int>{{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}});

        REQUIRE(original.rowCount() == 3);

        REQUIRE(original.columnCount() == 4);

        REQUIRE(getElements(original) == std::vector<int>(12, 0));

        REQUIRE(original(2, 3) == 0);
    }

    TEST_METHOD(move_view_to_container)
    {
        auto view = Slicer<1, 0, 1, 2>::slice(original_);

        const auto matrix = Matrix<int, 1, 2>{std::move(view)};

        REQUIRE(getElements(matrix) == std::vector<int>{{4, 5}});

        REQUIRE(getElements(original_) == std::vector<int>{{1, 2, 3, 4, 5, 6}});
    }

    TEST_METHOD(move_view_to_view)
    {
        auto source = Matrix<int, 2, 3>{{{1, 2, 3}, {4, 5, 6}}};

        auto view = Slicer<0, 1, 2, 1>::slice(source);

        const auto moved = MatrixView<int, 2, 1>{std::move(view)};

        REQUIRE(getElements(moved) == std::vector<int>{{2, 5}});

        moved(1) = 50;

        REQUIRE(getElements(source) == std::vector<int>{{1, 2, 3, 4, 50, 6}});
    }

private:
    template<typename M>
    static std::vector<int> getElements(const M& matrix)
    {
        return std::vector<int>{matrix.cbegin(), matrix.cend()};
    }

    const Matrix<int, 2, 3> original_ = Matrix<int, 2, 3>{{{1, 2, 3}, {4, 5, 6}}};
};

#include "dansandu/math/matrix.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

using dansandu::math::matrix::ConstantMatrixView;
using dansandu::math::matrix::dynamic;
using dansandu::math::matrix::Matrix;
using dansandu::math::matrix::MatrixView;
using dansandu::math::matrix::sliceColumn;
using dansandu::math::matrix::Slicer;
using dansandu::math::matrix::sliceRow;

TEST_CLASS(MatrixSlicingTest)
{
public:
    TEST_METHOD(static_slice)
    {
        const auto view = Slicer<1, 1, 1, 3>::slice(matrix_);

        REQUIRE(std::is_same_v<std::decay_t<decltype(view)>, MatrixView<int, 1, 3>>);

        REQUIRE(view == (Matrix<int, 1, 3>{{6, 7, 8}}));
    }

    TEST_METHOD(slice_of_constant_matrix_is_constant)
    {
        const auto& constantMatrix = matrix_;

        const auto view = Slicer<1, 2, 2, 1>::slice(constantMatrix);

        REQUIRE(std::is_same_v<std::decay_t<decltype(view)>, ConstantMatrixView<int, 2, 1>>);

        REQUIRE(view == (Matrix<int, 2, 1>{{7, 11}}));
    }

    TEST_METHOD(dynamic_slice)
    {
        const auto view = Slicer<>::slice(matrix_, 1, 1, 2, 2);

        REQUIRE(view.rowCount() == 2);

        REQUIRE(view.columnCount() == 2);

        REQUIRE(view == Matrix<int>{{{6, 7}, {10, 11}}});
    }

    TEST_METHOD(slice_out_of_range_throws)
    {
        REQUIRE_THROW(std::out_of_range, Slicer<>::slice(matrix_, 2, 0, 2, 1));

        REQUIRE_THROW(std::out_of_range, Slicer<>::slice(matrix_, 0, 3, 1, 2));

        REQUIRE_THROW(std::out_of_range, Slicer<>::slice(matrix_, -1, 0, 1, 1));

        REQUIRE_THROW(std::out_of_range, Slicer<>::slice(matrix_, 0, 0, 0, 1));

        REQUIRE_THROW(std::out_of_range, sliceRow(matrix_, 3));

        REQUIRE_THROW(std::out_of_range, sliceColumn(Matrix<int>{{1, 2}}, 1));
    }

    TEST_METHOD(slice_iteration_skips_elements_outside_the_slice)
    {
        const auto view = Slicer<0, 1, 3, 2>::slice(matrix_);

        REQUIRE(std::vector<int>{view.cbegin(), view.cend()} == std::vector<int>{{2, 3, 6, 7, 10, 11}});

        for (auto& element : view)
        {
            element = 0;
        }

        REQUIRE(matrix_ == (Matrix<int, 3, 4>{{{1, 0, 0, 4}, {5, 0, 0, 8}, {9, 0, 0, 12}}}));
    }

    TEST_METHOD(slice_subscript_modifies_the_source)
    {
        const auto view = Slicer<1, 1, 1, 3>::slice(matrix_);

        view.x() = 100;

        view(1) = 200;

        view(0, 2) = 300;

        REQUIRE(view == (Matrix<int, 1, 3>{{100, 200, 300}}));

        REQUIRE(matrix_ == (Matrix<int, 3, 4>{{{1, 2, 3, 4}, {5, 100, 200, 300}, {9, 10, 11, 12}}}));
    }

    TEST_METHOD(slice_of_slice)
    {
        const auto view = Slicer<0, 2, 2, 1>::slice(Slicer<1, 1, 2, 3>::slice(matrix_));

        REQUIRE(view == (Matrix<int, 2, 1>{{8, 12}}));

        view(0) = 0;

        REQUIRE(view == (Matrix<int, 2, 1>{{0, 12}}));

        REQUIRE(matrix_ == (Matrix<int, 3, 4>{{{1, 2, 3, 4}, {5, 6, 7, 0}, {9, 10, 11, 12}}}));
    }

    TEST_METHOD(dynamic_slice_of_constant_slice)
    {
        const auto matrix = Matrix<int, dynamic, 3>{{{3, 5, 7}, {11, 13, 17}}};

        const auto view = Slicer<0, 1, 2, 2>::slice(matrix);

        const auto secondView = Slicer<0, 1, dynamic, dynamic>::slice(view, 2, 1);

        REQUIRE(secondView == Matrix<int>{{7, 17}});
    }

    TEST_METHOD(view_operands_do_not_modify_the_source)
    {
        const auto view = Slicer<1, 1, 1, 3>::slice(matrix_);

        const auto other = Slicer<2, 1, 1, 3>::slice(std::as_const(matrix_));

        REQUIRE(view + other == (Matrix<int, 1, 3>{{16, 18, 20}}));

        REQUIRE(view - other == (Matrix<int, 1, 3>{{-4, -4, -4}}));

        REQUIRE(10 * view == (Matrix<int, 1, 3>{{60, 70, 80}}));

        REQUIRE(view / 2 == (Matrix<int, 1, 3>{{3, 3, 4}}));

        REQUIRE(-view == (Matrix<int, 1, 3>{{-6, -7, -8}}));

        REQUIRE(matrix_ == (Matrix<int, 3, 4>{{{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}}}));
    }

    TEST_METHOD(slice_row)
    {
        auto matrix = Matrix<int>{{{1, 2}, {3, 4}}};

        const auto row = sliceRow(matrix, 1);

        REQUIRE(row == Matrix<int>{{{3, 4}}});

        row.x() = 33;

        row.y() = 44;

        REQUIRE(matrix == Matrix<int>{{{1, 2}, {33, 44}}});
    }

    TEST_METHOD(slice_column)
    {
        auto matrix = Matrix<int>{{{1, 2}, {3, 4}}};

        const auto column = sliceColumn(matrix, 1);

        REQUIRE(column == Matrix<int>{{2, 4}});

        column.x() = 22;

        column.y() = 44;

        REQUIRE(matrix == Matrix<int>{{{1, 22}, {3, 44}}});
    }

    TEST_METHOD(slice_row_and_column_of_static_matrix_are_static)
    {
        const auto row = sliceRow(matrix_, 2);

        const auto column = sliceColumn(matrix_, 3);

        REQUIRE(std::is_same_v<std::decay_t<decltype(row)>, MatrixView<int, 1, 4>>);

        REQUIRE(std::is_same_v<std::decay_t<decltype(column)>, MatrixView<int, 3, 1>>);

        REQUIRE(row == (Matrix<int, 1, 4>{{9, 10, 11, 12}}));

        REQUIRE(column == (Matrix<int, 3, 1>{{4, 8, 12}}));
    }

private:
    Matrix<int, 3, 4> matrix_ = Matrix<int, 3, 4>{{{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}}};
};

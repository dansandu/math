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
using dansandu::math::matrix::Slicer;

TEST_CLASS(MatrixDynamicConstructionTest)
{
public:
    TEST_METHOD(default_matrix_is_empty)
    {
        const auto matrix = Matrix<int>{};

        REQUIRE(matrix.rowCount() == 0);

        REQUIRE(matrix.columnCount() == 0);

        REQUIRE(getElements(matrix) == std::vector<int>{});
    }

    TEST_METHOD(default_matrix_with_dynamic_rows_is_empty)
    {
        const auto matrix = Matrix<int, dynamic, 3>{};

        REQUIRE(matrix.rowCount() == 0);

        REQUIRE(matrix.columnCount() == 3);

        REQUIRE(getElements(matrix) == std::vector<int>{});
    }

    TEST_METHOD(column_vector_from_array)
    {
        const auto matrix = Matrix<int>{{1, 2, 3}};

        REQUIRE(matrix.rowCount() == 3);

        REQUIRE(matrix.columnCount() == 1);

        REQUIRE(matrix.length() == 3);

        REQUIRE(getElements(matrix) == std::vector<int>{{1, 2, 3}});
    }

    TEST_METHOD(row_vector_from_array)
    {
        const auto matrix = Matrix<int, 1, dynamic>{{1, 2, 3}};

        REQUIRE(matrix.rowCount() == 1);

        REQUIRE(matrix.columnCount() == 3);

        REQUIRE(matrix.length() == 3);

        REQUIRE(getElements(matrix) == std::vector<int>{{1, 2, 3}});
    }

    TEST_METHOD(matrix_from_two_dimensional_array)
    {
        const auto matrix = Matrix<int>{{{1, 2}, {3, 4}, {5, 6}}};

        REQUIRE(matrix.rowCount() == 3);

        REQUIRE(matrix.columnCount() == 2);

        REQUIRE(getElements(matrix) == std::vector<int>{{1, 2, 3, 4, 5, 6}});
    }

    TEST_METHOD(fill)
    {
        const auto matrix = Matrix<int>{3, 2, 7};

        REQUIRE(matrix.rowCount() == 3);

        REQUIRE(matrix.columnCount() == 2);

        REQUIRE(getElements(matrix) == std::vector<int>(6, 7));
    }

    TEST_METHOD(fill_defaults_to_zero)
    {
        const auto matrix = Matrix<int>{2, 2};

        REQUIRE(getElements(matrix) == std::vector<int>(4, 0));
    }

    TEST_METHOD(fill_with_negative_dimensions_throws)
    {
        REQUIRE_THROW(std::logic_error, (Matrix<int>{-1, 2, 0}));

        REQUIRE_THROW(std::logic_error, (Matrix<int>{2, -1, 0}));
    }

    TEST_METHOD(fill_with_mismatched_static_dimension_throws)
    {
        REQUIRE_THROW(std::logic_error, (Matrix<int, 2, dynamic>{3, 2, 0}));

        REQUIRE_THROW(std::logic_error, (Matrix<int, dynamic, 2>{3, 3, 0}));
    }

    TEST_METHOD(range)
    {
        const auto expected = std::vector<int>{{1, 2, 3, 4, 5, 6, 7, 8}};

        const auto matrix = Matrix<int>{4, 2, expected.cbegin(), expected.cend()};

        REQUIRE(matrix.rowCount() == 4);

        REQUIRE(matrix.columnCount() == 2);

        REQUIRE(getElements(matrix) == expected);
    }

    TEST_METHOD(range_that_underflows_the_matrix_throws)
    {
        const auto source = std::vector<int>{{1, 2, 3}};

        REQUIRE_THROW(std::out_of_range, (Matrix<int>{2, 2, source.cbegin(), source.cend()}));
    }

    TEST_METHOD(range_that_overflows_the_matrix_throws)
    {
        const auto source = std::vector<int>{{1, 2, 3, 4, 5}};

        REQUIRE_THROW(std::out_of_range, (Matrix<int>{2, 2, source.cbegin(), source.cend()}));
    }

    TEST_METHOD(buffer)
    {
        const auto matrix = Matrix<int>{2, 3, std::vector<int>{{1, 2, 3, 4, 5, 6}}};

        REQUIRE(matrix.rowCount() == 2);

        REQUIRE(matrix.columnCount() == 3);

        REQUIRE(getElements(matrix) == std::vector<int>{{1, 2, 3, 4, 5, 6}});
    }

    TEST_METHOD(buffer_with_mismatched_size_throws)
    {
        REQUIRE_THROW(std::out_of_range, (Matrix<int>{2, 3, std::vector<int>{{1, 2, 3, 4, 5}}}));
    }

    TEST_METHOD(copy_container_to_container)
    {
        const auto matrix = Matrix<int>{original_};

        REQUIRE(matrix.rowCount() == 2);

        REQUIRE(matrix.columnCount() == 3);

        REQUIRE(getElements(matrix) == std::vector<int>{{1, 2, 3, 4, 5, 6}});
    }

    TEST_METHOD(copy_static_container_to_dynamic_container)
    {
        const auto matrix = Matrix<int>{Matrix<int, 2, 2>{{{1, 2}, {3, 4}}}};

        REQUIRE(matrix.rowCount() == 2);

        REQUIRE(matrix.columnCount() == 2);

        REQUIRE(getElements(matrix) == std::vector<int>{{1, 2, 3, 4}});
    }

    TEST_METHOD(copy_container_to_view)
    {
        const auto view = ConstantMatrixView<int>{original_};

        REQUIRE(view.rowCount() == 2);

        REQUIRE(view.columnCount() == 3);

        REQUIRE(getElements(view) == std::vector<int>{{1, 2, 3, 4, 5, 6}});
    }

    TEST_METHOD(copy_view_to_container)
    {
        const auto view = Slicer<1, 0>::slice(original_, 1, 3);

        const auto matrix = Matrix<int>{view};

        REQUIRE(matrix.rowCount() == 1);

        REQUIRE(matrix.columnCount() == 3);

        REQUIRE(getElements(matrix) == std::vector<int>{{4, 5, 6}});
    }

    TEST_METHOD(copy_view_to_view)
    {
        const auto view = Slicer<0, 1>::slice(original_, 2, 1);

        const auto copy = ConstantMatrixView<int>{view};

        REQUIRE(copy.rowCount() == 2);

        REQUIRE(copy.columnCount() == 1);

        REQUIRE(getElements(copy) == std::vector<int>{{2, 5}});
    }

    TEST_METHOD(move_container_to_container_empties_the_source)
    {
        REQUIRE(std::is_nothrow_move_constructible_v<Matrix<int>>);

        auto original = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};

        const auto matrix = Matrix<int>{std::move(original)};

        REQUIRE(matrix.rowCount() == 2);

        REQUIRE(matrix.columnCount() == 3);

        REQUIRE(getElements(matrix) == std::vector<int>{{1, 2, 3, 4, 5, 6}});

        REQUIRE(original.rowCount() == 0);

        REQUIRE(original.columnCount() == 0);

        REQUIRE(getElements(original) == std::vector<int>{});
    }

    TEST_METHOD(move_container_with_static_columns_empties_the_source)
    {
        auto original = Matrix<int, dynamic, 3>{{{1, 2, 3}, {4, 5, 6}}};

        const auto matrix = Matrix<int, dynamic, 3>{std::move(original)};

        REQUIRE(getElements(matrix) == std::vector<int>{{1, 2, 3, 4, 5, 6}});

        REQUIRE(original.rowCount() == 0);

        REQUIRE(original.columnCount() == 3);

        REQUIRE(getElements(original) == std::vector<int>{});
    }

    TEST_METHOD(move_view_to_container)
    {
        auto view = Slicer<0, 0>::slice(original_, 2, 1);

        const auto matrix = Matrix<int>{std::move(view)};

        REQUIRE(matrix.rowCount() == 2);

        REQUIRE(matrix.columnCount() == 1);

        REQUIRE(getElements(matrix) == std::vector<int>{{1, 4}});

        REQUIRE(getElements(original_) == std::vector<int>{{1, 2, 3, 4, 5, 6}});
    }

    TEST_METHOD(move_view_to_view)
    {
        auto source = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};

        auto view = Slicer<1, 0>::slice(source, 1, 3);

        const auto moved = MatrixView<int>{std::move(view)};

        REQUIRE(moved.rowCount() == 1);

        REQUIRE(moved.columnCount() == 3);

        moved(0, 2) = 60;

        REQUIRE(getElements(source) == std::vector<int>{{1, 2, 3, 4, 5, 60}});
    }

private:
    template<typename M>
    static std::vector<int> getElements(const M& matrix)
    {
        return std::vector<int>{matrix.cbegin(), matrix.cend()};
    }

    const Matrix<int> original_ = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};
};

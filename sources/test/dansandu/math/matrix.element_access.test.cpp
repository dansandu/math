#include "dansandu/math/matrix.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using dansandu::math::matrix::ConstantMatrixView;
using dansandu::math::matrix::dynamic;
using dansandu::math::matrix::Matrix;
using dansandu::math::matrix::MatrixView;

TEST_CLASS(MatrixElementAccessTest)
{
public:
    TEST_METHOD(subscript_by_row_and_column)
    {
        auto matrix = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};

        REQUIRE(matrix(0, 0) == 1);

        REQUIRE(matrix(1, 2) == 6);

        matrix(1, 0) = 40;

        REQUIRE(matrix == Matrix<int>{{{1, 2, 3}, {40, 5, 6}}});

        const auto& constantMatrix = matrix;

        REQUIRE(constantMatrix(1, 0) == 40);
    }

    TEST_METHOD(subscript_by_row_and_column_out_of_range_throws)
    {
        const auto matrix = Matrix<int, 2, 3>{{{1, 2, 3}, {4, 5, 6}}};

        REQUIRE_THROW(std::out_of_range, matrix(2, 0));

        REQUIRE_THROW(std::out_of_range, matrix(0, 3));

        REQUIRE_THROW(std::out_of_range, matrix(-1, 0));

        REQUIRE_THROW(std::out_of_range, matrix(0, -1));
    }

    TEST_METHOD(subscript_by_coordinate)
    {
        auto column = Matrix<int, dynamic, 1>{{1, 2, 3}};

        auto row = Matrix<int, 1, 3>{{4, 5, 6}};

        REQUIRE(column(2) == 3);

        REQUIRE(row(2) == 6);

        column(0) = 10;

        row(1) = 50;

        REQUIRE(column == (Matrix<int, 3, 1>{{10, 2, 3}}));

        REQUIRE(row == (Matrix<int, 1, 3>{{4, 50, 6}}));
    }

    TEST_METHOD(subscript_by_coordinate_out_of_range_throws)
    {
        const auto vector = Matrix<int>{{1, 2, 3}};

        REQUIRE_THROW(std::out_of_range, vector(3));

        REQUIRE_THROW(std::out_of_range, vector(-1));
    }

    TEST_METHOD(subscript_by_coordinate_of_non_vector_throws)
    {
        const auto matrix = Matrix<int>{{{1, 2}, {3, 4}}};

        REQUIRE_THROW(std::out_of_range, matrix(0));
    }

    TEST_METHOD(named_coordinates)
    {
        auto vector = Matrix<int, 4, 1>{{1, 2, 3, 4}};

        REQUIRE(vector.x() == 1);

        REQUIRE(vector.y() == 2);

        REQUIRE(vector.z() == 3);

        REQUIRE(vector.w() == 4);

        vector.x() = 10;

        vector.y() = 20;

        vector.z() = 30;

        vector.w() = 40;

        REQUIRE(vector == (Matrix<int, 4, 1>{{10, 20, 30, 40}}));
    }

    TEST_METHOD(named_coordinates_out_of_range_throw)
    {
        const auto vector = Matrix<int>{{1, 2}};

        REQUIRE(vector.y() == 2);

        REQUIRE_THROW(std::out_of_range, vector.z());

        REQUIRE_THROW(std::out_of_range, vector.w());

        REQUIRE_THROW(std::out_of_range, Matrix<int>{}.x());
    }

    TEST_METHOD(view_subscript_modifies_the_source)
    {
        auto matrix = Matrix<int>{{{1, 2}, {3, 4}}};

        const auto view = MatrixView<int>{matrix};

        view(0, 1) = 20;

        view.unsafeSubscript(1, 0) = 30;

        REQUIRE(matrix == Matrix<int>{{{1, 20}, {30, 4}}});

        const auto constantView = ConstantMatrixView<int>{matrix};

        REQUIRE(constantView(1, 0) == 30);

        REQUIRE_THROW(std::out_of_range, constantView(2, 0));
    }

    TEST_METHOD(iteration_in_row_major_order)
    {
        auto matrix = Matrix<int>{{{1, 2}, {3, 4}}};

        for (auto& element : matrix)
        {
            element *= 10;
        }

        REQUIRE(std::vector<int>{matrix.cbegin(), matrix.cend()} == std::vector<int>{{10, 20, 30, 40}});
    }

    TEST_METHOD(to_string)
    {
        REQUIRE(Matrix<int>{{{1, 2}, {3, 4}}}.toString() == "[[1, 2], [3, 4]]");

        REQUIRE(Matrix<int>{{1, 2, 3}}.toString() == "[[1], [2], [3]]");

        REQUIRE(Matrix<int>{}.toString() == "[]");
    }

    TEST_METHOD(stream_insertion)
    {
        auto stream = std::ostringstream{};

        stream << Matrix<int, 1, 3>{{7, 8, 9}};

        REQUIRE(stream.str() == "[[7, 8, 9]]");
    }
};

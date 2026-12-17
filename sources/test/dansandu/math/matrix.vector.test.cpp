#include "dansandu/math/matrix.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <stdexcept>

using dansandu::math::matrix::ConstantMatrixView;
using dansandu::math::matrix::crossProduct;
using dansandu::math::matrix::distance;
using dansandu::math::matrix::dotProduct;
using dansandu::math::matrix::dynamic;
using dansandu::math::matrix::magnitude;
using dansandu::math::matrix::Matrix;
using dansandu::math::matrix::MatrixView;
using dansandu::math::matrix::normalized;
using dansandu::radiance::Tolerance;

TEST_CLASS(MatrixVectorTest)
{
public:
    TEST_METHOD(length)
    {
        REQUIRE((Matrix<int, 1, 3>{{1, 2, 3}}).length() == 3);

        REQUIRE(Matrix<int>{{1, 2, 3, 4}}.length() == 4);

        REQUIRE(Matrix<int>{{{1, 2, 3}}}.length() == 3);
    }

    TEST_METHOD(length_of_non_vector_throws)
    {
        const auto matrix = Matrix<int>{{{1, 2}, {3, 4}}};

        REQUIRE_THROW(std::logic_error, matrix.length());
    }

    TEST_METHOD(magnitude_of_static_vector)
    {
        const auto vector = Matrix<double, 1, 3>{{3.0, 5.0, -2.0}};

        REQUIRE(magnitude(vector) == Tolerance(6.164414));
    }

    TEST_METHOD(magnitude_of_dynamic_vector)
    {
        const auto vector = Matrix<double>{{3.0, 5.0, -2.0}};

        REQUIRE(magnitude(vector) == Tolerance(6.164414));
    }

    TEST_METHOD(magnitude_of_non_vector_throws)
    {
        const auto matrix = Matrix<double>{{{3.0, 5.0}, {-2.0, 0.0}}};

        REQUIRE_THROW(std::logic_error, magnitude(matrix));
    }

    TEST_METHOD(normalization_of_static_vector)
    {
        const auto normal = normalized(Matrix<double, 1, 3>{{3.0, 5.0, -2.0}});

        REQUIRE(normal.x() == Tolerance(0.486664263));

        REQUIRE(normal.y() == Tolerance(0.811107106));

        REQUIRE(normal.z() == Tolerance(-0.324442842));

        REQUIRE(magnitude(normal) == Tolerance(1.0));
    }

    TEST_METHOD(normalization_of_dynamic_vector)
    {
        const auto normal = normalized(Matrix<double>{{3.0, 5.0, -2.0}});

        REQUIRE(normal.x() == Tolerance(0.486664263));

        REQUIRE(normal.y() == Tolerance(0.811107106));

        REQUIRE(normal.z() == Tolerance(-0.324442842));
    }

    TEST_METHOD(normalization_of_non_vector_throws)
    {
        const auto matrix = Matrix<double>{{{3.0, 5.0}, {-2.0, 0.0}}};

        REQUIRE_THROW(std::logic_error, normalized(matrix));
    }

    TEST_METHOD(dot_product_of_static_vectors)
    {
        auto a = Matrix<int, 1, 3>{{3, 5, 7}};

        auto b = Matrix<int, 3, 1>{{10, 100, 1000}};

        REQUIRE(dotProduct(a, b) == 7530);

        REQUIRE(dotProduct(MatrixView<int, 1, 3>{a}, ConstantMatrixView<int, 3, 1>{b}) == 7530);
    }

    TEST_METHOD(dot_product_of_dynamic_vectors)
    {
        auto a = Matrix<int, 1, dynamic>{{3, 5, 7}};

        auto b = Matrix<int, dynamic, 1>{{10, 100, 1000}};

        REQUIRE(dotProduct(a, b) == 7530);

        REQUIRE(dotProduct(MatrixView<int, 1, dynamic>{a}, ConstantMatrixView<int, dynamic, 1>{b}) == 7530);
    }

    TEST_METHOD(dot_product_dimension_mismatch_throws)
    {
        const auto a = Matrix<int>{{{3, 5}, {7, 0}}};

        const auto b = Matrix<int>{{10, 100}};

        const auto c = Matrix<int>{{10, 100, 1000}};

        REQUIRE_THROW(std::logic_error, dotProduct(a, b));

        REQUIRE_THROW(std::logic_error, dotProduct(b, c));
    }

    TEST_METHOD(distance_between_static_vectors)
    {
        const auto a = Matrix<double, 3, 1>{{1.0, 3.0, 10.0}};

        const auto b = Matrix<double, 1, 3>{{5.0, 0.0, -2.0}};

        REQUIRE(distance(a, b) == Tolerance(13.0));

        REQUIRE(distance(a, a) == Tolerance(0.0));
    }

    TEST_METHOD(distance_between_dynamic_vectors)
    {
        const auto a = Matrix<double>{{1.0, 3.0, 10.0}};

        const auto b = Matrix<double>{{5.0, 0.0, -2.0}};

        REQUIRE(distance(a, b) == Tolerance(13.0));
    }

    TEST_METHOD(distance_dimension_mismatch_throws)
    {
        const auto a = Matrix<double>{{1.0, 3.0, 10.0}};

        const auto b = Matrix<double>{{5.0, 0.0}};

        REQUIRE_THROW(std::logic_error, distance(a, b));
    }

    TEST_METHOD(cross_product_of_static_vectors)
    {
        const auto a = Matrix<int, 1, 3>{{1, 0, 0}};

        const auto b = Matrix<int, 3, 1>{{0, 0, 1}};

        REQUIRE(crossProduct(a, b) == (Matrix<int, 3, 1>{{0, -1, 0}}));

        REQUIRE(crossProduct(b, a) == (Matrix<int, 3, 1>{{0, 1, 0}}));
    }

    TEST_METHOD(cross_product_of_dynamic_vectors)
    {
        const auto a = Matrix<int>{{2, 3, 4}};

        const auto b = Matrix<int>{{5, 6, 7}};

        REQUIRE(crossProduct(a, b) == (Matrix<int, 3, 1>{{-3, 6, -3}}));
    }

    TEST_METHOD(cross_product_dimension_mismatch_throws)
    {
        const auto a = Matrix<int, dynamic, 3>{{{3, 5, 7}, {11, 13, 17}}};

        const auto b = Matrix<int, 1, dynamic>{{10, 100, 3}};

        const auto c = Matrix<int, 1, dynamic>{{10, 100}};

        REQUIRE_THROW(std::logic_error, crossProduct(a, b));

        REQUIRE_THROW(std::logic_error, crossProduct(b, c));
    }

    TEST_METHOD(cross_product_of_vectors_with_equal_length_other_than_three_throws)
    {
        const auto a = Matrix<int>{{1, 2}};

        const auto b = Matrix<int>{{3, 4}};

        REQUIRE_THROW(std::logic_error, crossProduct(a, b));

        const auto c = Matrix<int, 1, dynamic>{{1, 2, 3, 4}};

        const auto d = Matrix<int, dynamic, 1>{{5, 6, 7, 8}};

        REQUIRE_THROW(std::logic_error, crossProduct(c, d));
    }
};

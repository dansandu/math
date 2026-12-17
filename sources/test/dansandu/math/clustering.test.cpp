#include "dansandu/math/clustering.hpp"
#include "dansandu/math/matrix.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <stdexcept>
#include <vector>

using dansandu::math::clustering::kMeans;
using dansandu::math::matrix::Matrix;
using dansandu::radiance::Tolerance;

TEST_CLASS(ClusteringTest)
{
public:
    TEST_METHOD(k_means_with_double_precision)
    {
        //        *  |
        //    *      |
        //  * *  *   |         *
        // ----------|-------*--
        //           |      * *
        //   *       |    **
        //  *        |

        const auto samples = Matrix<double>{{
            {-4.0, 2.0},
            {-7.0, 3.0},
            {-3.0, 6.0},
            {-7.0, 5.0},
            {-8.0, 4.0},
            {-8.0, -9.0},
            {-6.0, -6.0},
            {5.0, -4.0},
            {6.0, -4.5},
            {9.0, -2.0},
            {9.0, -2.0},
            {7.0, -1.0},
            {8.0, 0.0},
            {10.0, 1.0},
        }};

        auto centroids = Matrix<double>{{{10.0, 1.0}, {-7.0, 3.0}, {-8.0, 4.0}}};

        const auto labels = kMeans(samples, centroids, 20);

        REQUIRE(labels == std::vector<int>{{2, 2, 2, 2, 2, 1, 1, 0, 0, 0, 0, 0, 0, 0}});

        requireClose(centroids, Matrix<double>{{{54.0 / 7.0, -12.5 / 7.0}, {-7.0, -7.5}, {-5.8, 4.0}}});
    }

    TEST_METHOD(k_means_with_single_precision)
    {
        const auto samples = Matrix<float>{{{0.0f, 0.0f}, {1.0f, 0.0f}, {10.0f, 10.0f}, {11.0f, 10.0f}}};

        auto centroids = Matrix<float>{{{0.0f, 0.0f}, {10.0f, 10.0f}}};

        const auto labels = kMeans(samples, centroids, 5);

        REQUIRE(labels == std::vector<int>{{0, 0, 1, 1}});

        requireClose(centroids, Matrix<float>{{{0.5f, 0.0f}, {10.5f, 10.0f}}});
    }

    TEST_METHOD(k_means_without_centroids_throws)
    {
        const auto samples = Matrix<double>{{{1.0, 2.0}, {3.0, 4.0}}};

        auto centroids = Matrix<double>{0, 2};

        REQUIRE_THROW(std::invalid_argument, kMeans(samples, centroids, 1));
    }

    TEST_METHOD(k_means_with_mismatched_centroid_dimensions_throws)
    {
        const auto samples = Matrix<double>{{{1.0, 2.0}, {3.0, 4.0}}};

        auto centroids = Matrix<double>{{{1.0, 2.0, 3.0}}};

        REQUIRE_THROW(std::invalid_argument, kMeans(samples, centroids, 1));
    }

private:
    template<typename T>
    void requireClose(const Matrix<T>& actual, const Matrix<T>& expected)
    {
        REQUIRE(actual.rowCount() == expected.rowCount());

        REQUIRE(actual.columnCount() == expected.columnCount());

        for (auto row = 0; row < expected.rowCount(); ++row)
        {
            for (auto column = 0; column < expected.columnCount(); ++column)
            {
                REQUIRE(actual(row, column) == Tolerance(expected(row, column)));
            }
        }
    }
};

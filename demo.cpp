// Demo: "find the nearest store" using the k-d tree, compared against
// brute force (checking every point), so you can see the speedup measured,
// not just claimed.

#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <iomanip>
#include "kdtree.hpp"

Point bruteForceNearest(const std::vector<Point>& points, const Point& query, int& checksOut) {
    int checks = 0;
    const Point* best = nullptr;
    for (const auto& p : points) {
        checks++;
        if (best == nullptr || p.distanceTo(query) < best->distanceTo(query)) {
            best = &p;
        }
    }
    checksOut = checks;
    return *best;
}

void smallReadableExample() {
    std::cout << "=== Small example: 10 stores on a city grid ===\n";

    std::vector<Point> stores = {
        {2.1, 5.4, "Store A"}, {7.8, 1.2, "Store B"}, {4.4, 4.9, "Store C"},
        {9.0, 9.5, "Store D"}, {1.0, 1.0, "Store E"}, {6.6, 6.1, "Store F"},
        {3.3, 8.8, "Store G"}, {8.2, 3.3, "Store H"}, {5.5, 5.5, "Store I"},
        {0.5, 9.9, "Store J"}
    };

    KDTree tree(stores);  // stores gets copied in, so the original vector below is untouched
    Point query(5.0, 5.0, "You are here");

    int kdChecks = 0, bfChecks = 0;
    Point kdResult = tree.nearest(query, kdChecks);
    Point bfResult = bruteForceNearest(stores, query, bfChecks);

    std::cout << "Query point: (" << query.x << ", " << query.y << ")\n";
    std::cout << "Nearest store (k-d tree):    " << kdResult.label
               << " at (" << kdResult.x << ", " << kdResult.y << ") -- " << kdChecks << " distance checks\n";
    std::cout << "Nearest store (brute force): " << bfResult.label
               << " at (" << bfResult.x << ", " << bfResult.y << ") -- " << bfChecks << " distance checks\n\n";
}

void largeScaleBenchmark(int numPoints = 20000, int numQueries = 200) {
    std::cout << "=== Scaled-up test: " << numPoints << " random points, " << numQueries << " queries ===\n";

    std::mt19937 rng(42);
    std::uniform_real_distribution<double> dist(0.0, 1000.0);

    std::vector<Point> points;
    points.reserve(numPoints);
    for (int i = 0; i < numPoints; i++) points.emplace_back(dist(rng), dist(rng));

    std::vector<Point> queries;
    queries.reserve(numQueries);
    for (int i = 0; i < numQueries; i++) queries.emplace_back(dist(rng), dist(rng));

    KDTree tree(points);

    long totalKdChecks = 0;
    auto startKd = std::chrono::high_resolution_clock::now();
    for (const auto& q : queries) {
        int checks = 0;
        tree.nearest(q, checks);
        totalKdChecks += checks;
    }
    auto endKd = std::chrono::high_resolution_clock::now();
    double kdTime = std::chrono::duration<double>(endKd - startKd).count();

    long totalBfChecks = 0;
    auto startBf = std::chrono::high_resolution_clock::now();
    for (const auto& q : queries) {
        int checks = 0;
        bruteForceNearest(points, q, checks);
        totalBfChecks += checks;
    }
    auto endBf = std::chrono::high_resolution_clock::now();
    double bfTime = std::chrono::duration<double>(endBf - startBf).count();

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "k-d tree:    " << kdTime << "s total, avg "
               << (double)totalKdChecks / numQueries << " checks per query\n";
    std::cout << "brute force: " << bfTime << "s total, avg "
               << (double)totalBfChecks / numQueries << " checks per query\n";
    std::cout << std::setprecision(1);
    std::cout << "Speedup: " << (bfTime / kdTime) << "x faster, using "
               << (double)totalBfChecks / totalKdChecks << "x fewer distance checks\n";
}

int main() {
    smallReadableExample();
    largeScaleBenchmark();
    return 0;
}

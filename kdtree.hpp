// K-D Tree: same logic as the Python version, just in C++.
//
// A binary tree that splits 2D points into halves -- alternating between
// splitting by x-coordinate and y-coordinate as you go deeper -- so you
// can find the nearest point to any query location in roughly O(log n)
// steps instead of checking every single point.

#ifndef KDTREE_HPP
#define KDTREE_HPP

#include <vector>
#include <string>
#include <cmath>
#include <memory>
#include <algorithm>

struct Point {
    double x;
    double y;
    std::string label;

    Point(double x_, double y_, std::string label_ = "")
        : x(x_), y(y_), label(std::move(label_)) {}

    double distanceTo(const Point& other) const {
        double dx = x - other.x;
        double dy = y - other.y;
        return std::sqrt(dx * dx + dy * dy);
    }
};

struct KDNode {
    Point point;
    int axis;  // 0 = this node split by x, 1 = split by y
    std::unique_ptr<KDNode> left;
    std::unique_ptr<KDNode> right;

    KDNode(Point p, int ax) : point(std::move(p)), axis(ax) {}
};

class KDTree {
public:
    explicit KDTree(std::vector<Point> points) {
        root = build(points, 0);
    }

    // Returns the nearest point, and writes how many distance checks it
    // took into `checksOut` (handy for comparing against brute force).
    Point nearest(const Point& query, int& checksOut) const {
        checks = 0;
        const Point* best = nullptr;
        search(root.get(), query, 0, best);
        checksOut = checks;
        return *best;
    }

private:
    std::unique_ptr<KDNode> root;
    mutable int checks = 0;

    // BUILD: same recursive shape as building any balanced binary tree --
    // pick the middle point (after sorting by the current axis), everything
    // before goes left, everything after goes right, repeat on each half.
    std::unique_ptr<KDNode> build(std::vector<Point>& points, int depth) {
        if (points.empty()) return nullptr;

        int axis = depth % 2;
        std::sort(points.begin(), points.end(), [axis](const Point& a, const Point& b) {
            return axis == 0 ? a.x < b.x : a.y < b.y;
        });

        size_t medianIndex = points.size() / 2;
        Point medianPoint = points[medianIndex];

        std::vector<Point> leftPoints(points.begin(), points.begin() + medianIndex);
        std::vector<Point> rightPoints(points.begin() + medianIndex + 1, points.end());

        auto node = std::make_unique<KDNode>(medianPoint, axis);
        node->left = build(leftPoints, depth + 1);
        node->right = build(rightPoints, depth + 1);
        return node;
    }

    // NEAREST NEIGHBOR SEARCH: same idea as searching a BST (go left or
    // right based on a comparison), plus one extra check: sometimes you
    // still need to peek at the "wrong" side, because the true nearest
    // point might be just barely across the splitting line.
    void search(const KDNode* node, const Point& query, int depth, const Point*& best) const {
        if (node == nullptr) return;

        checks++;
        if (best == nullptr || node->point.distanceTo(query) < best->distanceTo(query)) {
            best = &node->point;
        }

        int axis = depth % 2;
        double queryValue = (axis == 0) ? query.x : query.y;
        double nodeValue = (axis == 0) ? node->point.x : node->point.y;

        const KDNode* nearBranch = (queryValue < nodeValue) ? node->left.get() : node->right.get();
        const KDNode* farBranch = (queryValue < nodeValue) ? node->right.get() : node->left.get();

        search(nearBranch, query, depth + 1, best);

        // The one genuinely new idea: only bother checking the far side
        // if it's even possible something closer is hiding there.
        if (std::abs(queryValue - nodeValue) < best->distanceTo(query)) {
            search(farBranch, query, depth + 1, best);
        }
    }
};

#endif

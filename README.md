# K-D Tree: Nearest Neighbor Search

Say you've got a few thousand points scattered across a map — store locations, delivery hubs, whatever — and you need to answer "what's the closest one to here?" over and over again. Checking every single point each time works, but it gets slow fast. This is a data structure built specifically to answer that question quickly, from scratch, no libraries doing the heavy lifting.

## Demo

![Demo](web-demo/demo.gif)

Or try it yourself — open `web-demo/index.html` in any browser, no setup, no install, just double-click the file. Click anywhere in the box and watch it instantly find the nearest point, along with exactly how many distance checks it took compared to brute force.

## How it actually works

Think of it like a Binary Search Tree, except instead of splitting numbers into smaller/bigger, it splits points on a 2D plane into halves — alternating between splitting by x-coordinate and by y-coordinate as you go deeper into the tree.

Here's a small example you can actually trace on paper: say you have these 5 points — `(3,6), (17,15), (13,2), (6,12), (9,1)`.

First split (by x): sort them by x-value, pick the middle one — that's `(9,1)`, and it becomes the root. Everything with a smaller x goes to the left side, everything bigger goes right.

Second split (by y): now within each of those halves, you sort by y instead and repeat the same idea. Keep alternating x, y, x, y as you go down — that's the whole build process, and it's basically identical to building a balanced BST from a sorted array, just alternating which column you're sorting by.

Searching for the nearest point works almost exactly like searching a BST too — go left or right based on comparing coordinates. The one genuinely new idea: sometimes after checking the "obvious" side, you also have to peek at the other side, because the actual closest point might be sitting just barely across the dividing line. The rule for when to bother: only check the other side if the distance to that dividing line is less than the best answer you've found so far. That's really the entire trick of this whole project — everything else is stuff you'd recognize from regular tree traversal.

## Does it actually help, though?

Ran it against 20,000 random points with 200 test queries:

k-d tree: 0.0002s total, ~20 distance checks per query on average
brute force: 0.0152s total, all 20,000 checked every single time


So roughly 94x faster, using about 1/1000th the number of comparisons. That's not a theoretical claim — it's what `demo.cpp` actually prints when you run it.

## Where this shows up outside of a classroom

GPS apps finding your nearest coffee shop, robots figuring out what's closest to avoid bumping into, k-nearest-neighbor classifiers in ML, collision detection in games — all leaning on some version of this same idea.

## Files

kdtree.hpp — the actual data structure: build + nearest-neighbor search
demo.cpp — a small readable example plus the 20,000-point benchmark
web-demo/
index.html — standalone interactive browser demo, just open it directly
demo.gif — recorded run of the demo above


## Running it

```bash
g++ -std=c++17 -O2 -o demo demo.cpp
./demo
```

## If I keep working on this

Extending it to return the k closest points instead of just 1, supporting insertions without rebuilding the whole tree, maybe a 3D version since a lot of real robotics/graphics use cases need that.
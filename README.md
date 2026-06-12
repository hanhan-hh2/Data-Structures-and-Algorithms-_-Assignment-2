# Data Structures & Algorithms — Assignment 2: VectorStore Using Tree Structures

An advanced VectorStore implemented in C++ using two self-balancing tree structures as dual indices, enabling efficient semantic search over high-dimensional vectors.

## Concepts Applied

**Tree Data Structures (implemented from scratch)**
- `AVLTree<K, T>` — self-balancing BST with balance factor tracking (LH/EH/RH), left/right rotations, O(log n) insert/delete/search
- `RedBlackTree<K, T>` — color-rule-based BST with 5-case rebalancing on insert and 5-case fix on delete, O(log n) all operations
- Both trees support generic key-value pairs via C++ templates

**Dual-Index Architecture**
- AVL tree as **primary index**: vectors ordered by Euclidean distance to a reference vector, enabling in-order traversal by distance and efficient range queries
- Red-Black tree as **secondary norm index**: vectors ordered by Euclidean norm, used to pre-filter candidates via `lowerBound`/`upperBound` before computing true distances — reduces top-k complexity from O(n×d) to O(log n + m×d) where m ≪ n

**Root Vector Selection**
- Root of the AVL tree is not arbitrary — selected as the vector whose distance to the reference vector is closest to the average distance of all stored vectors
- Tree is automatically restructured when reference vector changes or records are removed

**AVL Tree Reconstruction**
- On reference vector update: recompute all distances → find new root → sort by distance → recursively build balanced tree by median splitting (O(n log n))

**Search Mechanisms**
- `findNearest()` — brute-force nearest neighbor: O(n×d)
- `topKNearest()` — norm-filtered top-k using RBT window query + `estimateD_Linear` for radius estimation: O(log n + m×d + m log k)
- `rangeQueryFromRoot()` — AVL in-order range scan by distance: O(k)
- `rangeQuery()` — metric-based radius search: O(n×d)
- `boundingBoxQuery()` — per-dimension bounding box filter: O(n)

**Distance Metrics**
- Cosine similarity, L1 (Manhattan), L2 (Euclidean) — all O(d)

**Memory Management**
- Full manual memory management: destructors, deep copy, no memory leaks across both trees and all vector records

## Tech
C++ | AVL Tree | Red-Black Tree | Dual-Index Design | Vector Similarity Search | Template Programming

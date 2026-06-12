#ifndef VECTORSTORE_H
#define VECTORSTORE_H

#pragma once
// NOTE: Per assignment rules, only this single include is allowed here.
#include "main.h"


// ------------------------------
// Generic AVL Tree (template)
// ------------------------------
enum BalanceValue {
    LH = -1, // Left Higher
    EH = 0,  // Equal Height
    RH = 1   // Right Higher
};
template <class K, class T>
class AVLTree {
    friend class VectorStore; // Allow VectorStore to access protected/private members

public:
    class AVLNode {
    public:
        K key;
        T data;
        AVLNode* pLeft;
        AVLNode* pRight;
        BalanceValue balance;

        AVLNode(const K& key, const T& value)
            : key(key), data(value), pLeft(nullptr), pRight(nullptr), balance(EH) {}

        friend class VectorStore; // Allow VectorStore to access AVLNode members
    };

protected:
    AVLNode* root;
    AVLNode* rotateRight(AVLNode*& node);
    AVLNode* rotateLeft(AVLNode*& node);
    void clearHelper(AVLNode* node);

public:
    AVLTree();
    ~AVLTree();

    void insert(const K& key, const T& value);
    void remove(const K& key);
    bool contains(const K& key) const;

    int getHeight() const;
    int getSize() const;
    bool empty() const;
    void clear();

    void printTreeStructure() const;
    void inorderTraversal(void (*action)(const T&)) const;
    AVLNode* getRoot() const { return root; }

public:
    // Helper 
    AVLNode* insertHelper(AVLNode* node, const K& key, const T& value, bool& inserted);
    AVLNode* removeHelper(AVLNode* node, const K& key, bool& removed);

    int height(AVLNode* node) const;
    void updateBalance(AVLNode* node);
    AVLNode* findMin(AVLNode* node);
    AVLNode* findMax(AVLNode* node) const;
    AVLNode* balanceTree(AVLNode*& node);

    bool containsHelper(AVLNode* node, const K& key) const;
    int countNodes(AVLNode* node) const;
    void inorderHelper(AVLNode* node, void (*action)(const T&)) const;

    template<typename Func>
    void rangeSearchHelper(AVLNode* node, double minDist, double maxDist, Func action);
    template<typename Func>
    void rangeSearch(double minDist, double maxDist, Func action);
};

// RedBlackTree class
enum Color { RED, BLACK };
template <class K, class T>
class RedBlackTree {
    friend class VectorStore; // Allow VectorStore to access protected/private members

public:
    // RBTNode class

    class RBTNode {
    public:
        K key;
        T data;
        Color color;
        RBTNode* parent;
        RBTNode* left;
        RBTNode* right;

        // Constructor
        RBTNode(const K& key, const T& value);

        void recolorToRed();
        void recolorToBlack();

        friend class VectorStore; // Allow VectorStore to access RBTNode members

        bool isOnLeft() const;
        typename RedBlackTree<K, T>::RBTNode* sibling();
        typename RedBlackTree<K, T>::RBTNode* uncle();
        bool hasRedChild();

    };

private:
    RBTNode* root;

protected:
    void rotateLeft(RBTNode* node);
    void rotateRight(RBTNode* node);

    RBTNode* lowerBoundNode(const K& key) const;
    RBTNode* upperBoundNode(const K& key) const;

public:
    RedBlackTree();
    ~RedBlackTree();

    bool empty() const;
    int size() const;
    void clear();
    void insert(const K& key, const T& value);
    void remove(const K& key);
    RBTNode* find(const K& key) const;
    bool contains(const K& key) const;

    RBTNode* lowerBound(const K& key, bool& found) const;
    RBTNode* upperBound(const K& key, bool& found) const;

    void printTreeStructure() const;

    // Helper 
    void fixRedRed(RBTNode* x);
    void swapColors(RBTNode* x1, RBTNode* x2);
    void swapValues(RBTNode* u, RBTNode* v);
    RBTNode* search(const K& key);
    RBTNode* BSTreplace(RBTNode* x);
    void deleteNode(RBTNode* v);
    void fixDoubleBlack(RBTNode* x);
    int countNodes(RBTNode* node) const;
    void deleteAll(RBTNode* node);

    RBTNode* insertHelper(RBTNode* node, const K& key, const T& value);
    RBTNode* fixViolation(RBTNode* node);
    RBTNode* findMax(RBTNode* x);

};

// ------------------------------
// VectorRecordeuclideanDistance
// ------------------------------
class VectorRecord {
public:
    int id;
    std::string rawText;
    int rawLength;
    std::vector<float>* vector;
    double distanceFromReference;
    double norm;

    VectorRecord()
        : id(-1), rawLength(0), vector(nullptr), distanceFromReference(0.0) {}

    VectorRecord(int _id,
        const std::string& _rawText,
        std::vector<float>* _vec,
        double _dist)
        : id(_id),
        rawText(_rawText),
        rawLength(static_cast<int>(_rawText.size())),
        vector(_vec),
        distanceFromReference(_dist) {}

    // Overload operator << to print only the id
    friend std::ostream& operator<<(std::ostream& os, const VectorRecord& record);
};

// ------------------------------
// VectorStore
// ------------------------------
class VectorStore {
private:
    AVLTree<double, VectorRecord>* vectorStore; // distanceFromReference là khóa
    RedBlackTree<double, VectorRecord>* normIndex;  // norm đóng vai trò là khóa

    std::vector<float>* referenceVector; // Vector được người dùng cung cấp, không nhất thiết nằm trong, tính toán các vector khác dựa trên cái này
    VectorRecord* rootVector; // Nằm trong store, gần khoảng cách trung bình nhất

    int dimension; // Số chiều cố định của mọi vector trong store
    int count; // Số VectorRecord hiện có trong store
    double averageDistance; // Khoảng cách tb từ RV đến tất cả các vector hiện có trong store -> dùng để tìm root

    std::vector<float>* (*embeddingFunction)(const std::string&); // Con trỏ hàm ánh xạ

    double distanceByMetric(const std::vector<float>& a,
        const std::vector<float>& b,
        const std::string& metric) const;

    void rebuildRootIfNeeded();
    void rebuildTreeWithNewRoot(VectorRecord* newRoot);


public:
    VectorStore(int dimension,
        std::vector<float>* (*embeddingFunction)(const std::string&),
        const std::vector<float>& referenceVector);
    ~VectorStore();

    int size();
    bool empty();
    void clear();

    std::vector<float>* preprocessing(std::string rawText);
    void addText(std::string rawText);

    VectorRecord* getVector(int index);
    std::string   getRawText(int index);
    int           getId(int index);

    bool removeAt(int index);

    void setReferenceVector(const std::vector<float>& newReference);
    std::vector<float>* getReferenceVector() const;
    VectorRecord* getRootVector() const;
    double getAverageDistance() const;
    void setEmbeddingFunction(std::vector<float>* (*newEmbeddingFunction)(const std::string&));

    void forEach(void (*action)(std::vector<float>&, int, std::string&));
    std::vector<int> getAllIdsSortedByDistance() const;
    std::vector<VectorRecord*> getAllVectorsSortedByDistance() const;

    double cosineSimilarity(const std::vector<float>& v1, const std::vector<float>& v2);
    double l1Distance(const std::vector<float>& v1, const std::vector<float>& v2);
    double l2Distance(const std::vector<float>& v1, const std::vector<float>& v2);

    double estimateD_Linear(const std::vector<float>& query, int k, double averageDistance, const std::vector<float>& reference, double c0_bias = 1e-9, double c1_slope = 0.05);

    int findNearest(const std::vector<float>& query, std::string metric = "cosine");
    int* topKNearest(const std::vector<float>& query, int k, std::string metric = "cosine");

    int* rangeQueryFromRoot(double minDist, double maxDist) const;
    int* rangeQuery(const std::vector<float>& query, double radius, std::string metric = "cosine") const;
    int* boundingBoxQuery(const std::vector<float>& minBound, const std::vector<float>& maxBound) const;

    double getMaxDistance() const;
    double getMinDistance() const;
    VectorRecord computeCentroid(const std::vector<VectorRecord*>& records) const;
    VectorRecord* findVectorNearestToDistance(double targetDistance) const;

    // Helper 
    double euclideanDistance(const std::vector<float>* v1, const std::vector<float>* v2);
    double euclideanNorm(const std::vector<float>* v);
    double euclideanDistance(const std::vector<float>* v1, const std::vector<float>* v2) const;
    double euclideanNorm(const std::vector<float>* v) const;

    int getMaxId() const;
    void collectRecordHelp(const VectorRecord& record, vector<VectorRecord>& allRecord);
    void findNewRootVector();
    void restructureTree(const VectorRecord& newRoot);
    void deleteRecordExceptRoot(const VectorRecord& record);

    void pushHeap(vector<pair<double, int>>& heap, int index);
    void heapifyDown(vector<pair<double, int>>& heap, int index, int size);
    void heapSort(vector<pair<double, int>>& arr);
};

#endif // VECTORSTORE_H

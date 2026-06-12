// NOTE: Per assignment rules, only this single include is allowed here.
#include "VectorStore.h"

// =====================================
// AVLTree<K, T> implementation
// =====================================

// 0. Constructor có tham số đã định nghĩa trong file.h

// ==================== Các hàm protected ====================
// 1. rotateRight O(1)
template <class K, class T>
typename AVLTree<K, T>::AVLNode* AVLTree <K, T>::rotateRight(AVLNode*& node) {
    AVLNode* newRoot = node->pLeft;
    AVLNode* temp = newRoot->pRight;
    newRoot->pRight = node;
    node->pLeft = temp;
    return newRoot;
}

// 2. rotateLeft O(1)
template <class K, class T>
typename AVLTree <K, T>::AVLNode* AVLTree<K, T>::rotateLeft(AVLNode*& node) {
    AVLNode* newRoot = node->pRight;
    AVLNode* temp = newRoot->pLeft;
    newRoot->pLeft = node;
    node->pRight = temp;
    return newRoot;
}

// ==================== Các hàm public ====================
// 3. Constructor mặc định (gán root = nullptr) O(1)
template <class K, class T>
AVLTree<K, T>::AVLTree() : root(nullptr) {}

// 4. Destructor O(n)
template <class K, class T>
AVLTree<K, T>::~AVLTree() {
    clear();
}

// 5. Insert O(logn)
    // Hàm phụ
template <class K, class T>
typename AVLTree <K, T>::AVLNode* AVLTree<K, T>::insertHelper(AVLNode* node, const K& key, const T& value, bool& inserted) {
    if (node == nullptr) {
        inserted = true;
        return new AVLNode(key, value);
    }

    if (key < node->key) {
        node->pLeft = insertHelper(node->pLeft, key, value, inserted);
    }
    else if (key > node->key) {
        node->pRight = insertHelper(node->pRight, key, value, inserted);
    }
    else {
        inserted = false;
        return node;
    }

    if (inserted) {
        int left = height(node->pLeft);
        int right = height(node->pRight);

        // Hàm abs nằm trong thư viện nào 
        if (abs(left - right) > 1) {
            node = balanceTree(node);
        }
        else {
            updateBalance(node);
            // Khúc này là sao 
        }
    }
    return node;
}

// Hàm chính 
template <class K, class T>
void AVLTree <K, T>::insert(const K& key, const T& value) {
    bool inserted = false;
    root = insertHelper(root, key, value, inserted);
}

// 6. Remove O(logn)
    // Các hàm phụ
template <class K, class T>
typename AVLTree<K, T>::AVLNode* AVLTree<K, T>::removeHelper(AVLNode* node, const K& key, bool& removed) {
    // Xóa nút đầu tiên có giá trị bằng giá trị cần xóa 
    // Nếu mà không có thì không cần xóa gì hết 
    // Sử dụng node bé nhất bên phải để thay thế

    if (node == nullptr) {
        removed = false;
        return nullptr;
    }

    if (key < node->key) {
        node->pLeft = removeHelper(node->pLeft, key, removed);
    }
    else if (key > node->key) {
        node->pRight = removeHelper(node->pRight, key, removed);
    }
    else {
        removed = true;

        // TH1: Nếu mà không có con nào
        if (node->pLeft == nullptr && node->pRight == nullptr) {
            delete node;
            return nullptr;
        }

        // TH2: Nếu mà chỉ có 1 con trái hoặc 1 con phải
        else if (node->pLeft == nullptr) {
            AVLNode* temp = node->pRight;
            delete node;
            return temp;
        }
        else if (node->pRight == nullptr) {
            AVLNode* temp = node->pLeft;
            delete node;
            return temp;
        }
        else {
            // TH3: Nếu có 2 con 
            AVLNode* minNode = findMin(node->pRight);
            node->key = minNode->key;
            node->data = minNode->data;
            node->pRight = removeHelper(node->pRight, minNode->key, removed);
        }

    }

    if (removed && node != nullptr) {
        int leftH = height(node->pLeft);
        int rightH = height(node->pRight);

        if (abs(leftH - rightH) > 1) {
            node = balanceTree(node);
        }
        else {
            updateBalance(node);
        }
    }

    return node;
}

template < class K, class T>
int AVLTree<K, T>::height(AVLNode* node) const {
    if (node == nullptr) return 0;
    return 1 + max(height(node->pLeft), height(node->pRight));
}

// Cập nhật lại height bằng các trường hợp xoay 
template<class K, class T>
void AVLTree<K, T>::updateBalance(AVLNode* node) {
    if (node == nullptr) return;

    int leftHeight = height(node->pLeft);
    int rightHeight = height(node->pRight);
    int diff = rightHeight - leftHeight;

    if (diff == -1) node->balance = LH;
    else if (diff == 0) node->balance = EH;
    else node->balance = RH;
}

// Tìm giá trị nhỏ nhất bên phải để thay cho node bị xóa: chưa định nghĩa trong .h
template <class K, class T>
typename AVLTree<K, T>::AVLNode* AVLTree<K, T>::findMin(AVLNode* node) {
    if (node == nullptr) return nullptr;

    while (node->pLeft != nullptr) {
        node = node->pLeft;
    }
    return node;
}

template <class K, class T>
typename AVLTree<K, T>::AVLNode* AVLTree<K, T>::findMax(AVLNode* node) const {
    if (node == nullptr) return nullptr;

    // Node phải nhất chính là max (vì AVL sắp xếp theo key)
    while (node->pRight != nullptr) {
        node = node->pRight;
    }

    return node;
}

// Hàm để xoay các trường hợp 
template <class K, class T>
typename AVLTree<K, T>::AVLNode* AVLTree<K, T>::balanceTree(AVLNode*& node) {
    updateBalance(node);

    int leftHeight = height(node->pLeft);
    int rightHeight = height(node->pRight);
    int diff = rightHeight - leftHeight;

    // TH LỆCH TRÁI (diff < -1, tức leftHeight cao hơn ít nhất 2)
    if (diff < -1) {
        if (node->pLeft == nullptr) return node;

        int leftDiff = height(node->pLeft->pRight) - height(node->pLeft->pLeft);

        if (leftDiff <= 0) {
            // Left-Left case
            node = rotateRight(node);
        }
        else {
            // Left-Right case
            node->pLeft = rotateLeft(node->pLeft);
            node = rotateRight(node);
        }
        updateBalance(node->pLeft);
        updateBalance(node->pRight);
        updateBalance(node);
    }

    // TH LỆCH PHẢI (diff > 1, tức rightHeight cao hơn ít nhất 2)
    else if (diff > 1) {
        if (node->pRight == nullptr) return node;

        int rightDiff = height(node->pRight->pRight) - height(node->pRight->pLeft);

        if (rightDiff >= 0) {
            // Right-Right case
            node = rotateLeft(node);
        }
        else {
            // Right-Left case
            node->pRight = rotateRight(node->pRight);
            node = rotateLeft(node);
        }
        updateBalance(node->pLeft);
        updateBalance(node->pRight);
        updateBalance(node);
    }

    return node;
}

// Hàm chính 
template <class K, class T>
void AVLTree<K, T>::remove(const K& key) {
    bool removed = false;
    root = removeHelper(root, key, removed);
}

// 7. Hàm constains O(logn)
template <class K, class T>
bool AVLTree<K, T>::containsHelper(AVLNode* node, const K& key) const {
    if (node == nullptr) return false;
    if (key == node->key) return true;
    if (key < node->key) return containsHelper(node->pLeft, key);
    return containsHelper(node->pRight, key);
}

template <class K, class T>
bool AVLTree<K, T>::contains(const K& key) const {
    return containsHelper(root, key);
}

// 8. getHeight O(n)
template <class K, class T>
int AVLTree<K, T>::getHeight() const {
    return height(root);
}

// 9. getSize O(n)
// Hàm này là helper cho getSize 
template <class K, class T>
int AVLTree<K, T>::countNodes(AVLNode* node) const {
    if (node == nullptr) return 0;
    return 1 + countNodes(node->pLeft) + countNodes(node->pRight);
}

template <class K, class T>
int AVLTree <K, T>::getSize() const {
    return countNodes(root);
}

// 10. empty O(1)
template <class K, class T>
bool AVLTree<K, T>::empty() const {
    return root == nullptr;
}

// 11. clear O(n)
template <class K, class T>
void AVLTree<K, T>::clearHelper(AVLNode* node) {
    if (node == nullptr) return;
    clearHelper(node->pLeft);
    clearHelper(node->pRight);
    delete node;
}

template <class K, class T>
void AVLTree <K, T>::clear() {
    clearHelper(root);
    root = nullptr;
}

// 12. inorderTraversal O(n)
template <class K, class T>
void AVLTree<K, T>::inorderHelper(AVLNode* node, void (*action)(const T&)) const {
    if (node == nullptr) return;
    inorderHelper(node->pLeft, action);
    action(node->data);
    inorderHelper(node->pRight, action);
}

template <class K, class T>
void AVLTree<K, T>::inorderTraversal(void (*action)(const T&)) const {
    inorderHelper(root, action);
}


// 13. Hàm printTreeStruture đã được định nghĩa phía trên
// Helper function to print n spaces for tree visualization
void printNSpace(int n) {
    for (int i = 0; i < n; i++) {
        std::cout << " ";
    }
}

template <class K, class T>
void AVLTree<K, T>::printTreeStructure() const {
    int height = this->getHeight();
    if (this->root == NULL)
    {
        cout << "NULL\n";
        return;
    }
    queue<AVLNode*> q;
    q.push(root);
    AVLNode* temp;
    int count = 0;
    int maxNode = 1;
    int level = 0;
    int space = pow(2, height);
    printNSpace(space / 2);
    while (!q.empty())
    {
        temp = q.front();
        q.pop();
        if (temp == NULL)
        {
            cout << " ";
            q.push(NULL);
            q.push(NULL);
        }
        else
        {
            cout << temp->data;
            q.push(temp->pLeft);
            q.push(temp->pRight);
        }
        printNSpace(space);
        count++;
        if (count == maxNode)
        {
            cout << endl;
            count = 0;
            maxNode *= 2;
            level++;
            space /= 2;
            printNSpace(space / 2);
        }
        if (level == height)
            return;
    }
}

// Range search helper (private)
template <class K, class T>
template<typename Func>
void AVLTree<K, T>::rangeSearchHelper(AVLNode* node, double minDist, double maxDist, Func action) {
    if (node == nullptr) return;

    // key chính là distanceFromReference
    double dist = node->key;

    // Pruning: chỉ duyệt các nhánh cần thiết
    if (dist < minDist) {
        // Khoảng cách nhỏ hơn min → chỉ tìm bên phải (giá trị lớn hơn)
        rangeSearchHelper(node->pRight, minDist, maxDist, action);
    }
    else if (dist > maxDist) {
        // Khoảng cách lớn hơn max → chỉ tìm bên trái (giá trị nhỏ hơn)
        rangeSearchHelper(node->pLeft, minDist, maxDist, action);
    }
    else {
        // Trong khoảng [minDist, maxDist]:
        // 1. Tìm bên trái
        rangeSearchHelper(node->pLeft, minDist, maxDist, action);

        // 2. Thu thập node hiện tại
        action(node->data);

        // 3. Tìm bên phải
        rangeSearchHelper(node->pRight, minDist, maxDist, action);
    }
}

// Range search (public)
template <class K, class T>
template<typename Func>
void AVLTree<K, T>::rangeSearch(double minDist, double maxDist, Func action) {
    rangeSearchHelper(root, minDist, maxDist, action);
}

// =====================================
// RedBlackTree<K, T> implementation
// =====================================

// CÁC PHƯƠNG THỨC CLASS RBTNODE
// 1. Constructor O(1)
template <class K, class T>  // RBT nằm trong RedBlackTree nên cần khai báo rõ 
RedBlackTree<K, T>::RBTNode::RBTNode(const K& key, const T& value)
    : key(key), data(value), color(RED),
    left(nullptr), right(nullptr), parent(nullptr) {}

// 2. Đổi màu nút hiện tại sang đỏ O(1)
template <class K, class T>
void RedBlackTree<K, T>::RBTNode::recolorToRed() {
    this->color = RED;
}

// 3. Đổi màu nút hiện tại sang đen O(1)
template <class K, class T>
void RedBlackTree<K, T>::RBTNode::recolorToBlack() {
    this->color = BLACK;
}

// CÁC PHƯƠNG THỨC CLASS REDBLACKTREE
 // ==================== Các hàm protected ====================
// 1. rotateLeft O(1)
template <class K, class T>
void RedBlackTree<K, T>::rotateLeft(RBTNode* node) {
    // Nhận 1 con trỏ kiểu RBTNode<K,T>
    if (node == nullptr) return;
    // Nếu mà không truyền được node nào vào

    RBTNode* r = node->right;
    if (r == nullptr) return;
    // Đi tìm con phải của node hiện tại 
    // Nếu mà không có con phải tức là node hiện tại chỉ có mình nó

    node->right = r->left;
    if (r->left != nullptr) r->left->parent = node;

    r->parent = node->parent;

    if (node->parent == nullptr) root = r;
    else if (node == node->parent->left) node->parent->left = r;
    else node->parent->right = r;
    // Nếu mà node hiện tại không có cha, tức là nó là root, cập nhật lại 
    // Nếu mà node là con trái thì cập nhật lại left của parent trỏ đến r 
    // Nếu là con phải thì cập nhật lại parent right trỏ đến r 

    r->left = node;
    node->parent = r;
    // Cập nhật lại node con và parent 
}

// 2. rotateRight O(1)
template <class K, class T>
void RedBlackTree<K, T>::rotateRight(RBTNode* node) {
    if (node == nullptr) return;
    RBTNode* l = node->left;
    if (l == nullptr) return;

    node->left = l->right;
    if (l->right != nullptr) l->right->parent = node;
    l->parent = node->parent;

    if (node->parent == nullptr) root = l;
    else if (node == node->parent->right) node->parent->right = l;
    else node->parent->left = l;

    l->right = node;
    node->parent = l;
}

// 3. lowerBoundNode O(logn)
template <class K, class T>
typename RedBlackTree<K, T>::RBTNode* RedBlackTree<K, T>::lowerBoundNode(const K& key) const {
    // Tìm nút đầu tiên có khóa >= key
    RBTNode* current = root;
    RBTNode* result = nullptr;

    while (current != nullptr) {
        if (current->key >= key) {
            result = current;
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    return result;
}

// 4. upperBoundNode O(logn)
template <class K, class T>
typename RedBlackTree<K, T>::RBTNode* RedBlackTree<K, T>::upperBoundNode(const K& key) const {
    // Tìm node đầu tiên có khóa > key
    RBTNode* current = root;
    RBTNode* result = nullptr;

    while (current != nullptr) {
        if (current->key > key) {
            result = current;
            current = current->left;
            // Dòng này quan trọng nè 
            // Mặc dù đã tìm được node >= key 
            // Nhưng vẫn có node nhỏ hơn và vẫn >= key nên cần tìm tiếp
        }
        else {
            current = current->right;
        }
    }
    return result;
}

// ==================== Các hàm public ====================
// 5. constructor O(1)
template <class K, class T>
RedBlackTree<K, T>::RedBlackTree() : root(nullptr) {}

// 6. Destructor O(n)
template <class K, class T>
RedBlackTree<K, T>::~RedBlackTree() {
    clear();
}

// 7. empty O(1)
template <class K, class T>
bool RedBlackTree<K, T>::empty() const {
    return root == nullptr;
}

// ́8. size O(n)
// countNode này là hàm phụ
template <class K, class T>
int RedBlackTree<K, T>::countNodes(RBTNode* node) const {
    if (node == nullptr) return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}

template <class K, class T>
int RedBlackTree<K, T>::size() const {
    return countNodes(root);
}

// 9. clear O(n)
template <class K, class T>
void RedBlackTree<K, T>::clear() {
    deleteAll(root);
    root = nullptr;
}

template <class K, class T>
void RedBlackTree<K, T>::deleteAll(RBTNode* node) {
    if (node == nullptr) return;
    deleteAll(node->left);
    deleteAll(node->right);
    delete node;
}

// 10. Insertion O(logn)
template <class K, class T>
typename RedBlackTree<K, T>::RBTNode* RedBlackTree<K, T>::insertHelper(RBTNode* node, const K& key, const T& value) {
    if (node == nullptr) return new RBTNode(key, value);

    if (key < node->key) {
        node->left = insertHelper(node->left, key, value);
        if (node->left != nullptr) {
            node->left->parent = node;
        }
    }
    else if (key > node->key) {
        node->right = insertHelper(node->right, key, value);
        if (node->right != nullptr) {
            node->right->parent = node;
        }
    }
    else {
        node->data = value;
        return node;
    }

    return fixViolation(node);
}

template <class K, class T>
typename RedBlackTree<K, T>::RBTNode* RedBlackTree<K, T>::fixViolation(RBTNode* node) {
    if (node == nullptr) return node;

    // Kiểm tra RED-RED violation ở con trái
    if (node->left != nullptr && node->left->color == RED) {
        // Con trái là RED - kiểm tra cháu

        // Left-Left case
        if (node->left->left != nullptr && node->left->left->color == RED) {
            RBTNode* uncle = node->right;

            if (uncle != nullptr && uncle->color == RED) {
                // Uncle RED → Recolor
                node->left->recolorToBlack();
                uncle->recolorToBlack();
                if (node != root) {
                    node->recolorToRed();
                }
            }
            else {
                // Uncle BLACK → Rotate
                rotateRight(node);
                node = node->parent;
                node->recolorToBlack();
                node->right->recolorToRed();
            }
        }
        // Left-Right case
        else if (node->left->right != nullptr && node->left->right->color == RED) {
            RBTNode* uncle = node->right;

            if (uncle != nullptr && uncle->color == RED) {
                // Uncle RED → Recolor
                node->left->recolorToBlack();
                uncle->recolorToBlack();
                if (node != root) {
                    node->recolorToRed();
                }
            }
            else {
                // Uncle BLACK → Double rotation
                rotateLeft(node->left);
                rotateRight(node);
                node = node->parent;
                node->recolorToBlack();
                node->right->recolorToRed();
            }
        }
    }

    // Kiểm tra RED-RED violation ở con phải (tương tự)
    if (node->right != nullptr && node->right->color == RED) {
        // Right-Right case
        if (node->right->right != nullptr && node->right->right->color == RED) {
            RBTNode* uncle = node->left;

            if (uncle != nullptr && uncle->color == RED) {
                node->right->recolorToBlack();
                uncle->recolorToBlack();
                if (node != root) {
                    node->recolorToRed();
                }
            }
            else {
                rotateLeft(node);
                node = node->parent;
                node->recolorToBlack();
                node->left->recolorToRed();
            }
        }
        // Right-Left case
        else if (node->right->left != nullptr && node->right->left->color == RED) {
            RBTNode* uncle = node->left;

            if (uncle != nullptr && uncle->color == RED) {
                node->right->recolorToBlack();
                uncle->recolorToBlack();
                if (node != root) {
                    node->recolorToRed();
                }
            }
            else {
                rotateRight(node->right);
                rotateLeft(node);
                node = node->parent;
                node->recolorToBlack();
                node->left->recolorToRed();
            }
        }
    }

    return node;
}

template <class K, class T>
void RedBlackTree<K, T>::insert(const K& key, const T& value) {
    if (root == nullptr) {
        root = new RBTNode(key, value);
        root->recolorToBlack();
    }
    else {
        root = insertHelper(root, key, value);
        root->recolorToBlack(); // Root luôn là BLACK
    }
}

// 11. remove O(logn)
  // Helper methods từ code mẫu
template <class K, class T>
typename RedBlackTree<K, T>::RBTNode* RedBlackTree<K, T>::RBTNode::uncle() {
    if (parent == nullptr || parent->parent == nullptr)
        return nullptr;

    if (parent->isOnLeft())
        return parent->parent->right;
    else
        return parent->parent->left;
}

template <class K, class T>
bool RedBlackTree<K, T>::RBTNode::isOnLeft() const {
    return this == parent->left;
}

template <class K, class T>
typename RedBlackTree<K, T>::RBTNode* RedBlackTree<K, T>::RBTNode::sibling() {
    if (parent == nullptr)
        return nullptr;

    if (isOnLeft())
        return parent->right;

    return parent->left;
}

template <class K, class T>
bool RedBlackTree<K, T>::RBTNode::hasRedChild() {
    return (left != nullptr && left->color == RED) ||
        (right != nullptr && right->color == RED);
}

// Implementation của fixRedRed
template <class K, class T>
void RedBlackTree<K, T>::fixRedRed(RBTNode* x) {
    // Nếu x là root, đổi màu đen và return
    if (x == root) {
        x->recolorToBlack();
        return;
    }

    // Khởi tạo parent, grandparent, uncle
    RBTNode* parent = x->parent;
    RBTNode* grandparent = parent->parent;
    RBTNode* uncle = x->uncle();

    if (parent->color != BLACK) {
        if (uncle != nullptr && uncle->color == RED) {
            // Uncle đỏ - thực hiện recolor và đệ quy
            parent->recolorToBlack();
            uncle->recolorToBlack();
            grandparent->recolorToRed();
            fixRedRed(grandparent);
        }
        else {
            // Uncle đen hoặc null - thực hiện rotation
            if (parent->isOnLeft()) {
                if (x->isOnLeft()) {
                    // Left-Left case
                    swapColors(parent, grandparent);
                }
                else {
                    // Left-Right case
                    rotateLeft(parent);
                    swapColors(x, grandparent);
                }
                // Rotation cho cả Left-Left và Left-Right
                rotateRight(grandparent);
            }
            else {
                if (x->isOnLeft()) {
                    // Right-Left case
                    rotateRight(parent);
                    swapColors(x, grandparent);
                }
                else {
                    // Right-Right case
                    swapColors(parent, grandparent);
                }
                // Rotation cho cả Right-Right và Right-Left
                rotateLeft(grandparent);
            }
        }
    }
}

// Swap colors
template <class K, class T>
void RedBlackTree<K, T>::swapColors(RBTNode* x1, RBTNode* x2) {
    Color temp = x1->color;
    x1->color = x2->color;
    x2->color = temp;
}

// Swap values
template <class K, class T>
void RedBlackTree<K, T>::swapValues(RBTNode* u, RBTNode* v) {
    K tempKey = u->key;
    T tempData = u->data;

    u->key = v->key;
    u->data = v->data;

    v->key = tempKey;
    v->data = tempData;
}

// Search function
template <class K, class T>
typename RedBlackTree<K, T>::RBTNode* RedBlackTree<K, T>::search(const K& key) {
    RBTNode* temp = root;
    while (temp != nullptr) {
        if (key < temp->key) {
            if (temp->left == nullptr)
                break;
            else
                temp = temp->left;
        }
        else if (key == temp->key) {
            break;
        }
        else {
            if (temp->right == nullptr)
                break;
            else
                temp = temp->right;
        }
    }
    return temp;
}

// Successor function (tìm node trái nhất trong subtree phải)
template <class K, class T>
typename RedBlackTree<K, T>::RBTNode* RedBlackTree<K, T>::findMax(RBTNode* x) {
    RBTNode* temp = x;
    while (temp->right != nullptr) temp = temp->right;
    return temp;
}


// Find replacement node for deletion
template <class K, class T>
typename RedBlackTree<K, T>::RBTNode* RedBlackTree<K, T>::BSTreplace(RBTNode* x) {
    // Node có 2 con
    if (x->left != nullptr && x->right != nullptr)
        return findMax(x->right);

    // Node là lá
    if (x->left == nullptr && x->right == nullptr)
        return nullptr;

    // Node có 1 con
    if (x->left != nullptr)
        return x->left;
    else
        return x->right;
}

// Delete node
template <class K, class T>
void RedBlackTree<K, T>::deleteNode(RBTNode* v) {
    RBTNode* u = BSTreplace(v);

    // True khi u và v đều đen
    bool uvBlack = ((u == nullptr || u->color == BLACK) && (v->color == BLACK));
    RBTNode* parent = v->parent;

    if (u == nullptr) {
        // u là NULL nên v là lá
        if (v == root) {
            // v là root - set root = null
            root = nullptr;
        }
        else {
            if (uvBlack) {
                // u và v đều đen - fix double black tại v
                fixDoubleBlack(v);
            }
            else {
                // u hoặc v là đỏ
                if (v->sibling() != nullptr)
                    v->sibling()->recolorToRed();
            }

            // Xóa v khỏi cây
            if (v->isOnLeft()) {
                parent->left = nullptr;
            }
            else {
                parent->right = nullptr;
            }
        }
        delete v;
        return;
    }

    if (v->left == nullptr || v->right == nullptr) {
        // v có 1 con
        if (v == root) {
            // v là root - gán giá trị u cho v và xóa u
            v->key = u->key;
            v->data = u->data;
            v->left = v->right = nullptr;
            delete u;
        }
        else {
            // Tách v khỏi cây và đưa u lên
            if (v->isOnLeft()) {
                parent->left = u;
            }
            else {
                parent->right = u;
            }
            delete v;
            u->parent = parent;
            if (uvBlack) {
                // u và v đều đen - fix double black tại u
                fixDoubleBlack(u);
            }
            else {
                // u hoặc v đỏ - đổi u thành đen
                u->recolorToBlack();
            }
        }
        return;
    }

    // v có 2 con - swap values với successor và đệ quy
    swapValues(u, v);
    deleteNode(u);
}

// Fix double black
template <class K, class T>
void RedBlackTree<K, T>::fixDoubleBlack(RBTNode* x) {
    if (x == root)
        return;

    RBTNode* sibling = x->sibling();
    RBTNode* parent = x->parent;

    if (sibling == nullptr) {
        // Không có sibling - double black đẩy lên
        fixDoubleBlack(parent);
    }
    else {
        if (sibling->color == RED) {
            // Sibling đỏ
            parent->recolorToRed();
            sibling->recolorToBlack();
            if (sibling->isOnLeft()) {
                rotateRight(parent);
            }
            else {
                rotateLeft(parent);
            }
            fixDoubleBlack(x);
        }
        else {
            // Sibling đen
            if (sibling->hasRedChild()) {
                // Ít nhất 1 con đỏ
                if (sibling->left != nullptr && sibling->left->color == RED) {
                    if (sibling->isOnLeft()) {
                        // Left-Left case
                        sibling->left->color = sibling->color;
                        sibling->color = parent->color;
                        rotateRight(parent);
                    }
                    else {
                        // Right-Left case
                        sibling->left->color = parent->color;
                        rotateRight(sibling);
                        rotateLeft(parent);
                    }
                }
                else {
                    if (sibling->isOnLeft()) {
                        // Left-Right case
                        sibling->right->color = parent->color;
                        rotateLeft(sibling);
                        rotateRight(parent);
                    }
                    else {
                        // Right-Right case
                        sibling->right->color = sibling->color;
                        sibling->color = parent->color;
                        rotateLeft(parent);
                    }
                }
                parent->recolorToBlack();
            }
            else {
                // 2 con đen
                sibling->recolorToRed();
                if (parent->color == BLACK)
                    fixDoubleBlack(parent);
                else
                    parent->recolorToBlack();
            }
        }
    }
}

// Remove function 
template <class K, class T>
void RedBlackTree<K, T>::remove(const K& key) {
    if (root == nullptr)
        return;

    RBTNode* v = search(key);

    if (v->key != key) {
        // Node không tìm thấy
        return;
    }

    deleteNode(v);
}

// 12. find O(logn)
template <class K, class T>
typename RedBlackTree<K, T>::RBTNode*
RedBlackTree<K, T>::find(const K& key) const {
    // Các hàm này chưa đánh dấu node mới chèn vào là đỏ mà constructor của mình khi khởi tọa một node mặc định nó là đỏ 
    RBTNode* current = root;
    while (current != nullptr) {
        if (key == current->key) return current;
        else if (key < current->key) current = current->left;
        else current = current->right;
    }
    return nullptr;
}

// 13. contains O(logn)
template <class K, class T>
bool RedBlackTree<K, T>::contains(const K& key) const {
    return find(key) != nullptr;
}

// 14. lowerBound O(logn)
template <class K, class T>
typename RedBlackTree<K, T>::RBTNode* RedBlackTree<K, T>::lowerBound(const K& key, bool& found) const {
    // Tìm node nhỏ nhất có khóa >= key
    RBTNode* current = root;
    RBTNode* result = nullptr;

    while (current != nullptr) {
        if (current->key >= key) {
            result = current;
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    return result;
}

// 15. upperBound O(logn)
template <class K, class T>
typename RedBlackTree<K, T>::RBTNode*
RedBlackTree<K, T>::upperBound(const K& key, bool& found) const {
    RBTNode* current = root;
    RBTNode* result = nullptr;

    while (current != nullptr) {
        if (current->key > key) {
            result = current;
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    return result;
}

// 16. printTreeStructrure (đề đã cho sẵn) O(n)
template <class K, class T>
void RedBlackTree<K, T>::printTreeStructure() const {
    if (this->root == nullptr) {
        cout << "NULL\n";
        return;
    }

    queue<RBTNode*> q;
    q.push(root);
    RBTNode* temp;
    int count = 0;
    int maxNode = 1;
    int level = 0;

    // Calculate tree height for spacing
    int height = 0;
    queue<RBTNode*> heightQ;
    heightQ.push(root);
    while (!heightQ.empty()) {
        int size = heightQ.size();
        height++;
        for (int i = 0; i < size; i++) {
            RBTNode* node = heightQ.front();
            heightQ.pop();
            if (node->left) heightQ.push(node->left);
            if (node->right) heightQ.push(node->right);
        }
    }

    int space = pow(2, height);
    printNSpace(space / 2);

    while (!q.empty()) {
        temp = q.front();
        q.pop();

        if (temp == nullptr) {
            cout << "NULL";
            q.push(nullptr);
            q.push(nullptr);
        }
        else {
            // Print node data and color as tuple: (data, color)
            cout << "(" << temp->data << ",";
            if (temp->color == RED) {
                cout << "R)";
            }
            else {
                cout << "B)";
            }

            q.push(temp->left);
            q.push(temp->right);
        }

        printNSpace(space);
        count++;

        if (count == maxNode) {
            cout << endl;
            count = 0;
            maxNode *= 2;
            level++;
            space /= 2;
            printNSpace(space / 2);
        }

        if (level == height) {
            return;
        }
    }
}


// =====================================
// VectorRecord implementation
// =====================================
// Overload operator << for VectorRecord - prints only the id
std::ostream& operator<<(std::ostream& os, const VectorRecord& record) {
    os << record.id;
    return os;
}
// Mỗi khi chèn một văn bản vào vector store thì nó sẽ ánh xạ (embedding) thành 1 vector và lưu vào VectorRecord 
    // 1.id: dùng để lưu mã định dang của record
    // 2. rawText: chuỗi văn bản gốc trước khi được mã hóa 
    // 3. rawLength: chiều dài văn bản gốc 
    // 4. vector (vector<float>*): con trỏ đến mảng số được mã hóa (kích thước = kích thước cố định của VS)
    // 5. distanceFromReference: khoảng cách từ vector này đến referece vector 
    // 6. norm: độ lớn vector 

// =====================================
// VectorStore implementation
// =====================================

// 1.Dùng RBT: Lấy ra khoảng 200 vector có chuẩn độ dài từ 9.5 đến 10.5 (thay vì 1 triệu vector trong toàn bộ store)
    // Dược dùng để sắp xếp các vector theo chuẩn Euclid (tức là theo độ dài)
    // Nhằm loại bỏ nhanh các vector có khoảng cách quá chênh lệch so với vector cần truy vấn 
    // Lọc nhanh bằng hàm upper_bound (norm - e), hàm lower_bound (norm + e)
// 2: Dùng AVL: Tính khoảng cách chính xác đến Q. Chọn top-k gần nhất
    // Mỗi node của AVL là khoảng cách đến 1 vector đặc biệt gọi là reference vector  (vector này không nằm trong cây)
    // Nhờ lưu theo cấu trúc AVL mà những cái vector có khoảng cách gần nhau sẽ nằm gần nhau trong cây -> tìm hàng xóm gần nhất 
    // Có thể duyệt theo một khoảng phạm vi (ví dụ như trong khoảng từ 0.1 đến 0.4)
// 3: Các tham số 
    // 1. vectorStore: cây AVL sắp xếp theo distaceFromReference 
    // 2. normIndex: cây RBT sắp xếp theo norm 
    // 3. referenceVector: vector tham chiều do người dùng cung cấp 
    // 4. rootVector: (chỉ có ý nghĩa với AVL) một vector thuộc store, được chọn sao cho distanceFromReference gần với trung bình của toàn bộ vector 
    // 5. dimension: chiều cố định của mọi vector 
    // 6. count: số lượng vector hiện có 
    // 7. averageDistance: khoảng cách tb từ RV đến tất cả các vector trong store -> dùng để chọn rootVector 
    // 8. embeddingFunction: hàm ánh xạ string (do người dùng cung cấp)

 // ==================== Các hàm public ====================

 // 1. Constructor O(1)
VectorStore::VectorStore(int dimension, vector<float>* (*embeddingFunction) (const string&), const vector<float>& referenceVector) {
    // 1
    this->vectorStore = new AVLTree <double, VectorRecord>();
    // 2
    this->normIndex = new RedBlackTree <double, VectorRecord>();
    // 3
    this->referenceVector = new vector<float>(referenceVector);
    // 4
    this->rootVector = nullptr;
    // 5
    this->dimension = dimension;
    // 6
    this->count = 0;
    // 7
    this->averageDistance = 0.0;
    // 8
    this->embeddingFunction = embeddingFunction;

    // Store sẽ trống cho đến khi thêm vector đầu tiên
}

// 2. Destructor O(n)
VectorStore::~VectorStore() {
    // Gọi clear để xóa toàn bộ dữ liệu trong store
    clear();

    // Giải phóng reference vector
    if (referenceVector != nullptr) {
        delete referenceVector;
        referenceVector = nullptr;
    }

    // Giải phóng cây AVL 
    if (vectorStore != nullptr) {
        delete vectorStore;
        vectorStore = nullptr;
    }

    // Giải phóng Red-Black Tree 
    if (normIndex != nullptr) {
        delete normIndex;
        normIndex = nullptr;
    }
}

// 3. size O(1)
int VectorStore::size() {
    return count;
}

// 4. empty O(1)
bool VectorStore::empty() {
    return count == 0;
}

// 5. clear O(n)
void deleteRecord(const VectorRecord& record) {
    if (record.vector != nullptr) {
        delete record.vector;
    }
}

void VectorStore::clear() {
    // Nếu đã rỗng rồi không cần làm gì nữa
    if (empty()) return;

    // Đề bài chỉ yêu cầu giữ lại reference vector chứ không phải root
    // Giữ lại reference vectro vì destructor sẽ xóa reference 
    if (vectorStore != nullptr) {
        vectorStore->inorderTraversal(deleteRecord);
        vectorStore->clear();
    }

    if (normIndex != nullptr) {
        normIndex->clear();
    }

    count = 0;
    averageDistance = 0.0;
    rootVector = nullptr;

    // Vẫn còn reference Vector 
}

// 6. preprocessing O(d) với d là số chiều 
vector<float>* VectorStore::preprocessing(string rawText) {
    // 1. Gọi embeddingFunction để ánh xạ chuỗi rawText thành vector 
    // 2. Nếu số chiều > dimension, cắt bớt các phần tử 
    // 3. Nếu số chiều < dimension, thêm các phần 0.0 vào cuối (padding)
    if (embeddingFunction == nullptr) {
        throw runtime_error("EmbeddingFunction is nullptr");
    }

    vector <float>* embeddingVector = embeddingFunction(rawText);

    if (embeddingVector == nullptr) {
        throw runtime_error("Embedding function returned nullptr");
    }

    int embeddedSize = embeddingVector->size();

    // Nếu số chiều > dimension -> cắt bớt
    // Nếu số chiều < dimension -> thêm padding 0.0 ở cuối

    if (embeddedSize > dimension) {
        embeddingVector->resize(dimension);
    }
    else if (embeddedSize < dimension) {
        embeddingVector->resize(dimension, 0.0f);
    }

    return embeddingVector;
}

// 7. addText 
double VectorStore::euclideanDistance(const std::vector<float>* v1, const std::vector<float>* v2) {
    // Tính khoảng cách của 2 con trỏ 
    // Nếu 1 trong 2 con trỏ là null thì không thể tính khoảng cách 
    if (v1 == nullptr || v2 == nullptr) {
        return 0.0;
    }

    // Vì hàm tạo bên trên đã đảm bảo số chiều luôn bằng nhau nên không cần xử lí trường hợp khác số chiều

    double sum = 0.0;
    for (size_t i = 0; i < v1->size(); i++) {
        double diff = (*v1)[i] - (*v2)[i];
        sum += diff * diff;
    }

    return sqrt(sum);
}

double VectorStore::euclideanNorm(const std::vector<float>* v) {
    // Tính chiều dài của 1 con trỏ 
    if (v == nullptr) return 0.0;

    double sum = 0.0;
    for (size_t i = 0; i < v->size(); i++) {
        sum += (*v)[i] * (*v)[i];
    }

    return sqrt(sum);
}

// Phiên bằng const 
double VectorStore::euclideanDistance(const std::vector<float>* v1, const std::vector<float>* v2) const {
    // Nhận 2 vector dưới dạng con trỏ 
    // Nếu 1 trong 2 con trỏ là null thì không thể tính khoảng cách 
    if (v1 == nullptr || v2 == nullptr) {
        return 0.0;
    }

    // Vì hàm tạo bên trên đã đảm bảo số chiều luôn bằng nhau nên không cần xử lí trường hợp tạo

    double sum = 0.0;
    for (size_t i = 0; i < v1->size(); i++) {
        double diff = (*v1)[i] - (*v2)[i];
        sum += diff * diff;
    }

    return sqrt(sum);

}

double VectorStore::euclideanNorm(const std::vector<float>* v) const {
    if (v == nullptr) return 0.0;

    double sum = 0.0;
    for (size_t i = 0; i < v->size(); i++) {
        sum += (*v)[i] * (*v)[i];
    }

    return sqrt(sum);
}

int VectorStore::getMaxId() const {
    static int maxId;
    maxId = -1;

    auto findMax = [](const VectorRecord& record) {
        if (record.id > maxId) maxId = record.id;
        };

    vectorStore->inorderTraversal(findMax);
    return maxId;
}

// O(logn) trong trường hợp vẫn giữa nguyên root 
// O(nlogn) trong trường hợp cần thay đổi root 
void VectorStore::addText(string rawText) {
    vector<float>* processedVector = preprocessing(rawText);
    double distFromRef = euclideanDistance(referenceVector, processedVector);
    double vectorNorm = euclideanNorm(processedVector);

    VectorRecord newRecord;
    if (count == 0) {
        newRecord.id = 1;
    }
    else {
        newRecord.id = getMaxId() + 1;
    }
    newRecord.rawText = rawText;
    newRecord.rawLength = rawText.length();
    newRecord.vector = processedVector;
    newRecord.distanceFromReference = distFromRef;
    newRecord.norm = vectorNorm;

    averageDistance = (averageDistance * count + distFromRef) / (count + 1);

    if (empty()) {
        rootVector = new VectorRecord(newRecord);
        vectorStore->insert(distFromRef, newRecord);
        normIndex->insert(vectorNorm, newRecord);
        count++;
        return;
    }

    double currentRootDiff = abs(rootVector->distanceFromReference - averageDistance);
    double newRecordDiff = abs(distFromRef - averageDistance);

    if (newRecordDiff < currentRootDiff) {
        restructureTree(newRecord);
    }
    else {
        vectorStore->insert(distFromRef, newRecord);
        normIndex->insert(vectorNorm, newRecord);
    }

    count++;
}

void VectorStore::restructureTree(const VectorRecord& newRoot) {
    static vector<VectorRecord>* tempRecords;
    vector<VectorRecord> allRecords;
    tempRecords = &allRecords;

    auto collectRecords = [](const VectorRecord& record) {
        if (tempRecords != nullptr) {
            tempRecords->push_back(record);
        }
        };

    vectorStore->inorderTraversal(collectRecords);
    tempRecords = nullptr;

    allRecords.push_back(newRoot);
    vectorStore->clear();
    normIndex->clear();

    *rootVector = newRoot;
    for (const auto& record : allRecords) {
        vectorStore->insert(record.distanceFromReference, record);
        normIndex->insert(record.norm, record);
    }
}

// 8. getVector O(n) 
VectorRecord* VectorStore::getVector(int index) {
    if (index < 0 || index >= count) {
        throw out_of_range("Index is invalid!");
    }

    // Dùng STATIC thay vì capture
    static int currentIndex;
    static int targetIndex;
    static VectorRecord* result;

    // Khởi tạo giá trị
    currentIndex = 0;
    targetIndex = index;
    result = nullptr;

    // Lambda KHÔNG CAPTURE - có thể convert thành function pointer
    auto findAtIndex = [](const VectorRecord& record) {
        if (currentIndex == targetIndex) {
            result = const_cast<VectorRecord*>(&record);
        }
        currentIndex++;
        };

    vectorStore->inorderTraversal(findAtIndex);
    return result;
}

// 9. getRawText O(n)
string VectorStore::getRawText(int index) {
    // Kiểm tra chỉ số hợp lệ
    if (index < 0 || index >= count) {
        throw out_of_range("Index is invalid!");
    }

    // Dùng static variables để truyền dữ liệu cho lambda không capture
    static int targetIndex = -1;
    static int currentPos = 0;
    static string result = "";

    targetIndex = index;
    currentPos = 0;
    result = ""; // sẽ được gán khi tìm thấy

    // Lambda không capture, duyệt cây theo thứ tự inorder
    auto visitor = [](const VectorRecord& record) {
        if (currentPos == targetIndex) {
            // Tìm thấy phần tử ở vị trí targetIndex
            result = record.rawText;
        }
        currentPos++; // tăng vị trí hiện tại dù có tìm thấy hay chưa
        };

    // Bắt đầu duyệt toàn bộ cây AVL theo thứ tự inorder
    vectorStore->inorderTraversal(visitor);

    // Nếu không tìm thấy (lỗi logic, nhưng để an toàn)
    if (result.empty() && count > 0) {
        throw out_of_range("Index is invalid!");
    }

    return result;
}

// 10. getId O(n)
int VectorStore::getId(int index) {
    if (index < 0 || index >= count) {
        throw out_of_range("Index is invalid!");
    }

    // Dùng STATIC thay vì local variables
    static int currentIndex;
    static int targetIndex;
    static int result;

    // Khởi tạo giá trị
    currentIndex = 0;
    targetIndex = index;
    result = -1;

    // Lambda KHÔNG CAPTURE - truy cập static variables
    auto findAtIndex = [](const VectorRecord& record) {
        if (currentIndex == targetIndex) {
            result = record.id;
        }
        currentIndex++;
        };

    vectorStore->inorderTraversal(findAtIndex);
    return result;
}

// 11. removeAt O(n)
bool VectorStore::removeAt(int index) {
    // Xóa vector và metadata tại vị trí index trong cây AVL 
    // Giải phóng bộ nhớ và xóa khỏ cây AVL 
    // Nếu vector là root thì cần tìm root mới (cập nhật lại khoảng cách trung bình -> tìm root mới)
    // Vector đó cũng phải bị xóa khỏi red black tree
    if (index < 0 || index >= count) {
        throw out_of_range("Index is invalid!");
    }
    VectorRecord* recordToRemove = getVector(index);
    if (recordToRemove == nullptr) return false;

    // Lưu những thông tin cần thiết trước khi xóa 
    double distToRemove = recordToRemove->distanceFromReference;
    double normToRemove = recordToRemove->norm;
    bool isRootVector = (rootVector != nullptr
        && rootVector->id == recordToRemove->id);

    // Cập nhật lại khoảng cách trung bình (trước khi xóa)
    if (count > 1) {
        averageDistance = (averageDistance * count - distToRemove) / (count - 1);
    }
    else {
        averageDistance = 0.0;
    }

    // Giải phóng bộ nhớ vector 
    if (recordToRemove->vector != nullptr) {
        delete recordToRemove->vector;
    }

    // Xóa khỏi AVL tree 
    vectorStore->remove(distToRemove);

    // Xóa khỏi RB tree 
    normIndex->remove(normToRemove);

    count--;

    // Nếu mà node xóa đi là root -> cần tìm root mới 
    if (isRootVector && count > 0) {
        findNewRootVector();
    }
    else if (count == 0) {
        rootVector = nullptr;
    }

    return true;
}

void VectorStore::findNewRootVector() {
    if (count == 0) {
        rootVector = nullptr;
        return;
    }

    // Dùng STATIC cho tất cả biến cần dùng trong lambda
    static VectorRecord* closestRecord;
    static double minDiff;
    static bool isFirst;
    static double avgDist;  // ← THÊM: để lưu averageDistance

    // Khởi tạo giá trị
    closestRecord = nullptr;
    minDiff = 0;
    isFirst = true;
    avgDist = averageDistance;  // ← Lưu vào static

    // Lambda KHÔNG CAPTURE - truy cập static variables
    auto findClosest = [](const VectorRecord& record) {
        double diff = abs(record.distanceFromReference - avgDist);  // ← Dùng avgDist

        if (isFirst || diff < minDiff) {
            minDiff = diff;
            closestRecord = const_cast<VectorRecord*>(&record);
            isFirst = false;
        }
        };

    vectorStore->inorderTraversal(findClosest);

    // Cập nhật rootVector
    if (closestRecord != nullptr) {
        *rootVector = *closestRecord;
    }
}

// ==================== QUẢN LÍ REFERENCE VECTOR VÀ HÀM NHÚNG  ====================
// 12. setReferenceVector O(nlogn)
void VectorStore::setReferenceVector(const vector<float>& newReference) {
    if (referenceVector != nullptr) {
        delete referenceVector;
    }

    referenceVector = new vector<float>(newReference);

    if (count == 0) {
        averageDistance = 0.0;
        return;
    }

    // Tính lại khoảng cách từ reference mới đến tất cả vector
    // Dùng STATIC để lambda không capture có thể truy cập
    static double totalDistance;
    static vector<VectorRecord>* allRecordsPtr;
    static vector<float>* refVectorPtr;

    totalDistance = 0.0;
    vector<VectorRecord> allRecords;
    allRecordsPtr = &allRecords;
    refVectorPtr = referenceVector;

    // Lambda KHÔNG CAPTURE
    auto recalculateDistance = [](const VectorRecord& record) {
        VectorRecord updatedRecord = record;

        // Tính khoảng cách mới
        double dist = 0.0;
        if (refVectorPtr != nullptr && record.vector != nullptr) {
            double sum = 0.0;
            for (size_t i = 0; i < refVectorPtr->size(); i++) {
                double diff = (*refVectorPtr)[i] - (*record.vector)[i];
                sum += diff * diff;
            }
            dist = sqrt(sum);
        }

        updatedRecord.distanceFromReference = dist;
        totalDistance += dist;
        allRecordsPtr->push_back(updatedRecord);
        };

    vectorStore->inorderTraversal(recalculateDistance);

    // Tính lại average distance
    averageDistance = totalDistance / count;

    // Tìm root mới (vector gần averageDistance nhất)
    VectorRecord* newRoot = nullptr;
    double minDiff = INFINITY;

    for (auto& record : allRecords) {
        double diff = abs(record.distanceFromReference - averageDistance);
        if (diff < minDiff) {
            minDiff = diff;
            newRoot = &record;
        }
    }

    // Cập nhật rootVector
    if (newRoot != nullptr) {
        if (rootVector == nullptr) {
            rootVector = new VectorRecord(*newRoot);
        }
        else {
            *rootVector = *newRoot;
        }
    }

    // Xây dựng lại cây AVL với khoảng cách mới
    vectorStore->clear();
    for (const auto& record : allRecords) {
        vectorStore->insert(record.distanceFromReference, record);
    }

    // Reset static pointers
    allRecordsPtr = nullptr;
    refVectorPtr = nullptr;
}

// 13. getReferenceVector O(1)
vector <float>* VectorStore::getReferenceVector() const {
    // Trả về con trỏ đến referece vector hiện tại (do người dùng truyền vào)
    return referenceVector;
}

// 14. getRootVector O(1)
VectorRecord* VectorStore::getRootVector() const {
    // Trả về con trỏ đến root vector hiện tại 
    return rootVector;
}

// 15. getAverageDistance O(1)
double VectorStore::getAverageDistance() const {
    return averageDistance;
}

// 16. setEmbeddingFunction O(1)
void VectorStore::setEmbeddingFunction(vector<float>* (*newEmbeddingFunction) (const string&)) {
    this->embeddingFunction = newEmbeddingFunction;
    // Cập nhật lại hàm để ánh xạ;
}

// 17. Duyệt foreach O(n)
// Hàm wrapper static nhận context
void VectorStore::forEach(void (*action)(vector<float>&, int, string&)) {
    // Kiểm tra nếu vectorStore rỗng
    if (vectorStore == nullptr || count == 0) {
        return;
    }

    // Lưu con trỏ action vào biến static để wrapper có thể truy cập
    static void (*currentAction)(vector<float>&, int, string&) = nullptr;
    currentAction = action;

    // Tạo wrapper function không capture (có thể convert thành function pointer)
    auto wrapperAction = [](const VectorRecord& record) {
        // Gọi action với vector, id và rawText từ VectorRecord
        currentAction(*(record.vector), record.id, const_cast<string&>(record.rawText));
        };

    // Convert lambda không capture thành function pointer
    void (*funcPtr)(const VectorRecord&) = wrapperAction;

    // Sử dụng inorderTraversal của AVL Tree
    vectorStore->inorderTraversal(funcPtr);
}

// 18. getAllIdsSortedByDistance O(n)
// Nếu mình có đang định nghĩa một class Vector nào khác thì viết thêm std:: để tránh nhầm lẫn
std::vector<int> VectorStore::getAllIdsSortedByDistance() const {
    // Dùng static để lambda không capture có thể truy cập
    static std::vector<int>* idsPtr;

    std::vector<int> ids;
    idsPtr = &ids;

    // Lambda KHÔNG CAPTURE - truy cập static pointer
    auto collectIds = [](const VectorRecord& record) {
        if (idsPtr != nullptr) {
            idsPtr->push_back(record.id);
        }
        };

    vectorStore->inorderTraversal(collectIds);

    // Reset static pointer
    idsPtr = nullptr;

    return ids;
}

// 19. getAllVectorSortedByDistance O(n)
std::vector<VectorRecord*> VectorStore::getAllVectorsSortedByDistance() const {
    // Dùng static để lambda không capture có thể truy cập
    static std::vector<VectorRecord*>* vectorsPtr;

    std::vector<VectorRecord*> vectors;
    vectorsPtr = &vectors;

    // Lambda KHÔNG CAPTURE - truy cập static pointer
    auto collectVectors = [](const VectorRecord& record) {
        if (vectorsPtr != nullptr) {
            vectorsPtr->push_back(const_cast<VectorRecord*>(&record));
        }
        };

    vectorStore->inorderTraversal(collectVectors);

    // Reset static pointer
    vectorsPtr = nullptr;

    return vectors;
}

// ==================== CÁC ĐỘ ĐO KHOẢNG CÁCH  ====================
// 20. cosineSimilarity O(d)
double VectorStore::cosineSimilarity(const std::vector<float>& v1, const std::vector<float>& v2) {
    if (v1.size() != v2.size()) {
        throw invalid_argument("Vector dimensions do not match");
    }

    double dotProduct = 0.0;
    double norm1 = 0.0;
    double norm2 = 0.0;

    for (size_t i = 0; i < v1.size(); i++) {
        dotProduct += v1[i] * v2[i];
        norm1 += v1[i] * v1[i];
        norm2 += v2[i] * v2[i];
    }

    norm1 = sqrt(norm1);
    norm2 = sqrt(norm2);

    if (norm1 == 0.0 || norm2 == 0.0) return 0.0;

    return dotProduct / (norm1 * norm2);
}


// 21. l1Distance O(d)
double VectorStore::l1Distance(const vector<float>& v1, const vector<float>& v2) {
    // Hàm này để tính trị tuyệt đối 2 vector trừ nhau
    if (v1.size() != v2.size()) {
        throw invalid_argument("Vector dimensions do not match");
    }

    double sum = 0.0;
    for (size_t i = 0; i < v1.size(); i++) {
        sum += abs(v1[i] - v2[i]);
    }

    return sum;
}

// 22. l2Distance O(d)
double VectorStore::l2Distance(const vector<float>& v1, const vector<float>& v2) {
    if (v1.size() != v2.size()) {
        throw invalid_argument("Vector dimensions do not match");
    }

    double sum = 0.0;
    for (size_t i = 0; i < v1.size(); i++) {
        double diff = v1[i] - v2[i];
        sum += diff * diff;
    }

    return sqrt(sum);
}

// ==================== ƯỚC LƯỢNG NGƯỠNG D TỪ K  ====================
// 23. estimateD_Linear 
double VectorStore::estimateD_Linear(const std::vector<float>& query, int k, double averageDistance, const std::vector<float>& reference, double c0_bias, double c1_slope) {
    // Công thức 
    // d = |query - reference|
    // D = |d - averageDistance| + cl.averageDistance.k + c0

    double dr = l2Distance(query, reference);
    double D = abs(dr - averageDistance) + (c1_slope * averageDistance * k + c0_bias);

    return D;
}

// ==================== TÌM KIẾM LÁNG GIỀNG GẦN NHẤT  ====================
// 24. findNearest O(n.d)
int VectorStore::findNearest(const vector<float>& query, string metric) {
    if (count == 0) return -1;

    // Dùng STATIC
    static int nearestId;
    static double bestDistance;
    static bool isFirstRecord;
    static bool isCosine;
    static string currentMetric;
    static const vector<float>* queryPtr;

    nearestId = -1;
    bestDistance = 0.0;
    isFirstRecord = true;
    isCosine = (metric == "cosine");
    currentMetric = metric;
    queryPtr = &query;

    // Lambda KHÔNG CAPTURE - tính toán trực tiếp
    auto findBest = [](const VectorRecord& record) {
        if (record.vector == nullptr || queryPtr == nullptr) return;

        double distance = 0.0;
        size_t size = queryPtr->size();

        if (currentMetric == "cosine") {
            // Tính cosine similarity trực tiếp
            double dot = 0.0, norm1 = 0.0, norm2 = 0.0;
            for (size_t i = 0; i < size; i++) {
                dot += (*queryPtr)[i] * (*record.vector)[i];
                norm1 += (*queryPtr)[i] * (*queryPtr)[i];
                norm2 += (*record.vector)[i] * (*record.vector)[i];
            }
            if (norm1 == 0.0 || norm2 == 0.0) return;
            distance = dot / (sqrt(norm1) * sqrt(norm2));

        }
        else if (currentMetric == "euclidean") {
            // Tính L2 distance trực tiếp
            double sum = 0.0;
            for (size_t i = 0; i < size; i++) {
                double diff = (*queryPtr)[i] - (*record.vector)[i];
                sum += diff * diff;
            }
            distance = sqrt(sum);

        }
        else if (currentMetric == "manhattan") {
            // Tính L1 distance trực tiếp
            double sum = 0.0;
            for (size_t i = 0; i < size; i++) {
                sum += abs((*queryPtr)[i] - (*record.vector)[i]);
            }
            distance = sum;

        }
        else {
            throw invalid_argument("invalid_metric");
        }

        if (isFirstRecord) {
            bestDistance = distance;
            nearestId = record.id;
            isFirstRecord = false;
            return;
        }

        if (isCosine) {
            if (distance > bestDistance) {
                bestDistance = distance;
                nearestId = record.id;
            }
        }
        else {
            if (distance < bestDistance) {
                bestDistance = distance;
                nearestId = record.id;
            }
        }
        };

    vectorStore->inorderTraversal(findBest);
    queryPtr = nullptr;

    return nearestId;
}

// 25. topkNearest O(logn +m.d +mlogk)
int* VectorStore::topKNearest(const vector<float>& query, int k, string metric) {
    // Typedef đúng kiểu
    typedef typename RedBlackTree<double, VectorRecord>::RBTNode RBNode;

    if (k <= 0 || k > count) throw invalid_argument("invalid_k_value");
    if (metric != "cosine" && metric != "euclidean" && metric != "manhattan")
        throw invalid_argument("invalid_metric");

    // ===== BƯỚC 1: Tính chuẩn Euclidean của query =====
    double nq = 0.0;
    for (size_t i = 0; i < query.size(); i++) {
        nq += query[i] * query[i];
    }
    nq = sqrt(nq);

    // ===== BƯỚC 2: Ước lượng bán kính D =====
    double D = estimateD_Linear(query, k, averageDistance, *referenceVector);

    // ===== BƯỚC 3: Lọc bằng red-black tree (normIndex) =====
    double lowerBoundKey = nq - D;
    double upperBoundKey = nq + D;

    vector<VectorRecord*> candidates;

    // Dùng lowerBoundNode - KHÔNG CÓ dấu * ở VectorRecord
    RBNode* startNode = normIndex->lowerBoundNode(lowerBoundKey);

    // Duyệt từ startNode cho đến khi vượt quá upperBound
    RBNode* current = startNode;
    while (current != nullptr && current->key <= upperBoundKey) {
        // current->data là VectorRecord (không phải VectorRecord*)
        // Nên cần lấy địa chỉ &current->data
        if (&current->data != nullptr) {
            candidates.push_back(&current->data);
        }

        // Tìm in-order successor
        if (current->right != nullptr) {
            current = current->right;
            while (current->left != nullptr) {
                current = current->left;
            }
        }
        else {
            RBNode* parent = current->parent;
            while (parent != nullptr && current == parent->right) {
                current = parent;
                parent = parent->parent;
            }
            current = parent;
        }
    }

    int m = candidates.size();
    cout << "Value m: " << m << endl;

    // ===== BƯỚC 4: Tính khoảng cách thật trên ứng viên =====
    vector<pair<double, int>> distanceIds;
    distanceIds.reserve(m);

    for (size_t i = 0; i < candidates.size(); i++) {
        VectorRecord* rec = candidates[i];
        if (!rec || !rec->vector) continue;

        double dist;
        if (metric == "cosine") {
            dist = 1.0 - cosineSimilarity(query, *rec->vector);
        }
        else if (metric == "euclidean") {
            dist = l2Distance(query, *rec->vector);
        }
        else {
            dist = l1Distance(query, *rec->vector);
        }

        distanceIds.push_back(make_pair(dist, rec->id));
    }

    // ===== BƯỚC 5: Chọn top-k và sắp xếp =====
    int actualK = (k < (int)distanceIds.size()) ? k : (int)distanceIds.size();

    // Tạo heap với k phần tử đầu
    vector<pair<double, int>> topK;
    topK.reserve(actualK);

    for (int i = 0; i < actualK && i < (int)distanceIds.size(); i++) {
        topK.push_back(distanceIds[i]);
    }

    // Build max-heap với k phần tử
    for (int i = actualK / 2 - 1; i >= 0; i--) {
        heapifyDown(topK, i, actualK);
    }

    // Xử lý phần còn lại: nếu phần tử nhỏ hơn max của heap, thay thế
    for (int i = actualK; i < (int)distanceIds.size(); i++) {
        if (distanceIds[i].first < topK[0].first) {
            topK[0] = distanceIds[i];
            heapifyDown(topK, 0, actualK);
        }
    }

    // Sắp xếp k phần tử bằng heapSort
    heapSort(topK);

    // Trả về mảng kết quả
    int* result = new int[actualK];
    for (int i = 0; i < actualK; i++) {
        result[i] = topK[i].second;
    }

    return result;
}
// ==================== HEAP OPERATIONS ====================

// Push vào max-heap
void VectorStore::pushHeap(vector<pair<double, int>>& heap, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap[index].first <= heap[parent].first) break;

        swap(heap[index], heap[parent]);
        index = parent;
    }
}

// Heapify down cho max-heap
void VectorStore::heapifyDown(vector<pair<double, int>>& heap, int index, int size) {
    while (true) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size && heap[left].first > heap[largest].first) {
            largest = left;
        }
        if (right < size && heap[right].first > heap[largest].first) {
            largest = right;
        }

        if (largest == index) break;

        swap(heap[index], heap[largest]);
        index = largest;
    }
}

// Heap sort để sắp xếp k phần tử
void VectorStore::heapSort(vector<pair<double, int>>& arr) {
    int n = arr.size();

    // Build max heap
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapifyDown(arr, i, n);
    }

    // Extract elements
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapifyDown(arr, 0, i);
    }
}

// ==================== TÌM KIẾM LÁNG GIỀNG GẦN NHẤT  ====================
// 26. rangeQueryFromRoot O(k) với k là số vector trong phạm vi
int* VectorStore::rangeQueryFromRoot(double minDist, double maxDist) const {
    if (count == 0 || vectorStore == nullptr || rootVector == nullptr) {
        return nullptr;  // ← Trả về nullptr khi rỗng
    }

    // Dùng STATIC để lambda không capture có thể truy cập
    static vector<int>* resultIdsPtr;
    static double staticMinDist;
    static double staticMaxDist;

    vector<int> resultIds;
    resultIdsPtr = &resultIds;
    staticMinDist = minDist;
    staticMaxDist = maxDist;

    // Lambda KHÔNG CAPTURE - truy cập static variables
    auto collectInRange = [](const VectorRecord& record) {
        if (record.distanceFromReference >= staticMinDist &&
            record.distanceFromReference <= staticMaxDist) {
            resultIdsPtr->push_back(record.id);
        }
        };

    vectorStore->inorderTraversal(collectInRange);

    // Reset static pointer
    resultIdsPtr = nullptr;

    // Tạo mảng động để trả về
    // Format: result[0] = size, result[1..size] = ids
    int size = resultIds.size();
    int* result = new int[size + 1];
    result[0] = size;

    for (int i = 0; i < size; i++) {
        result[i + 1] = resultIds[i];
    }

    return result;
}

// 27. rangeQuery O(n.d)
int* VectorStore::rangeQuery(const vector<float>& query, double radius, string metric) const {
    if (metric != "cosine" && metric != "euclidean" && metric != "manhattan") {
        throw invalid_argument("invalid_metric");
    }

    if (count == 0 || vectorStore == nullptr) {
        return nullptr;
    }
    static const vector<float>* q_ptr = nullptr;
    static double r_radius = 0.0;
    static string r_metric;
    static vector<int> result_ids;

    // Reset trước khi dùng
    result_ids.clear();
    q_ptr = &query;
    r_radius = radius;
    r_metric = metric;

    // Hàm tính distance INLINE – KHÔNG gọi member function → hợp lệ 100%
    auto collect = [](const VectorRecord& rec) {
        if (!rec.vector || !q_ptr) return;

        double dist = 0.0;
        const vector<float>& a = *q_ptr;
        const vector<float>& b = *rec.vector;
        size_t d = a.size();

        if (r_metric == "cosine") {
            double dot = 0.0, norm_a = 0.0, norm_b = 0.0;
            for (size_t i = 0; i < d; ++i) {
                dot += a[i] * b[i];
                norm_a += a[i] * a[i];
                norm_b += b[i] * b[i];
            }
            double sim = dot / (sqrt(norm_a) * sqrt(norm_b) + 1e-9);
            dist = 1.0 - sim;
        }
        else if (r_metric == "euclidean") {
            double sum = 0.0;
            for (size_t i = 0; i < d; ++i) {
                double diff = a[i] - b[i];
                sum += diff * diff;
            }
            dist = sqrt(sum);
        }
        else { // manhattan
            double sum = 0.0;
            for (size_t i = 0; i < d; ++i) {
                dist += fabs(a[i] - b[i]);
            }
        }

        if (dist <= r_radius) {
            result_ids.push_back(rec.id);
        }
        };

    vectorStore->inorderTraversal(collect);

    // Tạo kết quả
    int n = result_ids.size();
    int* result = new int[n + 1];
    result[0] = n;
    for (int i = 0; i < n; ++i) {
        result[i + 1] = result_ids[i];
    }

    // Reset pointer để an toàn
    q_ptr = nullptr;

    return result;
}

// 28. boundingBoxQuery O(n)
int* VectorStore::boundingBoxQuery(const vector<float>& minBound, const vector<float>& maxBound) const {
    // Tìm tất cả các vector trên cây AVL nằm trong hộp giới hạn được định nghĩa bởi 2 điểm min và max 

    if (minBound.size() != maxBound.size()) {
        throw invalid_argument("Bounds dimensions do not match");
    }
    if (minBound.size() != dimension) {
        throw invalid_argument("Bounds dimensions do not match vector dimension");
    }

    if (count == 0 || vectorStore == nullptr) {
        return nullptr;
    }

    // Dùng STATIC để lambda không capture có thể truy cập
    static vector<int>* resultIdsPtr;
    static const vector<float>* minBoundPtr;
    static const vector<float>* maxBoundPtr;
    static size_t staticDimension;

    vector<int> resultIds;
    resultIdsPtr = &resultIds;
    minBoundPtr = &minBound;
    maxBoundPtr = &maxBound;
    staticDimension = dimension;

    // Lambda KHÔNG CAPTURE - truy cập static variables
    auto checkInBox = [](const VectorRecord& record) {
        if (record.vector == nullptr) return;

        bool inBox = true;

        // Kiểm tra từng chiều: minBound[i] <= vector[i] <= maxBound[i]
        for (size_t i = 0; i < staticDimension; i++) {
            if ((*record.vector)[i] < (*minBoundPtr)[i] ||
                (*record.vector)[i] > (*maxBoundPtr)[i]) {
                inBox = false;
                break;
            }
        }

        if (inBox) {
            resultIdsPtr->push_back(record.id);
        }
        };

    vectorStore->inorderTraversal(checkInBox);

    // Reset static pointers
    resultIdsPtr = nullptr;
    minBoundPtr = nullptr;
    maxBoundPtr = nullptr;

    // Tạo mảng động
    int size = resultIds.size();
    int* result = new int[size + 1];
    result[0] = size;

    for (int i = 0; i < size; i++) {
        result[i + 1] = resultIds[i];
    }

    return result;
}

// 29. getMaxDistance O(n)
double VectorStore::getMaxDistance() const {
    if (count == 0) {
        return 0.0;
    }

    // Lấy root node
    auto rootNode = vectorStore->getRoot();

    if (rootNode == nullptr) {
        return 0.0;
    }

    // Gọi trực tiếp findMax (được phép vì friend class)
    auto maxNode = vectorStore->findMax(rootNode);

    if (maxNode == nullptr) {
        return 0.0;
    }

    return maxNode->data.distanceFromReference;
}

// 30. getMinDistance O(log n).
double VectorStore::getMinDistance() const {
    if (count == 0) {
        return 0.0;
    }

    // Lấy root node
    auto rootNode = vectorStore->getRoot();

    if (rootNode == nullptr) {
        return 0.0;
    }

    auto minNode = vectorStore->findMin(rootNode);

    if (minNode == nullptr) {
        return 0.0;
    }

    return minNode->data.distanceFromReference;
}

// 31. computeCentroid: O(m × d) với m là số vector, d là chiều.
VectorRecord VectorStore::computeCentroid(const std::vector<VectorRecord*>& records) const {
    // Tính centroid (tâm) của tập các vector theo công thức trung bình từng chiều.
    if (records.empty()) {
        throw invalid_argument("Cannot compute centroid of empty record set");
    }

    // Khởi tạo vector tổng với tất cả phần tử = 0
    vector<float>* centroidVector = new vector<float>(dimension, 0.0f);

    // Bước 1: Cộng tất cả các vector
    for (const auto* record : records) {
        for (int i = 0; i < dimension; i++) {
            (*centroidVector)[i] += (*record->vector)[i];
        }
    }

    // Bước 2: Chia cho số lượng để lấy trung bình
    int m = records.size();
    for (int i = 0; i < dimension; i++) {
        (*centroidVector)[i] /= m;
    }

    // Bước 3: Tạo VectorRecord cho centroid
    VectorRecord centroid;
    centroid.id = -1; // ID đặc biệt cho centroid (không có trong store)
    centroid.rawText = "Centroid";
    centroid.rawLength = 8;
    centroid.vector = centroidVector;
    centroid.distanceFromReference = euclideanDistance(referenceVector, centroidVector);
    centroid.norm = euclideanNorm(centroidVector);

    return centroid;
}


// 32. findVectorNearestToDistance O(n)
VectorRecord* VectorStore::findVectorNearestToDistance(double targetDistance) const {
    // Tìm vector trong store có khoảng cách từ reference vector gần nhất với giá trị mục tiêu targetDistance.

    if (count == 0) {
        return nullptr;
    }

    // Dùng STATIC để lambda không capture có thể truy cập
    static VectorRecord* closestRecord;
    static double minDiff;
    static double staticTargetDistance;

    closestRecord = nullptr;
    minDiff = numeric_limits<double>::max();
    staticTargetDistance = targetDistance;

    // Lambda KHÔNG CAPTURE - truy cập static variables
    auto findClosest = [](const VectorRecord& record) {
        double diff = abs(record.distanceFromReference - staticTargetDistance);
        if (diff < minDiff) {
            minDiff = diff;
            closestRecord = const_cast<VectorRecord*>(&record);
        }
        };

    vectorStore->inorderTraversal(findClosest);

    return closestRecord;
}



// Explicit template instantiation for the type used by VectorStore
template class AVLTree<double, VectorRecord>;
template class AVLTree<double, double>;
template class AVLTree<int, double>;
template class AVLTree<int, int>;
template class AVLTree<double, string>;
template class AVLTree<int, string>;

template class RedBlackTree<double, VectorRecord>;
template class RedBlackTree<double, double>;
template class RedBlackTree<int, double>;
template class RedBlackTree<int, int>;
template class RedBlackTree<double, string>;
template class RedBlackTree<int, string>;


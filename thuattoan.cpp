#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>
#include <ctime>
#include <functional>
#include <fstream>
#include <queue>
#include <stack>

using namespace std;

unsigned long long  _global_compare_count=0;
enum Color { RED, BLACK };

struct Node{
    int key;
    Node *left;
    Node *right;
    // thuộc tính của AVL
    int height;
    //thuộc tính của RB
     Color color;

     Node (int val){
        key=val;
        left=nullptr;
        right=nullptr;
        height=1;
        color=RED;
     }
};


//tính chiều cao cây
int getTreeHeight(Node *root) {
    if (root == nullptr) return 0;
    return root->height; // Dùng thuộc tính height của nút AVL để tránh O(N) gây tràn bộ đệm
}

//sinh mang ngẫu nhiên (không trùng)
vector <int> randomData(int n){
    vector<int>data(n);
    for (int i = 0; i <n; i++){
       data[i]=i+1;
    }
        random_device rd;
        mt19937 g(rd());
        shuffle(data.begin(), data.end(), g);
    return data;
}

//sinh mảng đã sắp xếp (xấu nhất của BST)
vector<int> sortData(int n){
    vector<int> data (n);
    for (int i = 0; i < n; i++){
        data[i]=i+1;
    }
    return data;
}

//do thgian
//C1
/*double measureExecutionTime(const function<void()>& func){
    auto start = chrono::high_resolution_clock::now();
    func();
    auto end = chrono::high_resolution_clock::now();
    return chrono::duration<double, milli>(end - start).count();
}*/

//C2
double measureExecutionTime(const function<void()>& func){
    auto start=chrono::high_resolution_clock::now();//ghi thgian bắt đầu
    func();
    auto end=chrono::high_resolution_clock::now();//ghi thgian kết thúc
    return chrono::duration<double,milli>(end-start).count();
}

//bst

void addNode(Node*& root, const int x) {
    if (root == nullptr) {
        root = new Node(x);
        return;
    }
    
    Node* current = root;
    Node* parent = nullptr;
    
    while (current != nullptr) {
        parent = current;
        _global_compare_count++;
        if (x < current->key) {
            current = current->left;
        } else if (x > current->key) {
            _global_compare_count++;
            current = current->right;
        } else {
            _global_compare_count++;
            return; // Khóa bị trùng
        }
    }
    
    // Nối nút mới vào nút cha parent
    if (x < parent->key) {
        parent->left = new Node(x);
    } else {
        parent->right = new Node(x);
    }
}


Node* searchNode(Node* root, const int x)
{
    Node* q = root;
    while (q != nullptr) {
        _global_compare_count++;
        if (q->key == x) return q;
        _global_compare_count++;
        q = (x < q->key) ? q->left : q->right;
    }
    return nullptr;
}


void deleteNode(Node*& root, const int x)
{
    if (root == nullptr)
        return;
    _global_compare_count++;

    if (x < root->key)
        deleteNode(root->left, x);
    else if (x > root->key){
    _global_compare_count++;
        deleteNode(root->right, x);
    } 

    else{
        if (root->left == nullptr)
        {
            Node* temp = root;
            root = root->right;
            delete temp;
        }
        else if (root->right == nullptr)
        {
            Node* temp = root;
            root = root->left;
            delete temp;
        }
        else
        {
            Node* temp = root->right;

            while (temp->left != nullptr)
                temp = temp->left;

            root->key = temp->key;
            deleteNode(root->right, temp->key);
        }
    }
}
void LNR(Node* root)
{
    if (root != nullptr){
        LNR(root->left);
        cout << root->key << " ";
        LNR(root->right);
    }
}

void NLR(Node* root) {
    if (root != nullptr) {
        cout << root->key << " ";
        NLR(root->left);
        NLR(root->right);
    }
}

void LRN(Node* root) {
    if (root != nullptr) {
        LRN(root->left);
        LRN(root->right);
        cout << root->key << " ";
    }
}

void levelOrder(Node* root) {
    if (root == nullptr) return;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();
        cout << curr->key << " ";
        if (curr->left != nullptr) q.push(curr->left);
        if (curr->right != nullptr) q.push(curr->right);
    }
}

//avl 
int height(Node* n) {
     return n ? n->height : 0; 
     }

void updateHeight(Node* n) {
    if (n) n->height = 1 + max(height(n->left), height(n->right));
}

// Hệ số cân bằng = h(left) - h(right)
int balanceFactor(Node* n) {
     return n ? height(n->left) - height(n->right) : 0; 
     }

// Tìm kiếm nút trên cây AVL
Node* searchAVL(Node* root, int key) {
    Node* curr = root;
    while (curr != nullptr) {
        _global_compare_count++;
        if (key == curr->key)
            return curr;
        _global_compare_count++;
        curr = (key < curr->key) ? curr->left : curr->right;
    }
    return nullptr;
}

// Xoay phải
Node* rotateRight(Node* y) {
    Node* x  = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left  = T2;
    updateHeight(y);         // cập nhật y trước vì y giờ là con của x
    updateHeight(x);
    return x;                // x là gốc mới
}

// Xoay trái
Node* rotateLeft(Node* x) {
    Node* y  = x->right;
    Node* T2 = y->left;
    y->left  = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

// Cân bằng lại một nút sau khi thêm/xóa (dùng chung cho cả insert và remove)
Node* rebalance(Node* n) {
    updateHeight(n);
    int bf = balanceFactor(n);

    if (bf > 1) {                                   // lệch trái
        if (balanceFactor(n->left) < 0)             // Trường hợp LR
            n->left = rotateLeft(n->left);
        return rotateRight(n);                      // Trường hợp LL (hoặc bước 2 của LR)
    }
    if (bf < -1) {                                  // lệch phải
        if (balanceFactor(n->right) > 0)            // Trường hợp RL
            n->right = rotateRight(n->right);
        return rotateLeft(n);                       // Trường hợp RR (hoặc bước 2 của RL)
    }
    return n;                                       // đã cân bằng
}

// Thêm nút
Node* insert(Node* root, int key) {
    if (!root) return new Node(key);             // 1. Chèn như BST thường

    _global_compare_count++;
    if (key < root->key){
        root->left  = insert(root->left, key);
    }      
    else if (key > root->key){
        _global_compare_count++;
        root->right = insert(root->right, key);
    } 
    else {
        _global_compare_count++;
             return root;    // không chèn khóa trùng
    }                                
    return rebalance(root);                         // 2. Cân bằng lại trên đường quay về
}

// Xóa nút
Node* minNode(Node* n) {
    while (n->left) n = n->left;
    return n;
}

Node* remove(Node* root, int key) {
    if (!root) return nullptr;                      // không tìm thấy

    _global_compare_count++;
    if (key < root->key) {
        root->left = remove(root->left, key);
    }    
    else if (key > root->key){
        _global_compare_count++;
         root->right = remove(root->right, key);
    }
    else {
        // Nút có 0 hoặc 1 con
        if (!root->left || !root->right) {
            Node* child = root->left ? root->left : root->right;
            delete root;
            return child;                           // có thể là nullptr
        }
        // Nút có 2 con: thay bằng nút kế tiếp (nhỏ nhất bên phải)
        Node* succ = minNode(root->right);
        root->key = succ->key;
        root->right = remove(root->right, succ->key);
    }
    return rebalance(root);                         // cân bằng lại
}

//  Duyệt & giải phóng 
void inorder(Node* root) {
    if (!root){
        return;
    } 
    inorder(root->left);
    cout << root->key << "(bf=" << balanceFactor(root) << ") ";
    inorder(root->right);
}

void destroy(Node* root) {
    if (!root) return;
    
    stack<Node*> s;
    s.push(root);
    
    while (!s.empty()) {
        Node* curr = s.top();
        s.pop();
        
        if (curr->left) s.push(curr->left);
        if (curr->right) s.push(curr->right);
        
        delete curr;
    }
}

//red-black 
struct RBNode {
    int key;
    Color color;
    RBNode *left, *right, *parent;
};

class RedBlackTree {
private:
    RBNode* root;
    RBNode* NIL;

    RBNode* newNode(int key) {
        return new RBNode{key, RED, NIL, NIL, nullptr};
    }

    void rotateLeft(RBNode* x) {
        RBNode* y = x->right;
        x->right = y->left;
        if (y->left != NIL) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nullptr) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    void rotateRight(RBNode* y) {
        RBNode* x = y->left;
        y->left = x->right;
        if (x->right != NIL) x->right->parent = y;
        x->parent = y->parent;
        if (y->parent == nullptr) root = x;
        else if (y == y->parent->right) y->parent->right = x;
        else y->parent->left = x;
        x->right = y;
        y->parent = x;
    }

    void insertFixup(RBNode* z) {
        while (z->parent && z->parent->color == RED) {
            RBNode* gp = z->parent->parent;
            if (z->parent == gp->left) {
                RBNode* uncle = gp->right;
                if (uncle->color == RED) {
                    z->parent->color = BLACK;
                    uncle->color = BLACK;
                    gp->color = RED;
                    z = gp;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        rotateLeft(z);
                    }
                    z->parent->color = BLACK;
                    gp->color = RED;
                    rotateRight(gp);
                }
            } else {
                RBNode* uncle = gp->left;
                if (uncle->color == RED) {
                    z->parent->color = BLACK;
                    uncle->color = BLACK;
                    gp->color = RED;
                    z = gp;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rotateRight(z);
                    }
                    z->parent->color = BLACK;
                    gp->color = RED;
                    rotateLeft(gp);
                }
            }
        }
        root->color = BLACK;
    }

    void transplant(RBNode* u, RBNode* v) {
        if (u->parent == nullptr) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        v->parent = u->parent;   // CLRS: luon gan, ke ca NIL (deleteFixup can x->parent)
    }

    RBNode* minimum(RBNode* node) {
        while (node->left != NIL) node = node->left;
        return node;
    }

    void deleteFixup(RBNode* x) {
        while (x != root && x->color == BLACK) {
            if (x == x->parent->left) {
                RBNode* w = x->parent->right;
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rotateLeft(x->parent);
                    w = x->parent->right;
                }
                if (w->left->color == BLACK && w->right->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->right->color == BLACK) {
                        w->left->color = BLACK;
                        w->color = RED;
                        rotateRight(w);
                        w = x->parent->right;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->right->color = BLACK;
                    rotateLeft(x->parent);
                    x = root;
                }
            } else {
                RBNode* w = x->parent->left;
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rotateRight(x->parent);
                    w = x->parent->left;
                }
                if (w->right->color == BLACK && w->left->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->left->color == BLACK) {
                        w->right->color = BLACK;
                        w->color = RED;
                        rotateLeft(w);
                        w = x->parent->left;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->left->color = BLACK;
                    rotateRight(x->parent);
                    x = root;
                }
            }
        }
        x->color = BLACK;
    }

    void inorderHelper(RBNode* n) {
        if (n == NIL) return;
        inorderHelper(n->left);
        cout << n->key << "(" << (n->color == RED ? "R" : "B") << ") ";
        inorderHelper(n->right);
    }

    void destroy(RBNode* n) {
        if (n == NIL || n == nullptr) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    // tinh chieu cao bang vong lap va stack
    int calcHeight(RBNode* n) {
        int h = 0;
        stack<pair<RBNode*, int>> s;
        if (n != NIL) s.push({n, 1});
        while (!s.empty()) {
            auto [c, d] = s.top(); s.pop();
            h = max(h, d);
            if (c->left != NIL)  s.push({c->left, d + 1});
            if (c->right != NIL) s.push({c->right, d + 1});
        }
        return h;
    }

    void preorderHelper(RBNode* n) {
        if (n == NIL) return;
        cout << n->key << " ";
        preorderHelper(n->left);
        preorderHelper(n->right);
    }

    void postorderHelper(RBNode* n) {
        if (n == NIL) return;
        postorderHelper(n->left);
        postorderHelper(n->right);
        cout << n->key << " ";
    }

public:
    RedBlackTree() {
        NIL = new RBNode{0, BLACK, nullptr, nullptr, nullptr};
        root = NIL;
    }
    ~RedBlackTree() { destroy(root); delete NIL; }

    void insert(int key) {
        RBNode* y = nullptr;
        RBNode* x = root;
        while (x != NIL) {
            y = x;
            _global_compare_count++;
            if (key < x->key) x = x->left;
            else if (key > x->key) {
                _global_compare_count++;
                x = x->right;
            } else {
                _global_compare_count++;
                return;
            }
        }
        RBNode* z = newNode(key);
        z->parent = y;
        if (y == nullptr) root = z;
        else if (key < y->key) y->left = z;
        else y->right = z;

        insertFixup(z);
    }

    RBNode* search(int key) {
        RBNode* curr = root;
        while (curr != NIL) {
            _global_compare_count++;
            if (key == curr->key) return curr;
            _global_compare_count++;
            curr = (key < curr->key) ? curr->left : curr->right;
        }
        return nullptr;
    }

    void remove(int key) {
        RBNode* z = root;
        while (z != NIL) {
            _global_compare_count++;
            if (key == z->key) break;
            _global_compare_count++;
            z = (key < z->key) ? z->left : z->right;
        }
        if (z == NIL) return; // Không tìm thấy khóa cần xóa

        RBNode* y = z;
        RBNode* x;
        Color originalColor = y->color;

        if (z->left == NIL) {
            x = z->right;
            transplant(z, z->right);
        } else if (z->right == NIL) {
            x = z->left;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            originalColor = y->color;
            x = y->right;
            if (y->parent == z) {
                x->parent = y;           // CLRS: luon gan, ke ca khi x la NIL
            } else {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }
        delete z;
        if (originalColor == BLACK)
            deleteFixup(x);
    }

    void inorder() {
        inorderHelper(root);
    }

    void preorder() { preorderHelper(root); }
    void postorder() { postorderHelper(root); }
    void levelOrder() {
        if (root == NIL) return;
        queue<RBNode*> q;
        q.push(root);
        while (!q.empty()) {
            RBNode* c = q.front(); q.pop();
            cout << c->key << " ";
            if (c->left != NIL)  q.push(c->left);
            if (c->right != NIL) q.push(c->right);
        }
    }

    int getHeight() { return calcHeight(root); }
};
//
// Chieu cao BST bang vong lap va stack - khong tran stack voi cay suy bien
int calcHeightIterative(Node* root) {
    int h = 0;
    stack<pair<Node*, int>> s;
    if (root) s.push({root, 1});
    while (!s.empty()) {
        auto [c, d] = s.top(); s.pop();
        h = max(h, d);
        if (c->left)  s.push({c->left, d + 1});
        if (c->right) s.push({c->right, d + 1});
    }
    return h;
}

//xuất kết quả đo
void outputResult(const string& fileName, const vector<string>& logs) {
    ofstream file(fileName);
    file << "N,BST_Time_ms,BST_Compare,BST_Height,AVL_Time_ms,AVL_Compare,AVL_Height,RB_Time_ms,RB_Compare,RB_Height\n";
    for (const string& line : logs) {
        file << line << "\n";
    }
    file.close();
    cout << "Xuat file " << fileName << " thanh cong!\n";
}

// Hàm đọc dữ liệu từ file test
vector<int> readDataFromFile(const string& filepath) {
    ifstream in(filepath);
    if (!in.is_open()) {
        cout << "LOI: Khong mo duoc file " << filepath << "\n";
        exit(1);
    }
    int n;
    in >> n;
    vector<int> data(n);
    for (int i = 0; i < n; ++i) {
        in >> data[i];
    }
    in.close();
    return data;
}

int main() {
    // --- KIEM THU NHANH CAC THAO TAC CO BAN (CO THE BAT/TAT) ---
    {
        int sampleKeys[] = {50, 30, 70, 20, 40, 60, 80};

        // 1. BST: Insert, 4 phep duyet, Search, Delete
        Node* sampleBST = nullptr;
        for (int k : sampleKeys) addNode(sampleBST, k);
        cout << "=== 1. KIEM THU BST ===\n";
        cout << "Pre-order (NLR):   "; NLR(sampleBST); cout << "\n";
        cout << "In-order (LNR):    "; LNR(sampleBST); cout << "\n";
        cout << "Post-order (LRN):  "; LRN(sampleBST); cout << "\n";
        cout << "Level-order:       "; levelOrder(sampleBST); cout << "\n";
        cout << "Search(40): " << (searchNode(sampleBST, 40) ? "Tim thay" : "Khong thay")
             << " | Search(99): " << (searchNode(sampleBST, 99) ? "Tim thay" : "Khong thay") << "\n";
        deleteNode(sampleBST, 20); // xoa nut la
        deleteNode(sampleBST, 50); // xoa nut 2 con
        cout << "In-order sau khi xoa 20, 50: "; LNR(sampleBST); cout << "\n\n";
        destroy(sampleBST);

        // 2. AVL: Insert, In-order (kem BF), Search, Remove
        Node* sampleAVL = nullptr;
        for (int k : sampleKeys) sampleAVL = insert(sampleAVL, k);
        cout << "=== 2. KIEM THU AVL ===\n";
        cout << "In-order (kem BF): "; inorder(sampleAVL); cout << "\n";
        cout << "SearchAVL(60): " << (searchAVL(sampleAVL, 60) ? "Tim thay" : "Khong thay")
             << " | SearchAVL(99): " << (searchAVL(sampleAVL, 99) ? "Tim thay" : "Khong thay") << "\n";
        sampleAVL = remove(sampleAVL, 30);
        sampleAVL = remove(sampleAVL, 50);
        cout << "Sau khi xoa 30, 50: "; inorder(sampleAVL); cout << "\n\n";
        destroy(sampleAVL);

        // 3. Red-Black Tree: Insert, In-order (kem mau), Search, Remove
        RedBlackTree sampleRB;
        for (int k : sampleKeys) sampleRB.insert(k);
        cout << "=== 3. KIEM THU RED-BLACK TREE ===\n";
        cout << "Pre-order:   "; sampleRB.preorder(); cout << "\n";
        cout << "Post-order:  "; sampleRB.postorder(); cout << "\n";
        cout << "Level-order: "; sampleRB.levelOrder(); cout << "\n";
        cout << "In-order (kem mau): "; sampleRB.inorder(); cout << "\n";
        cout << "Search(60): " << (sampleRB.search(60) ? "Tim thay" : "Khong thay")
             << " | Search(99): " << (sampleRB.search(99) ? "Tim thay" : "Khong thay") << "\n";
        sampleRB.remove(30);
        sampleRB.remove(50);
        cout << "Sau khi xoa 30, 50: "; sampleRB.inorder(); cout << "\n\n";
    }
    //---------------------------------------------------------------------
    vector<int> test_sizes = {100, 1000, 5000, 10000, 50000, 100000, 500000, 1000000};
    int num_random_tests = 5;

    // 1. CHAY THUC NGHIEM DU LIEU DA SAP XEP (SORTED)
    vector<string> sorted_logs;
    cout << "======== 1. DANG CHAY TEST DU LIEU SORTED ========\n";

    for (int n : test_sizes) {
        string filepath = "sorted_N" + to_string(n) + ".txt";
        vector<int> sortedData = readDataFromFile(filepath);
        cout << "[Sorted - N = " << n << "]\n";

        string row = to_string(n) + ",";

        // BST (Gioi han N <= 100,000 do suy bien O(N^2))
        if (n <= 100000) {
            Node* rootBST = nullptr;
            _global_compare_count = 0;
            double timeBST = measureExecutionTime([&]() {
                for (int val : sortedData) addNode(rootBST, val);
            });
            row += to_string(timeBST) + "," + to_string(_global_compare_count) + "," + to_string(calcHeightIterative(rootBST)) + ",";
            destroy(rootBST);
        } else {
            row += "N/A,N/A,N/A,";
        }

        // AVL
        Node* rootAVL = nullptr;
        _global_compare_count = 0;
        double timeAVL = measureExecutionTime([&]() {
            for (int val : sortedData) rootAVL = insert(rootAVL, val);
        });
        row += to_string(timeAVL) + "," + to_string(_global_compare_count) + "," + to_string(getTreeHeight(rootAVL)) + ",";
        destroy(rootAVL);

        // Red-Black Tree
        RedBlackTree rbTree;
        _global_compare_count = 0;
        double timeRB = measureExecutionTime([&]() {
            for (int val : sortedData) rbTree.insert(val);
        });
        row += to_string(timeRB) + "," + to_string(_global_compare_count) + "," + to_string(rbTree.getHeight());

        sorted_logs.push_back(row);
    }
    outputResult("result_sorted.csv", sorted_logs);

    // 2. CHAY THUC NGHIEM DU LIEU NGAU NHIEN (RANDOM - 5 LAN)
    vector<string> random_logs;
    cout << "\n======== 2. DANG CHAY TEST DU LIEU RANDOM ========\n";

    for (int n : test_sizes) {
        double sumTimeBST = 0, sumTimeAVL = 0, sumTimeRB = 0;
        unsigned long long sumCompBST = 0, sumCompAVL = 0, sumCompRB = 0;
        long long sumHeightBST = 0, sumHeightAVL = 0, sumHeightRB = 0;

        for (int t = 1; t <= num_random_tests; ++t) {
            string filepath = "random_N" + to_string(n) + "_test" + to_string(t) + ".txt";
            vector<int> randData = readDataFromFile(filepath);

            // BST
            Node* rootBST = nullptr;
            _global_compare_count = 0;
            sumTimeBST += measureExecutionTime([&]() {
                for (int val : randData) addNode(rootBST, val);
            });
            sumCompBST += _global_compare_count;
            sumHeightBST += calcHeightIterative(rootBST);
            destroy(rootBST);

            // AVL
            Node* rootAVL = nullptr;
            _global_compare_count = 0;
            sumTimeAVL += measureExecutionTime([&]() {
                for (int val : randData) rootAVL = insert(rootAVL, val);
            });
            sumCompAVL += _global_compare_count;
            sumHeightAVL += getTreeHeight(rootAVL);
            destroy(rootAVL);

            // Red-Black Tree
            RedBlackTree rbTree;
            _global_compare_count = 0;
            sumTimeRB += measureExecutionTime([&]() {
                for (int val : randData) rbTree.insert(val);
            });
            sumCompRB += _global_compare_count;
            sumHeightRB += rbTree.getHeight();
        }

        cout << "[Random Avg - N = " << n << "] Xong 5 bo test.\n";
        string row = to_string(n) + ","
            + to_string(sumTimeBST / num_random_tests) + "," + to_string((double)sumCompBST / num_random_tests) + "," + to_string((double)sumHeightBST / num_random_tests) + ","
            + to_string(sumTimeAVL / num_random_tests) + "," + to_string((double)sumCompAVL / num_random_tests) + "," + to_string((double)sumHeightAVL / num_random_tests) + ","
            + to_string(sumTimeRB / num_random_tests) + "," + to_string((double)sumCompRB / num_random_tests) + "," + to_string((double)sumHeightRB / num_random_tests);

        random_logs.push_back(row);
    }
    outputResult("result_random.csv", random_logs);

    cout << "\nHOAN TAT TOAN BO THUC NGHIEM!\n";
    return 0;
}
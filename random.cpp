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


//tính chiều cao cây AVL (dùng thuộc tính height)
int getTreeHeight(Node *root) {
    if (root == nullptr) return 0;
    return root->height;
}

//tính chiều cao cây BST
int calcBSTHeight(Node* root) {
    if (root == nullptr) return 0;
    return 1 + max(calcBSTHeight(root->left), calcBSTHeight(root->right));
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
    _global_compare_count++;
    if (root == nullptr || root->key == x)
        return root;

    _global_compare_count++;
    if (root->key > x)
        return searchNode(root->left, x);
    else
        return searchNode(root->right, x);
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
        if (v != NIL) v->parent = u->parent;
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

    int calcHeight(RBNode* n) {
        if (n == NIL) return 0;
        return 1 + max(calcHeight(n->left), calcHeight(n->right));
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
                if (x != NIL) x->parent = y;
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
        if (originalColor == BLACK && x != NIL)
            deleteFixup(x);
    }

    void inorder() {
        inorderHelper(root);
    }

    int getHeight() { return calcHeight(root); }
};

//xuất kết quả đo
void outputResult(const string & fileName, vector<string>&logs){
    ofstream file;
    file.open(fileName);

    file<<"TreeType,DataType,N,Time_ms,CompareCount,Height\n"; //tên tiêu đề
    
    for(size_t i=0; i<logs.size();i++){
        file<<logs[i]<<endl;
    }

    file.close();
    cout<<"Xuat file thanh cong";
}
// Hàm đọc dữ liệu từ file test trong thư mục tests/
vector<int> readDataFromFile(const string& filepath) {
    ifstream in(filepath);
    if (!in.is_open()) {
        cout << "LOI: Khong mo duoc file " << filepath << " (Kiem tra lai thu muc tests/)\n";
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
    vector<int> test_sizes = {100, 1000, 5000, 10000, 50000, 100000, 500000, 1000000};
    int num_random_tests = 5;
    vector<string> csv_logs;

    cout << "======== KET QUA TEST RANDOM (TRUNG BINH 5 LAN) ========\n";

    for (int n : test_sizes) {
        double sumTimeBST = 0, sumTimeAVL = 0, sumTimeRB = 0;
        unsigned long long sumCompBST = 0, sumCompAVL = 0, sumCompRB = 0;
        long long sumHeightBST = 0, sumHeightAVL = 0, sumHeightRB = 0;

        for (int t = 1; t <= num_random_tests; ++t) {
            string filepath = "random_N" + to_string(n) + "_test" + to_string(t) + ".txt";
            vector<int> randData = readDataFromFile(filepath);

            // 1. Đo BST (Chạy đủ tới N = 1,000,000)
            Node* rootBST = nullptr;
            _global_compare_count = 0;
            sumTimeBST += measureExecutionTime([&]() {
                for (int val : randData) addNode(rootBST, val);
            });
            sumCompBST += _global_compare_count;
            sumHeightBST += calcBSTHeight(rootBST);
            destroy(rootBST);

            // 2. Đo AVL
            Node* rootAVL = nullptr;
            _global_compare_count = 0;
            sumTimeAVL += measureExecutionTime([&]() {
                for (int val : randData) rootAVL = insert(rootAVL, val);
            });
            sumCompAVL += _global_compare_count;
            sumHeightAVL += getTreeHeight(rootAVL);
            destroy(rootAVL);

            // 3. Đo Red-Black
            RedBlackTree rbTree;
            _global_compare_count = 0;
            sumTimeRB += measureExecutionTime([&]() {
                for (int val : randData) rbTree.insert(val);
            });
            sumCompRB += _global_compare_count;
            sumHeightRB += rbTree.getHeight();
        }

        // In ra màn hình để chụp làm dẫn chứng và lưu CSV
        cout << "\n[Kich thuoc N = " << n << " - Trung binh 5 lan]\n";
        cout << "BST:       Thoi gian: " << sumTimeBST / num_random_tests << " ms | So so sanh: " << sumCompBST / num_random_tests << " | Chieu cao h: " << sumHeightBST / num_random_tests << endl;
        cout << "AVL:       Thoi gian: " << sumTimeAVL / num_random_tests << " ms | So so sanh: " << sumCompAVL / num_random_tests << " | Chieu cao h: " << sumHeightAVL / num_random_tests << endl;
        cout << "Red-Black: Thoi gian: " << sumTimeRB / num_random_tests << " ms | So so sanh: " << sumCompRB / num_random_tests << " | Chieu cao h: " << sumHeightRB / num_random_tests << endl;

        csv_logs.push_back("BST,Random," + to_string(n) + "," + to_string(sumTimeBST / num_random_tests) + "," + to_string(sumCompBST / num_random_tests) + "," + to_string(sumHeightBST / num_random_tests));
        csv_logs.push_back("AVL,Random," + to_string(n) + "," + to_string(sumTimeAVL / num_random_tests) + "," + to_string(sumCompAVL / num_random_tests) + "," + to_string(sumHeightAVL / num_random_tests));
        csv_logs.push_back("Red-Black,Random," + to_string(n) + "," + to_string(sumTimeRB / num_random_tests) + "," + to_string(sumCompRB / num_random_tests) + "," + to_string(sumHeightRB / num_random_tests));
    }

    outputResult("result_random.csv", csv_logs);
    return 0;
}
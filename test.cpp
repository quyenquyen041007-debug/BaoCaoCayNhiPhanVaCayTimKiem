// Bo kiem tra tu dong tinh dung cua BST, AVL, Red-Black (so voi std::set).
// Bien dich:  g++ -O2 -std=c++17 test_correctness.cpp -o test_correctness
// Chay:       ./test_correctness      (thoat 0 neu tat ca PASS)
#include <iostream>
#include <set>
#include <vector>
#include <random>
#include <algorithm>
#include <functional>
#include <fstream>
#include <queue>
#include <stack>
#include <chrono>
#include <ctime>
#include <sstream>

#define private public          // cho phep test doc NIL/root cua RedBlackTree
#define main main_experiment    // doi ten main cua file thuc nghiem
#include "thuattoan.cpp"
#undef main
#undef private
using namespace std;

static int failures = 0;
#define CHECK(cond, msg) do { if (!(cond)) { cout << "  [FAIL] " << msg << "\n"; failures++; } } while (0)

// ---------- tien ich ----------
static void collect(Node* r, vector<int>& o) { if (!r) return; collect(r->left, o); o.push_back(r->key); collect(r->right, o); }
static bool isBST(Node* r, long lo, long hi) {
    if (!r) return true;
    if (r->key <= lo || r->key >= hi) return false;
    return isBST(r->left, lo, r->key) && isBST(r->right, r->key, hi);
}
// tra ve chieu cao neu cay AVL hop le (|bf|<=1 va truong height dung), nguoc lai -1
static int avlHeight(Node* r) {
    if (!r) return 0;
    int l = avlHeight(r->left), rr = avlHeight(r->right);
    if (l < 0 || rr < 0 || abs(l - rr) > 1 || r->height != 1 + max(l, rr)) return -1;
    return 1 + max(l, rr);
}
static void rbCollect(RedBlackTree& t, RBNode* n, vector<int>& o) {
    if (n == t.NIL) return; rbCollect(t, n->left, o); o.push_back(n->key); rbCollect(t, n->right, o);
}
// tra ve black-height neu hop le; <0 neu vi pham (do-do lien tiep, black-height lech, parent sai)
static int rbBlackHeight(RedBlackTree& t, RBNode* n) {
    if (n == t.NIL) return 1;
    if (n->color == RED && (n->left->color == RED || n->right->color == RED)) return -1;
    if (n->left != t.NIL && n->left->parent != n) return -2;
    if (n->right != t.NIL && n->right->parent != n) return -2;
    int l = rbBlackHeight(t, n->left), r = rbBlackHeight(t, n->right);
    if (l < 0) return l; if (r < 0) return r; if (l != r) return -3;
    return l + (n->color == BLACK);
}
static bool rbValid(RedBlackTree& t) {
    return (t.root == t.NIL || t.root->color == BLACK) && rbBlackHeight(t, t.root) > 0;
}
static string capture(void (*f)(Node*), Node* r) {
    stringstream ss; auto* old = cout.rdbuf(ss.rdbuf()); f(r); cout.rdbuf(old); return ss.str();
}

// ---------- cac test ----------
static void testBSTTraversals() {
    cout << "[1] BST: 4 phep duyet + search + delete tren cay mau\n";
    int keys[] = {50, 30, 70, 20, 40, 60, 80};
    Node* r = nullptr; for (int k : keys) addNode(r, k);
    CHECK(capture(NLR, r)        == "50 30 20 40 70 60 80 ", "pre-order sai");
    CHECK(capture(LNR, r)        == "20 30 40 50 60 70 80 ", "in-order sai");
    CHECK(capture(LRN, r)        == "20 40 30 60 80 70 50 ", "post-order sai");
    CHECK(capture(levelOrder, r) == "50 30 70 20 40 60 80 ", "level-order sai");
    CHECK(searchNode(r, 40) != nullptr && searchNode(r, 99) == nullptr, "search sai");
    deleteNode(r, 20);   // la
    deleteNode(r, 30);   // 1 con
    deleteNode(r, 50);   // 2 con (goc)
    CHECK(capture(LNR, r) == "40 60 70 80 ", "in-order sau xoa sai");
    CHECK(isBST(r, -1, 1000), "BST mat tinh chat sau khi xoa");
    destroy(r);
}

static void testRandomOps(int reps, int ops, int range, unsigned seed) {
    cout << "[2] BST + AVL: chen/xoa ngau nhien doi chieu std::set (" << reps << " luot)\n";
    mt19937 g(seed);
    for (int rep = 0; rep < reps; ++rep) {
        set<int> S; Node* b = nullptr; Node* a = nullptr;
        for (int i = 0; i < ops; ++i) {
            int k = g() % range;
            if (g() % 3 < 2) { S.insert(k); addNode(b, k); a = insert(a, k); }
            else             { S.erase(k);  deleteNode(b, k); a = remove(a, k); }
        }
        vector<int> e(S.begin(), S.end()), x, y; collect(b, x); collect(a, y);
        CHECK(x == e, "BST khac std::set"); CHECK(y == e, "AVL khac std::set");
        CHECK(isBST(b, -1, range + 1), "BST khong con la BST");
        CHECK(avlHeight(a) >= 0, "AVL vi pham |bf|<=1 hoac sai height");
        destroy(b); destroy(a);
    }
}

static void testRB(int reps, int ops, int range, unsigned seed) {
    cout << "[3] Red-Black: chen + xoa ngau nhien, kiem tra 5 tinh chat sau MOI thao tac (" << reps << " luot)\n";
    mt19937 g(seed);
    for (int rep = 0; rep < reps; ++rep) {
        RedBlackTree t; set<int> S;
        for (int i = 0; i < ops; ++i) {
            int k = g() % range;
            if (g() % 3 < 2) { S.insert(k); t.insert(k); } else { S.erase(k); t.remove(k); }
            vector<int> o; rbCollect(t, t.root, o); vector<int> e(S.begin(), S.end());
            if (o != e || !rbValid(t)) { CHECK(false, "RB sai tai luot " << rep << ", thao tac " << i); return; }
        }
    }
}

static void testSortedInsertHeights() {
    cout << "[4] Chen du lieu SORTED: chieu cao AVL <= 1.44*log2(N+2), RB <= 2*log2(N+1)\n";
    for (int n : {100, 1000, 10000, 100000}) {
        Node* a = nullptr; RedBlackTree t;
        for (int i = 1; i <= n; ++i) { a = insert(a, i); t.insert(i); }
        CHECK(avlHeight(a) == a->height, "AVL sorted khong hop le");
        CHECK(a->height <= 1.4405 * log2(n + 2.0), "AVL cao vuot can ly thuyet, N=" << n);
        CHECK(t.getHeight() <= 2 * log2(n + 1.0), "RB cao vuot can ly thuyet, N=" << n);
        CHECK(rbValid(t), "RB sorted khong hop le, N=" << n);
        destroy(a);
    }
}

static void testDataFiles() {
    cout << "[5] Tep du lieu: doc duoc, la hoan vi 1..N (neu da chay gen_random)\n";
    for (string f : {"random_N100_test1.txt", "sorted_N100.txt"}) {
        ifstream in(f);
        if (!in) { cout << "  (bo qua: chua co " << f << ")\n"; continue; }
        int n; in >> n; vector<int> v(n); for (int& x : v) in >> x;
        sort(v.begin(), v.end());
        bool ok = true; for (int i = 0; i < n; ++i) ok &= (v[i] == i + 1);
        CHECK(ok, f << " khong phai hoan vi cua 1..N");
    }
}

int main() {
    testBSTTraversals();
    testRandomOps(300, 400, 120, 12345);
    testRB(300, 400, 120, 777);
    testSortedInsertHeights();
    testDataFiles();
    if (failures == 0) { cout << "\n==> TAT CA TEST PASS\n"; return 0; }
    cout << "\n==> CO " << failures << " LOI\n"; return 1;
}
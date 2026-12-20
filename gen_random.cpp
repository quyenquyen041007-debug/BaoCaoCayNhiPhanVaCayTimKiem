#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <algorithm>
#include <string>

using namespace std;

// Sinh mang ngau nhien khong trung lap voi seed co dinh de tai tao duoc ket qua
void generateRandomFile(const string& filepath, int n, unsigned int seed) {
    vector<int> arr(n);
    for (int i = 0; i < n; ++i) arr[i] = i + 1;
    mt19937 g(seed);
    shuffle(arr.begin(), arr.end(), g);

    ofstream out(filepath);
    out << n << "\n";
    for (int i = 0; i < n; ++i) {
        out << arr[i] << (i + 1 == n ? "" : " ");
    }
    out << "\n";
}

// Sinh mang tang dan (truong hop xau nhat cua BST)
void generateSortedFile(const string& filepath, int n) {
    ofstream out(filepath);
    out << n << "\n";
    for (int i = 1; i <= n; ++i) {
        out << i << (i == n ? "" : " ");
    }
    out << "\n";
}

int main() {
    vector<int> sizes = {100, 1000, 5000, 10000, 50000, 100000, 500000, 1000000};
    for (int n : sizes) {
        // 5 bo du lieu ngau nhien cho moi moc N 
        for (int t = 1; t <= 5; ++t) {
            string path = "random_N" + to_string(n) + "_test" + to_string(t) + ".txt";
            generateRandomFile(path, n, 42 + t);
        }
        // 1 bo du lieu tang dan cho moi moc N 
        string sortedPath = "sorted_N" + to_string(n) + ".txt";
        generateSortedFile(sortedPath, n);
    }
    cout << "Da sinh xong toan bo bo test!\n";
    return 0;
}
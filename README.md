# Đề 7 – Cây nhị phân tìm kiếm (BST) và cây cân bằng (AVL, Red-Black)

Mỗi thuật toán có **một README riêng**:

| Thuật toán | README | Hàm trong `thuattoan.cpp` |
|---|---|---|
| BST | [bst/README.md](bst/README.md) | `addNode`, `searchNode`, `deleteNode`, `NLR/LNR/LRN`, `levelOrder` |
| AVL | [avl/README.md](avl/README.md) | `insert`, `remove`, `searchAVL`, `rebalance`, `rotateLeft/Right` |
| Red-Black | [redblack/README.md](redblack/README.md) | lớp `RedBlackTree` |

## Cấu trúc thư mục
```
thuattoan.cpp         # cài đặt 3 cây + chương trình thực nghiệm (main)
gen_random.cpp        # sinh bộ test (seed cố định → tái lập được)
test.cpp              # bộ kiểm tra tự động tính đúng
plot_charts.py        # vẽ đồ thị từ result_*.csv
bst/ avl/ redblack/   # README của từng thuật toán
```

## Môi trường
- Hệ điều hành:Windows 11 / CPU AMD Ryzen 7 7735HS với 16 luồng, / RAM: 16 gigabyte,/ Chip: 3050
- Trình biên dịch: g++ ≥ 9 (`g++ --version`), chuẩn C++17
- Python ≥ 3.9, `pip install pandas numpy matplotlib`

## Cách chạy lại toàn bộ (≈ 1 phút)
```bash
g++ -O2 -std=c++17 gen_random.cpp -o gen_random && ./gen_random        # 1) sinh 48 tệp test
g++ -O2 -std=c++17 test.cpp -o test && ./test                           # 2) kiểm tra đúng
g++ -O2 -std=c++17 thuattoan.cpp -o thuattoan && ./thuattoan           # 3) thực nghiệm -> result_random.csv, result_sorted.csv
python plot_charts.py                                                  # 4) vẽ 8 đồ thị vào charts/
```
> Luôn biên dịch với `-O2` để số đo thời gian có ý nghĩa. Mỗi bước phải chạy trong cùng một thư mục.

## Bộ test
- `random_N{n}_test{t}.txt`: hoán vị ngẫu nhiên của 1..n, **5 bộ/mốc** (seed 43..47), n ∈ {100, 1 000, 5 000, 10 000, 50 000, 100 000, 500 000, 1 000 000}. Kết quả báo cáo là **trung bình 5 lần**.
- `sorted_N{n}.txt`: dãy 1..n tăng dần (trường hợp xấu nhất của BST).
- BST với dữ liệu sorted chỉ chạy tới n = 100 000 (độ phức tạp O(n²), n = 100 000 mất ≈ 12 s); các mốc lớn hơn ghi `N/A`.
- Định nghĩa "số phép so sánh": số lần biểu thức so sánh khóa (`<`, `>`, `==`) được **đánh giá** khi duyệt xuống cây; đếm giống nhau cho cả 3 cây.

## Kết quả
Bảng số liệu: `result_random.csv`, `result_sorted.csv`. Đồ thị: thư mục `charts/` (xem mô tả trong README từng thuật toán và mục Thực nghiệm của báo cáo).

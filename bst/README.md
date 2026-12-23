# BST – Cây nhị phân tìm kiếm

## 1. Bài toán & ý tưởng
Lưu tập khóa phân biệt sao cho **mọi khóa ở cây con trái < khóa nút < mọi khóa ở cây con phải**. Nhờ đó tìm kiếm đi xuống một nhánh duy nhất, mỗi bước loại bỏ một cây con. Duyệt trung thứ tự (LNR) cho dãy tăng dần.

## 2. Cài đặt (`../thuattoan.cpp`)
| Thao tác | Hàm | Ghi chú |
|---|---|---|
| Chèn | `addNode(Node*& root, x)` | lặp; bỏ qua khóa trùng |
| Tìm | `searchNode(root, x)` | lặp |
| Xóa | `deleteNode(Node*& root, x)` | đệ quy; 3 trường hợp: lá / 1 con / 2 con (thay bằng **nút kế tiếp** = nhỏ nhất cây con phải) |
| Duyệt | `NLR`, `LNR`, `LRN`, `levelOrder` | trước / giữa / sau (đệ quy), theo mức (hàng đợi) |
| Giải phóng | `destroy` | lặp, dùng stack (tránh tràn stack với cây suy biến) |

## 3. Mã giả
```
SEARCH(root, x):
  q = root
  while q != nil:
    if x == q.key: return q
    q = q.left if x < q.key else q.right
  return nil

INSERT(root, x):
  if root == nil: root = Node(x); return
  cur = root
  while cur != nil:
    parent = cur
    if x < cur.key:   cur = cur.left
    elif x > cur.key: cur = cur.right
    else: return                      # khóa trùng
  gắn Node(x) vào bên trái hoặc phải của parent

DELETE(root, x):
  if root == nil: return nil
  if x < root.key:   root.left  = DELETE(root.left, x)
  elif x > root.key: root.right = DELETE(root.right, x)
  else:
    if root.left == nil:  return root.right
    if root.right == nil: return root.left
    s = MIN(root.right)
    root.key = s.key
    root.right = DELETE(root.right, s.key)
  return root
```

## 4. Ví dụ chạy tay
Chèn 50, 30, 70, 20, 40, 60, 80:
```
        50
      /    \
    30      70
   /  \    /  \
  20  40  60  80
```
- NLR: `50 30 20 40 70 60 80` · LNR: `20 30 40 50 60 70 80` · LRN: `20 40 30 60 80 70 50` · Mức: `50 30 70 20 40 60 80`
- Xóa 20 (lá) → xóa 30 (1 con: 40 lên thế chỗ) → xóa 50 (2 con: kế tiếp là 60) → LNR: `40 60 70 80`.

## 5. Chứng minh tính đúng
- **Bất biến BST**: chèn/xóa chỉ thay nút tại đúng vị trí mà phép so sánh dẫn tới, nên mọi nút còn lại vẫn thỏa điều kiện trái < nút < phải.
- **Xóa nút 2 con**: nút kế tiếp s là khóa nhỏ nhất > khóa bị xóa, nên đặt s lên vị trí đó vẫn lớn hơn toàn bộ cây trái và nhỏ hơn phần còn lại của cây phải; s không có con trái nên xóa s thuộc trường hợp 0/1 con.
- Kiểm chứng tự động: `test.cpp` so sánh với `std::set` trên 300 chuỗi chèn/xóa ngẫu nhiên và kiểm tra bất biến BST.

## 6. Độ phức tạp (h = chiều cao)
| Thao tác | Trung bình (dữ liệu ngẫu nhiên) | Xấu nhất (dữ liệu sorted) |
|---|---|---|
| Tìm / Chèn / Xóa | Θ(log n) (độ sâu trung bình của một nút ≈ 1,39·log₂n) | Θ(n) (cây suy biến thành danh sách) |
| Duyệt 4 kiểu | Θ(n) | Θ(n) |
| Chèn n khóa | Θ(n log n) | Θ(n²) (tổng 1+2+…+n) |
| Bộ nhớ | Θ(n) (+ O(h) ngăn xếp đệ quy) | |

Chèn n khóa sorted: số phép so sánh đúng bằng n(n−1) (tổng 2·(i−1) với i = 1..n, mỗi bước đi sang phải tốn 2 phép) → đồ thị khớp đường c·N².

## 7. Thực nghiệm
- Random: `charts/random_bst.png` (thời gian, số so sánh, chiều cao so với c·N log₂N và c·log₂N).
- Sorted: `charts/sorted_bst.png` (khớp c·N² và h = N; thang log).

| N | So sánh (random) | Chiều cao (random) | So sánh (sorted) | Chiều cao (sorted) |
|---|---|---|---|---|
| 100 | 916,6 | 13 | 9.900 | 100 |
| 1.000 | 16.219,2 | 22,6 | 999.000 | 1.000 |
| 5.000 | 104.796,6 | 26,8 | 24.995.000 | 5.000 |
| 10.000 | 231.282,4 | 30,6 | 99.990.000 | 10.000 |
| 50.000 | 1.394.336 | 38,2 | 2.499.950.000 | 50.000 |
| 100.000 | 3.002.989,2 | 40 | 9.999.900.000 | 100.000 |
| 500.000 | 17.401.781 | 48 | N/A | N/A |
| 1.000.000 | 36.751.197,8 | 49,2 | N/A | N/A |

Thời gian chạy xem trong `result_random.csv`, `result_sorted.csv`.

## 8. Kết luận
BST đủ dùng khi dữ liệu đến **ngẫu nhiên** và không bị sắp thứ tự (cài đặt đơn giản, không tốn xoay, thời gian cạnh tranh với cây cân bằng). Khi dữ liệu có thể đã sắp xếp / gần sắp xếp thì phải dùng cây cân bằng.

**Hạn chế:** xóa và duyệt NLR/LNR/LRN còn đệ quy, có thể tràn stack nếu cây suy biến rất sâu.
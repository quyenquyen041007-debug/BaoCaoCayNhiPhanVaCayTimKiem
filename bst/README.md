# BST – Cây nhị phân tìm kiếm

## 1. Bài toán & ý tưởng
Lưu tập khóa phân biệt sao cho **mọi khóa ở cây con trái < khóa nút < mọi khóa ở cây con phải**. Nhờ đó tìm kiếm đi xuống một nhánh duy nhất, mỗi bước loại bỏ một cây con. Duyệt trung thứ tự (LNR) cho dãy tăng dần.

## 2. Cài đặt (`../thuattoan.cpp`)
| Thao tác | Hàm | Ghi chú |
|---|---|---|
| Chèn | `addNode(Node*& root, x)` | lặp; bỏ qua khóa trùng |
| Tìm | `searchNode(root, x)` | đệ quy |
| Xóa | `deleteNode(Node*& root, x)` | 3 trường hợp: lá / 1 con / 2 con (thay bằng **nút kế tiếp** = nhỏ nhất cây con phải) |
| Duyệt | `NLR`, `LNR`, `LRN`, `levelOrder` | trước / giữa / sau / theo mức (hàng đợi) |
| Giải phóng | `destroy` | lặp, dùng stack (tránh tràn stack với cây suy biến) |

## 3. Mã giả
```
INSERT(root, x):                      DELETE(root, x):
  if root = nil: return Node(x)         if root = nil: return nil
  if x < root.key: root.left  = INSERT(root.left, x)      if x < root.key: root.left  = DELETE(root.left, x)
  elif x > root.key: root.right = INSERT(root.right, x)   elif x > root.key: root.right = DELETE(root.right, x)
  return root 
    else:
     if root.left = nil:  return root.right
    if root.right = nil: return root.left
     s = min(root.right); root.key = s.key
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
- Kiểm chứng tự động: `test_correctness.cpp` so sánh với `std::set` trên 300 chuỗi chèn/xóa ngẫu nhiên và kiểm tra bất biến BST.

## 6. Độ phức tạp (h = chiều cao)
| Thao tác | Trung bình (dữ liệu ngẫu nhiên) | Xấu nhất (dữ liệu sorted) |
|---|---|---|
| Tìm / Chèn / Xóa | Θ(log n) (độ sâu trung bình của một nút ≈ 1,39·log₂n) | Θ(n) (cây suy biến thành danh sách) |
| Duyệt 4 kiểu | Θ(n) | Θ(n) |
| Chèn n khóa | Θ(n log n) | Θ(n²) (tổng 1+2+…+n) |
| Bộ nhớ | Θ(n) (+ O(h) ngăn xếp đệ quy) | |

Chèn n khóa sorted: số phép so sánh ≈ n(n−1) (mỗi bước đi phải tốn 2 phép đánh giá) → đồ thị khớp đường c·N².

## 7. Thực nghiệm
- Random: `charts/random_bst.png` (thời gian, số so sánh, chiều cao so với c·N log₂N và c·log₂N).
- Sorted: `charts/sorted_bst.png` (khớp c·N² và h = N; thang log).
- Điền số liệu từ `result_*.csv`: ... (bảng 8 mốc N).

## 8. Kết luận
BST đủ dùng khi dữ liệu đến **ngẫu nhiên** và không bị sắp thứ tự (nhanh nhất vì không tốn xoay). Khi dữ liệu có thể đã sắp xếp / gần sắp xếp thì phải dùng cây cân bằng.
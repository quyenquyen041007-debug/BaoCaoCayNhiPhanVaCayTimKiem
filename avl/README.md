# AVL – Cây cân bằng chiều cao

## 1. Ý tưởng
BST thêm ràng buộc: với mọi nút, **|h(trái) − h(phải)| ≤ 1**. Sau mỗi lần chèn/xóa, đi ngược lên gốc, cập nhật chiều cao và **xoay** tại nút bị lệch để khôi phục ràng buộc → chiều cao luôn Θ(log n).

## 2. Cài đặt (`../thuattoan.cpp`)
| Thành phần | Hàm |
|---|---|
| Chiều cao, hệ số cân bằng `bf = h(L) − h(R)` | `height`, `updateHeight`, `balanceFactor` |
| Xoay | `rotateRight`, `rotateLeft` |
| Cân bằng một nút (dùng chung chèn & xóa) | `rebalance` |
| Chèn / Xóa / Tìm | `insert`, `remove`, `searchAVL` |
| Duyệt | dùng chung `NLR`, `LNR`, `LRN`, `levelOrder` của BST (cùng kiểu `Node`); `inorder` in kèm bf |

## 3. Mã giả
```
REBALANCE(n):
  update_height(n); bf = h(n.left) - h(n.right)
  if bf > 1:                              # lệch trái
      if bf(n.left) < 0: n.left = ROTATE_LEFT(n.left)     # LR
      return ROTATE_RIGHT(n)                              # LL
  if bf < -1:                             # lệch phải
      if bf(n.right) > 0: n.right = ROTATE_RIGHT(n.right) # RL
      return ROTATE_LEFT(n)                               # RR
  return n
INSERT(n, x): chèn như BST ở nhánh tương ứng; return REBALANCE(n)
REMOVE(n, x): xóa như BST (nút 2 con: thay bằng nút kế tiếp); return REBALANCE(n)
```

## 4. Ví dụ chạy tay
- Chèn 10, 20, 30: sau khi chèn 30, nút 10 có bf = −2, con phải 20 có bf = −1 → **RR** → `rotateLeft(10)` → gốc 20, hai con 10 và 30.
- Chèn 30, 10, 20: nút 30 có bf = +2, con trái 10 có bf = −1 → **LR** → `rotateLeft(10)` rồi `rotateRight(30)` → gốc 20, hai con 10 và 30.
- Mẫu trong chương trình: chèn 50,30,70,20,40,60,80 (cây đã cân bằng sẵn, không xoay).

## 5. Chứng minh tính đúng
- **Xoay giữ nguyên thứ tự trung thứ tự** (chỉ đổi cây con, các khóa vẫn đúng vị trí tương đối) nên cây vẫn là BST.
- **Sau rebalance, |bf| ≤ 1**: tại nút bị lệch (|bf| = 2) chỉ xảy ra 4 trường hợp LL/LR/RR/RL; mỗi trường hợp xoay đơn/kép đưa chiều cao cây con về mức cân bằng. Vì `rebalance` được gọi trên đường quay lui từ lá về gốc nên mọi nút bị ảnh hưởng đều được sửa.
- **Chiều cao**: gọi N(h) là số nút tối thiểu của cây AVL cao h: N(h) = N(h−1) + N(h−2) + 1 (kiểu Fibonacci) ⇒ N(h) ≥ φ^h − 1 ⇒ **h < 1,4405·log₂(n+2) − 0,328**.
- Kiểm chứng tự động: `test.cpp` kiểm tra |bf| ≤ 1 và trường `height` đúng sau từng chuỗi chèn/xóa, và h ≤ 1,44·log₂(n+2) với dữ liệu sorted.

## 6. Độ phức tạp
| Thao tác | Trường hợp xấu nhất & trung bình |
|---|---|
| Tìm | Θ(log n) |
| Chèn | Θ(log n); tối đa 1 lần xoay (đơn hoặc kép) |
| Xóa | Θ(log n); có thể tới O(log n) lần xoay |
| Chèn n khóa (bất kể thứ tự) | Θ(n log n) |
| Bộ nhớ | Θ(n) |

## 7. Thực nghiệm
`charts/random_avl.png`, `charts/sorted_avl.png`. Chiều cao ≈ 1,0–1,2·log₂N cả hai kịch bản (sorted N = 10⁶ cho h = 20). Với dữ liệu ngẫu nhiên và N ≥ 5·10⁵, thời gian tăng nhanh hơn c·N log N; nguyên nhân có thể là **cache miss** (truy cập con trỏ rải rác trong bộ nhớ), nhóm chưa đo riêng.

## 8. Kết luận
AVL cân bằng chặt hơn Red-Black nên có cận chiều cao thấp hơn → về lý thuyết **thuận lợi cho tìm kiếm** (nhóm chưa đo thời gian tìm kiếm); phù hợp khi đọc nhiều, ghi ít. Đổi lại chèn/xóa tốn xoay nhiều hơn Red-Black.
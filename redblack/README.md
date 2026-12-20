# Red-Black – Cây đỏ-đen

## 1. Ý tưởng
BST mà mỗi nút có màu đỏ/đen thỏa 5 tính chất (CLRS):
1. Mỗi nút là đỏ hoặc đen. 2. Gốc đen. 3. Lá NIL đen.
4. Nút đỏ **không** có con đỏ. 5. Mọi đường đi từ một nút xuống lá NIL chứa **cùng số nút đen** (black-height).
Cân bằng lỏng hơn AVL: đường dài nhất ≤ 2 × đường ngắn nhất ⇒ h ≤ 2·log₂(n+1), nhưng cần ít xoay hơn.

## 2. Cài đặt (`../thuattoan.cpp`, lớp `RedBlackTree`)
Nút `RBNode {key, color, left, right, parent}`; một nút lính `NIL` dùng chung (màu đen).
| Thao tác | Hàm |
|---|---|
| Chèn | `insert` → `insertFixup` (3 trường hợp: chú đỏ / tam giác / đường thẳng) |
| Xóa | `remove` → `transplant`, `minimum`, `deleteFixup` (4 trường hợp anh em) |
| Xoay | `rotateLeft`, `rotateRight` |
| Tìm / Duyệt / Chiều cao | `search`, `inorder`, `getHeight` |

> Lưu ý cài đặt: trong `transplant` và `remove` phải **luôn gán `parent` cho nút NIL** (kể cả khi `x == NIL`), vì `deleteFixup` đọc `x->parent`. (Bản đầu của nhóm bỏ sót điều này → lỗi segfault khi xóa nút đen; đã sửa và có test.)

## 3. Mã giả chèn
```
INSERT(z): chèn như BST, tô z ĐỎ
FIXUP(z):  while parent(z) đỏ:
   u = chú của z
   if u đỏ:                       # Case 1: tô lại, đẩy vấn đề lên ông
       parent(z), u = ĐEN; ông = ĐỎ; z = ông
   else:
       if z là con "trong" (tam giác): z = parent(z); xoay z ngược hướng   # Case 2
       parent(z) = ĐEN; ông = ĐỎ; xoay ông                                 # Case 3 (kết thúc)
 root = ĐEN
```

## 4. Ví dụ chạy tay
Chèn 10, 20, 30: 10 là gốc (đen); 20 đỏ (con phải); chèn 30 đỏ → cha 20 đỏ, chú NIL đen, 30 là con phải của con phải (đường thẳng, Case 3) → cha 20 thành đen, ông 10 thành đỏ, `rotateLeft(10)` → gốc 20 đen, con 10 đỏ và 30 đỏ.

## 5. Chứng minh tính đúng & chiều cao
- Mỗi trường hợp fix-up giữ tính chất 5 và đẩy vi phạm tính chất 4 lên cao hơn hoặc kết thúc bằng ≤ 2 xoay; cuối cùng tô gốc đen khôi phục tính chất 2.
- **Chiều cao**: cây con gốc x có ≥ 2^bh(x) − 1 nút trong; vì ≥ ½ số nút trên đường đi từ gốc xuống lá là đen (tính chất 4) nên bh ≥ h/2 ⇒ n ≥ 2^(h/2) − 1 ⇒ **h ≤ 2·log₂(n+1)**.
- Kiểm chứng tự động: `test_correctness.cpp` kiểm tra đủ tính chất 2, 4, 5 và liên kết `parent` **sau từng thao tác** chèn/xóa ngẫu nhiên, đối chiếu `std::set`.

## 6. Độ phức tạp
| Thao tác | Xấu nhất |
|---|---|
| Tìm | Θ(log n) |
| Chèn | Θ(log n); ≤ 2 xoay |
| Xóa | Θ(log n); ≤ 3 xoay |
| Chèn n khóa | Θ(n log n) (mọi thứ tự) |
| Bộ nhớ | Θ(n) (thêm trường màu + parent) |

## 7. Thực nghiệm
`charts/random_rb.png`, `charts/sorted_rb.png`. Chiều cao sorted N = 10⁶ là 37 (≈ 1,85·log₂N, vẫn ≤ 2·log₂N) so với AVL = 20; số phép so sánh Red-Black cao hơn AVL ≈ 1,8 lần ở dữ liệu sorted nhưng thời gian chèn tương đương hoặc nhanh hơn (ít xoay).

## 8. Kết luận
Red-Black phù hợp khi **chèn/xóa nhiều** (thư viện chuẩn `std::map`/`std::set` dùng cây này); chấp nhận cây cao hơn AVL một chút.
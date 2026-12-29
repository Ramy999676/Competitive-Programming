#include <bits/stdc++.h>
using namespace std;

struct ExplicitTreap {
  struct Node {
    int val;
    uint32_t priority;
    int cnt;  // عدد تكرارات العنصر ده
    int size; // إجمالي عناصر الشجرة الفرعية شاملة التكرارات
    Node *left, *right;

    Node(int v, uint32_t p)
      : val(v), priority(p), cnt(1), size(1), left(nullptr), right(nullptr) {}
  };

  Node* root = nullptr;
  mt19937 rng;

  ExplicitTreap() {
    rng.seed(chrono::steady_clock::now().time_since_epoch().count());
  }

  int getSize(Node* t) { return t ? t->size : 0; }

  void update(Node* t) {
    if (t) {
      t->size = t->cnt + getSize(t->left) + getSize(t->right);
    }
  }

  // Split: l يحوي العناصر < key، و r يحوي العناصر >= key
  void split(Node* t, int key, Node*& l, Node*& r) {
    if (!t) {
      l = r = nullptr;
    } else if (t->val < key) {
      split(t->right, key, t->right, r);
      l = t;
      update(l);
    } else {
      split(t->left, key, l, t->left);
      r = t;
      update(r);
    }
  }

  // Merge: دمج شجرتين بشرط عناصر l < عناصر r
  void merge(Node*& t, Node* l, Node* r) {
    if (!l || !r) {
      t = l ? l : r;
    } else if (l->priority > r->priority) {
      merge(l->right, l->right, r);
      t = l;
      update(t);
    } else {
      merge(r->left, l, r->left);
      t = r;
      update(t);
    }
  }

  void delete_tree(Node* t) {
    if (!t) return;
    delete_tree(t->left);
    delete_tree(t->right);
    delete t;
  }

  // ================= BLACKBOX PUBLIC INTERFACE =================

  int size() { return getSize(root); }
  bool empty() { return root == nullptr; }

  // 1️⃣ إضافة عنصر (لو موجود بيزود تكراره)
  void insert(int val) {
    Node *l, *r, *mid;
    split(root, val, l, r);
    split(r, val + 1, mid, r);

    if (mid) {
      mid->cnt++;
      mid->size++;
    } else {
      mid = new Node(val, rng());
    }

    merge(r, mid, r);
    merge(root, l, r);
  }

  // 2️⃣ مسح تكرار واحد من العنصر (بيعمل return لـ true لو كان موجود وتم مسحه)
  bool erase(int val) {
    Node *l, *r, *mid;
    split(root, val, l, r);
    split(r, val + 1, mid, r);

    bool found = (mid != nullptr);
    if (found) {
      if (mid->cnt > 1) {
        mid->cnt--;
        mid->size--;
        merge(r, mid, r);
      } else {
        delete mid;
      }
    }
    merge(root, l, r);
    return found;
  }

  // 3️⃣ مسح كل تكرارات العنصر دفعة واحدة
  void erase_all(int val) {
    Node *l, *r, *mid;
    split(root, val, l, r);
    split(r, val + 1, mid, r);

    if (mid) delete_tree(mid);
    merge(root, l, r);
  }

  // 4️⃣ عدد تكرارات عنصر معين
  int count(int val) {
    Node* curr = root;
    while (curr) {
      if (curr->val == val) return curr->cnt;
      curr = (val < curr->val) ? curr->left : curr->right;
    }
    return 0;
  }

  bool contains(int val) { return count(val) > 0; }

  // 5️⃣ عدد العناصر الأصغر تماماً من val (العنصر ده أكبر من كام واحد)
  int order_of_key(int val) {
    Node *l, *r;
    split(root, val, l, r);
    int ans = getSize(l);
    merge(root, l, r);
    return ans;
  }

  // 6️⃣ إيجاد العنصر رقم k (0-indexed). بيرجع -1 لو الـ k برة المدى
  int find_by_order(int k) {
    if (k < 0 || k >= size()) return -1;
    Node* curr = root;
    while (curr) {
      int left_sz = getSize(curr->left);
      if (k < left_sz) {
        curr = curr->left;
      } else if (k < left_sz + curr->cnt) {
        return curr->val;
      } else {
        k -= (left_sz + curr->cnt);
        curr = curr->right;
      }
    }
    return -1;
  }

  // 7️⃣ أول عنصر أصغر من أو يساوي val (Lower Bound) -> بيرجع INT_MAX لو مفيش
  int lower_bound(int val) {
    Node *l, *r;
    split(root, val, l, r);
    Node* curr = r;
    if (!curr) {
      merge(root, l, r);
      return INT_MAX;
    }
    while (curr->left) curr = curr->left;
    int ans = curr->val;
    merge(root, l, r);
    return ans;
  }

  // 8️⃣ أول عنصر أكبر تماماً من val (Upper Bound)
  int upper_bound(int val) {
    return lower_bound(val + 1);
  }

  // 9️⃣ عدد العناصر في الفترة [L, R]
  int range_count(int L, int R) {
    if (L > R) return 0;
    return order_of_key(R + 1) - order_of_key(L);
  }

  int get_min() { return find_by_order(0); }
  int get_max() { return find_by_order(size() - 1); }

  // تنظيف الشجرة (مفيدة بين الـ Test Cases)
  void clear() {
    delete_tree(root);
    root = nullptr;
  }
};

int main() {
    // تسريع الـ I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if ( fopen("input.txt", "r") )
    {
        freopen("input.txt", "r", stdin) ;
        freopen("output.txt", "w", stdout) ;
    }
    
    ExplicitTreap tr;

    cout << "=== 1. Inserting Elements ===\n";
    // هندخل: 3, 5, 5, 5, 8, 10
    tr.insert(5);
    tr.insert(3);
    tr.insert(5);
    tr.insert(10);
    tr.insert(8);
    tr.insert(5);

    cout << "Total Size (including duplicates): " << tr.size() << "\n"; // 6
    cout << "Count of 5: " << tr.count(5) << "\n"; // 3
    cout << "Count of 7: " << tr.count(7) << "\n"; // 0

    cout << "\n=== 2. K-th Element & Number of Elements Strictly Less ===\n";
    // الأرقام مترتبة: 3, 5, 5, 5, 8, 10
    cout << "Index 0 (Smallest): " << tr.find_by_order(0) << "\n"; // 3
    cout << "Index 2: " << tr.find_by_order(2) << "\n"; // 5
    cout << "Index 5 (Largest): " << tr.find_by_order(5) << "\n"; // 10
    
    cout << "Elements strictly less than 5: " << tr.order_of_key(5) << "\n"; // 1 (اللي هو 3)
    cout << "Elements strictly less than 8: " << tr.order_of_key(8) << "\n"; // 4 (3, 5, 5, 5)

    cout << "\n=== 3. Bounds (Lower, Upper, Prev, Next) ===\n";
    cout << "Lower bound of 6 (First >= 6): " << tr.lower_bound(6) << "\n"; // 8
    cout << "Upper bound of 5 (First > 5): " << tr.upper_bound(5) << "\n";  // 8
    // cout << "Previous of 8 (Largest strictly < 8): " << tr.get_prev(8) << "\n"; // 5
    // cout << "Next of 8 (Smallest strictly > 8): " << tr.get_next(8) << "\n"; // 10

    cout << "\n=== 4. Range Count ===\n";
    cout << "Count of elements in range [4, 9]: " << tr.range_count(4, 9) << "\n"; // 4 (5, 5, 5, 8)

    cout << "\n=== 5. Erasing Elements ===\n";
    tr.erase(5); // هيمسح نسخة واحدة بس
    cout << "Count of 5 after erasing ONE instance: " << tr.count(5) << "\n"; // 2
    cout << "Total Size now: " << tr.size() << "\n"; // 5

    tr.erase_all(5); // هيمسح كل النسخ الباقية
    cout << "Count of 5 after erasing ALL instances: " << tr.count(5) << "\n"; // 0
    cout << "Total Size now: " << tr.size() << "\n"; // 3 (3, 8, 10)

    cout << "\n=== 6. Clearing Tree ===\n";
    tr.clear();
    cout << "Size after clear: " << tr.size() << "\n"; // 0

    return 0;
}
#include <iostream>
#include <vector>

using namespace std;
typedef long long ll;

class dynamic_segment_tree_lazy
{
private:
    struct node
    {
        ll sum = 0;
        ll lazy = 0;
        bool is_lazy = false;
        
        // مؤشرات الأبناء في الـ vector
        int left_child = -1;
        int right_child = -1;
        
        void apply_lazy(ll lx, ll rx, ll val) 
        {
            sum += val * (rx - lx + 1); // إضافة التعديل لمجموع العناصر في المدى
            lazy += val;
            is_lazy = true;
        }

        void merge(node L, node R)
        {
            sum = L.sum + R.sum;
        }
    };

    ll L_bound, R_bound;
    vector<node> seg;

    // دالة إنشاء الابن الأيسر عند الحاجة
    int get_left(int x) 
    {
        if (seg[x].left_child == -1) 
        {
            seg[x].left_child = seg.size();
            seg.push_back(node());
        }
        return seg[x].left_child;
    }

    // دالة إنشاء الابن الأيمن عند الحاجة
    int get_right(int x) 
    {
        if (seg[x].right_child == -1) 
        {
            seg[x].right_child = seg.size();
            seg.push_back(node());
        }
        return seg[x].right_child;
    }

    void propagate(int x, ll lx, ll rx)
    {
        if (!seg[x].is_lazy || (lx == rx)) return;

        ll mid = lx + (rx - lx) / 2;

        int left = get_left(x);
        int right = get_right(x);

        seg[left].apply_lazy(lx, mid, seg[x].lazy);
        seg[right].apply_lazy(mid + 1, rx, seg[x].lazy);

        seg[x].lazy = 0;
        seg[x].is_lazy = false;
    }

    void update(int x, ll lx, ll rx, ll l, ll r, ll val) 
    {
        if (lx > r || rx < l) return;
        if (lx >= l && rx <= r)
        {
            seg[x].apply_lazy(lx, rx, val);
            return;
        }
        
        propagate(x, lx, rx);

        ll mid = lx + (rx - lx) / 2;
        
        if (l <= mid) update(get_left(x), lx, mid, l, r, val);
        if (r > mid) update(get_right(x), mid + 1, rx, l, r, val);

        node L = (seg[x].left_child != -1) ? seg[seg[x].left_child] : node();
        node R = (seg[x].right_child != -1) ? seg[seg[x].right_child] : node();

        seg[x].merge(L, R);
    }

    node query(int x, ll lx, ll rx, ll l, ll r)
    {
        if (x == -1 || lx > r || rx < l) return node();
        if (lx >= l && rx <= r) return seg[x];
        
        propagate(x, lx, rx);

        ll mid = lx + (rx - lx) / 2;

        node L = query(seg[x].left_child, lx, mid, l, r);
        node R = query(seg[x].right_child, mid + 1, rx, l, r);

        node ans;
        ans.merge(L, R);
        return ans;
    }

public:
    // نحدد الحد الأدنى والأقصى للقيم (مثلاً من 0 إلى 1e9)
    dynamic_segment_tree_lazy(ll min_val = 0, ll max_val = 1e9)
    {
        L_bound = min_val;
        R_bound = max_val;
        seg.push_back(node()); // Root Node at index 0
    }

    void update(ll l, ll r, ll val)
    {
        update(0, L_bound, R_bound, l, r, val);
    }

    node query(ll l, ll r)
    {
        return query(0, L_bound, R_bound, l, r);
    }
};

int main()
{
    // إنشاء شجرة بالمدى من 0 إلى 10^9
    dynamic_segment_tree_lazy st(0, 1e9);

    // إضافة 5 لكل العناصر في المدى [10, 50]
    st.update(10, 50, 5);

    // إضافة 3 لكل العناصر في المدى [30, 100]
    st.update(30, 100, 3);

    // الاستعلام عن المجموع في المدى [20, 40]
    // المدى [20, 29] قيمته 5 (عدد العناصر 10 * 5 = 50)
    // المدى [30, 40] قيمته 5+3=8 (عدد العناصر 11 * 8 = 88)
    // المجموع المتوقع = 138
    auto res = st.query(20, 40);
    cout << "Sum in [20, 40]: " << res.sum << "\n";

    // الاستعلام عن المدى [0, 1000000000]
    cout << "Total Sum: " << st.query(0, 1e9).sum << "\n";

    return 0;
}
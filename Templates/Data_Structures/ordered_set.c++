#include <iostream>
using namespace std;

// Header files for Policy-Based Data Structures (PBDS)
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

// 1. ordered_set تصاعدي (Default)
template <typename T>
using ordered_set = tree<
    T,
    null_type,
    less<T>,
    rb_tree_tag,
    tree_order_statistics_node_update
>;

// 2. ordered_set تنازلي (Greater)
template <typename T>
using ordered_set_greater = tree<
    T,
    null_type,
    greater<T>,
    rb_tree_tag,
    tree_order_statistics_node_update
>;

// 3. ordered_multiset يسمح بالتكرار (تصاعدي)
template <typename T>
using ordered_multiset = tree<
    T,
    null_type,
    less_equal<T>, // or greater_equal
    rb_tree_tag,
    tree_order_statistics_node_update
>;

// دالة مساعدة لحذف عنصر واحد فقط من ordered_multiset
template <typename T>
void erase_one(ordered_multiset<T>& ms, T val) {
    auto it = ms.find_by_order(ms.order_of_key(val));
    if (it != ms.end() && *it == val) {
        ms.erase(it);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=== 1. Testing Normal ordered_set (Ascending / less) ===\n";
    ordered_set<int> st;
    st.insert(10);
    st.insert(5);
    st.insert(20);
    st.insert(15);

    // Elements inside: {5, 10, 15, 20}
    cout << "Elements in ascending order: ";
    for (int x : st) cout << x << " ";
    cout << "\n";

    // save check
    auto it = st.find_by_order(0); // أصغر عنصر
    if (it != st.end()) {
        int val = *it;
        cout << val ;
    }
    cout << endl ;

    // find_by_order(k): 0-indexed element
    cout << "Element at index 0 (smallest): " << *st.find_by_order(0) << "\n"; // 5
    cout << "Element at index 2: " << *st.find_by_order(2) << "\n";            // 15

    // order_of_key(x): Number of elements strictly LESS than x
    cout << "Count of elements < 15: " << st.order_of_key(15) << "\n";         // 2 (5 and 10)
    cout << "Count of elements < 100: " << st.order_of_key(100) << "\n";       // 4
    cout << "\n";


    cout << "=== 2. Testing ordered_set_greater (Descending / greater) ===\n";
    ordered_set_greater<int> st_gt;
    st_gt.insert(10);
    st_gt.insert(5);
    st_gt.insert(20);
    st_gt.insert(15);

    // Elements inside: {20, 15, 10, 5}
    cout << "Elements in descending order: ";
    for (int x : st_gt) cout << x << " ";
    cout << "\n";

    // find_by_order(k): 0-indexed in descending array
    cout << "Element at index 0 (largest): " << *st_gt.find_by_order(0) << "\n"; // 20
    cout << "Element at index 2: " << *st_gt.find_by_order(2) << "\n";            // 10

    // order_of_key(x): Number of elements strictly GREATER than x
    cout << "Count of elements > 15: " << st_gt.order_of_key(15) << "\n";        // 1 (only 20)
    cout << "Count of elements > 3: " << st_gt.order_of_key(3) << "\n";          // 4 (all of them)
    cout << "\n";


    cout << "=== 3. Testing ordered_multiset (Allows Duplicates) ===\n";
    ordered_multiset<int> ms;
    ms.insert(10);
    ms.insert(10);
    ms.insert(5);
    ms.insert(20);

    // Elements inside: {5, 10, 10, 20}
    cout << "Multiset elements: ";
    for (int x : ms) cout << x << " ";
    cout << "\n";

    cout << "Count of elements < 10: " << ms.order_of_key(10) << "\n"; // 1 (only 5)
    
    // Safely erasing ONE instance of 10
    erase_one(ms, 10);
    
    cout << "Multiset elements after erasing one 10: ";
    for (int x : ms) cout << x << " ";
    cout << "\n";

    return 0;
}
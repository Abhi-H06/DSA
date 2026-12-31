#include <algorithm>
#include <stack>
#include <utility>

class MinStack {
    // Each entry is {value, minimum from the bottom up to here}
    std::stack<std::pair<int, int>> st;

public:
    MinStack() = default;

    void push(int value) {
        int mn = st.empty() ? value : std::min(value, st.top().second);
        st.emplace(value, mn);
    }

    void pop() { st.pop(); }

    int top() { return st.top().first; }

    int getMin() { return st.top().second; }
};
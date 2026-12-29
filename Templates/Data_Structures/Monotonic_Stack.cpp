vector<pair<int, int>> nextGreaterElement(vector<int>& v)
{
    int n = v.size();
    vector<pair<int, int>> res(n, {-1, n});
    stack<int> st;

    for (int i = 0; i < n; i++)
    {
        while (!st.empty() && v[i] > v[st.top()])
        {
            res[st.top()] = {v[i], i};
            st.pop();
        }
        st.push(i);
    }
    return res;
}

vector<pair<int, int>> prevGreaterElement(vector<int>& v)
{
    int n = v.size();
    vector<pair<int, int>> res(n, {-1, -1});
    stack<int> st;

    for (int i = 0; i < n; i++)
    {
        while (!st.empty() && v[st.top()] <= v[i])
            st.pop();

        if (!st.empty())
            res[i] = {v[st.top()], st.top()};

        st.push(i);
    }
    return res;
}

vector<pair<int, int>> nextSmallerElement(vector<int>& v)
{
    int n = v.size();
    vector<pair<int, int>> res(n, {-1, n});
    stack<int> st;

    for (int i = 0; i < n; i++)
    {
        while (!st.empty() && v[i] < v[st.top()])
        {
            res[st.top()] = {v[i], i};
            st.pop();
        }
        st.push(i);
    }
    return res;
}

vector<pair<int, int>> prevSmallerElement(vector<int>& v)
{
    int n = v.size();
    vector<pair<int, int>> res(n, {-1, -1});
    stack<int> st;

    for (int i = 0; i < n; i++)
    {
        while (!st.empty() && v[st.top()] >= v[i])
            st.pop();

        if (!st.empty())
            res[i] = {v[st.top()], st.top()};

        st.push(i);
    }
    return res;
}
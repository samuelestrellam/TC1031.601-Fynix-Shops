// LeetCode 155. Min Stack - Estructuras lineales (pila)
// Samuel Estrella Martinez - A01714991
// Tiempo: O(1) por operacion | Espacio: O(n)
class MinStack {
    stack<pair<int,int>> st;   // (valor, minimo hasta este nivel)
public:
    MinStack() {}

    void push(int value) {
        int m = st.empty() ? value : min(value, st.top().second);
        st.push({value, m});
    }

    void pop() { st.pop(); }

    int top() { return st.top().first; }

    int getMin() { return st.top().second; }
};

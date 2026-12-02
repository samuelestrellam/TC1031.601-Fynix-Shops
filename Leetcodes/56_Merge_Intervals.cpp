// LeetCode 56. Merge Intervals - Algoritmos de ordenamiento
// Samuel Estrella Martinez - A01714991
// Tiempo: O(n log n) (introsort de std::sort) | Espacio: O(n)
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end());          // por start
        vector<vector<int>> res;
        for (auto& in : intervals) {
            if (res.empty() || in[0] > res.back()[1])      // no traslapa
                res.push_back(in);                         // abre bloque nuevo
            else
                res.back()[1] = max(res.back()[1], in[1]); // extiende bloque
        }
        return res;
    }
};

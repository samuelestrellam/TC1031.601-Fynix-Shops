// LeetCode 997. Find the Town Judge - Estructuras no lineales (grafo dirigido)
// Samuel Estrella Martinez - A01714991
// Tiempo: O(n + m) | Espacio: O(n)
class Solution {
public:
    int findJudge(int n, vector<vector<int>>& trust) {
        vector<int> score(n + 1, 0);      // indice 1..n
        for (auto& t : trust) {
            score[t[0]]--;                // a confia: arista de salida
            score[t[1]]++;                // b es confiado: arista de entrada
        }
        for (int i = 1; i <= n; i++)
            if (score[i] == n - 1) return i;
        return -1;
    }
};

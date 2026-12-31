class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {

        unordered_map<int, int> freq;

        for(int i = 0; i < edges.size(); i++) {
            for(int j = 0; j < edges[i].size(); j++) {
                freq[edges[i][j]]++;
            }
        }

        int maxFreq = 0;

        for(int i = 0; i < edges.size(); i++) {
            for(int j = 0; j < edges[i].size(); j++) {
                maxFreq = max(maxFreq, freq[edges[i][j]]);
            }
        }

        for(int i = 0; i < edges.size(); i++) {
            for(int j = 0; j < edges[i].size(); j++) {
                if(freq[edges[i][j]] == maxFreq) {
                    return edges[i][j];
                }
            }
        }

        return -1;
    }
};
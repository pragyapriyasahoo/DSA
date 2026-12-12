class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        vector<int> ans;
        if (s.empty() || words.empty()) return ans;

        int n = s.size();
        int m = words.size();
        int len = words[0].size();
        int totalLen = m * len;

        if (n < totalLen) return ans;

        unordered_map<string, int> target;
        for (const string& w : words) {
            target[w]++;
        }

        for (int i = 0; i < len; i++) {
            int left = i;
            int count = 0;
            unordered_map<string, int> window;

            for (int right = i; right + len <= n; right += len) {
                string word = s.substr(right, len);

                if (target.count(word)) {
                    window[word]++;
                    count++;

                    while (window[word] > target[word]) {
                        string leftWord = s.substr(left, len);
                        window[leftWord]--;
                        count--;
                        left += len;
                    }

                    if (count == m) {
                        ans.push_back(left);
                        string leftWord = s.substr(left, len);
                        window[leftWord]--;
                        count--;
                        left += len;
                    }
                } else {
                    window.clear();
                    count = 0;
                    left = right + len;
                }
            }
        }

        return ans;
    }
};
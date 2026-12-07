class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int buckets = 0;

        for (int i = 0; i < n; i++) {
            if (hamsters[i] == 'H') {
                // 1. Already fed by a bucket placed to its left
                if (i > 0 && hamsters[i - 1] == 'B') {
                    continue;
                }
                // 2. Greedily place bucket to the right (can also feed i + 2)
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    hamsters[i + 1] = 'B';
                    buckets++;
                }
                // 3. Otherwise, place bucket to the left
                else if (i > 0 && hamsters[i - 1] == '.') {
                    hamsters[i - 1] = 'B';
                    buckets++;
                }
                // 4. Trapped on both sides -> impossible
                else {
                    return -1;
                }
            }
        }

        return buckets;
    }
};

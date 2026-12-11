class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        const int sourceLength = static_cast<int>(s.size());
        const int targetLength = static_cast<int>(t.size());

        if (sourceLength > targetLength) {
            return false;
        }

        // prefixPosition[i] is the earliest index in t that matches s[i]
        // after matching s[0..i - 1] as early as possible. The value
        // targetLength marks a prefix that cannot be matched.
        static int prefixPosition[100000];

        int targetIndex = 0;

        for (int sourceIndex = 0; sourceIndex < sourceLength; ++sourceIndex) {
            while (targetIndex < targetLength && t[targetIndex] != s[sourceIndex]) {
                ++targetIndex;
            }

            prefixPosition[sourceIndex] = targetIndex;

            if (targetIndex < targetLength) {
                ++targetIndex;
            }
        }

        // Match the suffix as late as possible while scanning from the
        // right. suffixPosition is the position matched for s[i + 1],
        // or targetLength when i is the last index.
        int suffixPosition = targetLength;
        int scanIndex = targetLength - 1;

        for (int sourceIndex = sourceLength - 1; sourceIndex >= 0; --sourceIndex) {
            const int prefixEnd =
                sourceIndex == 0 ? -1 : prefixPosition[sourceIndex - 1];

            // A free position between the earliest prefix match and the
            // latest suffix match can host the replaced character.
            if (prefixEnd + 1 < suffixPosition) {
                return true;
            }

            while (scanIndex >= 0 && t[scanIndex] != s[sourceIndex]) {
                --scanIndex;
            }

            if (scanIndex < 0) {
                return false;
            }

            suffixPosition = scanIndex;
            --scanIndex;
        }

        return false;
    }
};
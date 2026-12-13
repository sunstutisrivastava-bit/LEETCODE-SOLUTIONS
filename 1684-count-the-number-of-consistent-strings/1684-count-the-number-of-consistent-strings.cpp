
class Solution {
public:
    int countConsistentStrings(string allowed, vector<string>& words) {

        bool arr[26] = {false};

        for(char ch : allowed) {
            arr[ch - 'a'] = true;
        }

        int count = 0;

        for(string word : words) {

            bool flag = true;

            for(char ch : word) {

                if(arr[ch - 'a'] == false) {
                    flag = false;
                    break;
                }
            }

            if(flag) {
                count++;
            }
        }

        return count;
    }
};

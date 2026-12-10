class Solution {
public:
    string defangIPaddr(string address) {
        string answer;
        for(auto ch: address)
        {
            if(ch == '.'){
                answer.push_back('[');
                answer.push_back('.');
                answer.push_back(']');
            }
            else
                answer.push_back(ch);
        }
        return answer;
    }
};

class Solution {
public:
    int myAtoi(string s) {
      int sign=1;
      int i=0;
      while(s[i]==' ')i++;
      if(s[i]=='-'){
        i++;
        sign=-1;
      }  
      else if(s[i]=='+'){
        i++;
      }  
      int n=s.size();
      long ans=0;
      while(i<n){
        if(s[i]==' '|| !isdigit(s[i]))break;
        ans=ans*10+(s[i]-'0');
        if(sign==-1 && ans>INT_MAX)return INT_MIN;
        if(sign==1 && ans>INT_MAX)return INT_MAX;
        i++;
      }
      return sign*ans;
    }
};
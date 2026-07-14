#include<iostream>
#include<string>
int main()
{
    std::string s, result;
    std::cin>> s;
    int ans = 0;
    for (int i = 0; i < s.size(); i++)
    {
        bool seen[128] = {false};
        for (int j = i; j < s.size(); j++)
        {
            char c = s[j];
            if(seen[c] == true) break;

            seen[c] = true;

            int len = j - i + 1;

            if(len > ans) ans = len;
        }
        
    }
    std::cout<<ans<<std::endl;
}
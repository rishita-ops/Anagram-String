/*
Anagram
Given two strings, determine if they are anagrams of each other. An anagram is a word, phrase, or name formed by 
rearranging the letters of another, such as "cinema", formed from "iceman".
*/
#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s1, s2;
    cout << "Enter First Strings : ";
    cin >> s1;
    cout << "Enter Second Strings : ";
    cin >> s2;

    if (s1.length() != s2.length())
    {
        cout << "Not Anagram";
        return 0;
    }

    sort(s1.begin(), s1.end());
    sort(s2.begin(), s2.end());

    if (s1 == s2)
    {
        cout << "Anagram";
    }
    else
    {
        cout << "Not Anagram";
    }
}
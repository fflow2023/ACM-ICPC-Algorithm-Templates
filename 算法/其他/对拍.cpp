#include<bits/stdc++.h>
using namespace std;
int main()
{
    while (1)
    { //输入in.txt 编译data.exe my.exe 输出data.txt my.txt
        system("data.exe > in.txt");
        system("my.exe < in.txt > my.txt");
        system("std.exe < in.txt > std.txt");
        if (system("fc std.txt my.txt"))
            break; 
    }
    return 0;
}
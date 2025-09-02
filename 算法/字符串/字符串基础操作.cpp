.substr(pos，len); //返回从位置 pos 开始，长度为 len 的子串
.find(str/c，pos) //查找字符串str或字符c，pos为开始查找的位置，默认为0
.replace(pos，len，替换内容) //用于替换字符串中的一部分内容 pos：要替换的起始位置。len：要替换的字符数。替换内容 ：str （字符串）str，subpos，sublen （字符串子串）n，c（n个字符c）
.erase(pos，len); //用于删除字符串中的一部分
.insert(pos，插入内容) 函
std::getline(istream&, string&, delim) //读取到指定分隔符delim（默认\n）
在前面用cin读取了一个整数后，要先将剩余的换行符清除，否则getline会把这单个换行符读为s。cin.ignore()
cin 自动跳过空白符
cin.get() 不跳过空白符 读取但不丢弃终止字符


string str = to_string(number);// 将整型数字转换为字符串
everse(str.begin(), str.end());// 将一个容器逆序
int reversedNumber = stoi(str); // 将逆序后的字符串转换回整型

while(s.find(b)!=s.npos){
    s.replace(s.find(b),b.length(),thc);
}

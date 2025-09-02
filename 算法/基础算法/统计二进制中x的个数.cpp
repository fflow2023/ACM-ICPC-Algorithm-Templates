1.统计二进制中 1 的个数 
int count = __builtin_popcount(x); // 32位整数
int count = __builtin_popcountll(x);                       // 64位整数

2. ​前导零（Leading Zeros）​ 
int leading_zeros =__builtin_clz(x);                   // 例如 x=1 (0001) → 31（32位下）
int leading_zeros = __builtin_clzll(x); // 64位版本

3. ​末尾零（Trailing Zeros）​ int trailing_zeros =
__builtin_ctz(x); // 例如 x=8 (1000) → 3
__builtin_clz(unsigned int x)        //用于无符号整数
int__builtin_clzl(unsigned long x)        //用于无符号长整数
int__builtin_clzll(unsigned long long x)        //用于无符号长长整数

//求最高有效位的位置 功能上等价于 __lg(x) floor(log2(x))
unsigned msb(unsigned x) return sizeof(unsigned) * CHAR_BIT - 1 - __builtin_clz(x);

cout<<"以八进制输出:"<<oct<<a<<endl;
cout<<"以十六进制输出："<<hex<<a<<endl;



/*&&76
【编程】素数问题。
  【要求】输入两个整数.
  1)判断其是否是素数，如果两个数中至少有一个不是素数，则计算  并输出其最大公约数，
  2)如果两个都是素数，则直接输出其是素数。
  3)素数是只能被1和自身整除的大于1的正整数。已知0，1和负数都不是素数。
  4)要求使用如下子函数原型编写程序：
  int Gcd(int a, int b)：计算并返回a和b的最大公约数；
  int IsPrime(int n)：判断n是否为素数，若为素数则返回1，否则返回0。

【特别提示】
（1）输入输出格式严格参照样张；
（2）使用已定义的变量；
（3）用while语句实现循环结构。

*/
#include <iostream>
#include<iomanip>
using namespace std;
int Gcd(int a, int b)
{
    int m;

/**********Program**********/

 
/**********  End  **********/
}
 
int IsPrime(int n)
{ 
    int i;
    if(n == 1) return 0;
    int s = (int)sqrt((double)n); 
    for(i = 2; i <= s; i++)      
        if(n%i == 0)
            break;
       
    
    if(i > s)
        return 1;
    else 
        return 0; 
}
 
int main()
{
    int m, n;
    cout<<"Input m and n:";
    cin>>m>>n;
    if(m <= 0 || n <= 0)
       cout<<m<<" and "<<n<<" no GCD\n";
    else 
       if( IsPrime(m) && IsPrime(n))
          cout<<m<<" and "<<n<<" is prime\n";
       else
          cout<<"The GCD of "<<m<<" and "<<n<<" is "<<Gcd(m, n)<<" \n";   
    return 0;
}

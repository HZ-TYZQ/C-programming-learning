
/*1、【编程】从键盘输入一个四位正整数，按从低位到高位顺序依次输出每个数字，求出所有数位上数字的乘积。
【特别提示】
  （1）输入输出格式严格按照样张所示。
*/
#include <iostream>
using namespace std;
int main()
{  
   int n;    //n存放从键盘输入的一个四位正整数
   int g;    //g存放个位数
   int s;    //s存放十位数
   int b;    //b存放百位数
   int q;    //q存放千位数
   int mul=1;  //存放所有数位上数字的乘积
   cout<<"请输入一个四位正整数：";
   cin>>n;

/**********Program**********/
   q=n/1000;
   b=n/100-q*10;
   s=n/10-q*100-b*10;
   g=n%10;
   mul = q * b * g * s;
   

   cout<<"个位是"<<g<<endl;
   cout<<"十位是"<<s<<endl;
   cout<<"百位是"<<b<<endl;
   cout<<"千位是"<<q<<endl;
   cout << "各位数字的积是" << mul << endl;

   

/**********  End  **********/
   return 0;
}

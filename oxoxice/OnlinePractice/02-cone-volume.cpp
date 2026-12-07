
/*
2【编程】从键盘输入一个圆锥的底面半径r和高h，计算圆锥的体积，并输出结果。π使用符号常量，值取3.14159。公式：V=1/3πr^2h  。
【特别提示】
（1）π使用符号常量，值取3.14159。
（2）输出结果保留4位小数。
（3）输入输出格式严格按照样张所示。

*/
#include <iostream>
#include <iomanip>
using namespace std;
int main()
{
   double r;  //r存放底面半径
   double h;  //h存放高
   double v;  //v存放体积
   cout<<"请输入圆锥的底面半径和高："<<endl;
   cin>>r>>h; 

/**********Program**********/
   const double PI = 3.14159;
	v = PI * r * r * h / 3.0;
	cout << "圆锥的体积为" << fixed << setprecision(4) << v << endl;

/**********  End  **********/
   return 0;
}


/*&&164
【编程】求 s = a+aa+aaa+… …+aaa…a的值，其中a是一个数字，如2+22+222+2222。

【要求】a的值和加数个数n，均从键盘获取。要求a属于[1,9],n小于10（如果不满足此条件，
就重新输入）。输出格式参见样张。
【特别提示】
（1）本程序中判断输入数据范围的循环结构用do……while语句，其余循环结构一律使用for语句实现；
（2）使用已定义的变量。
源代码：
*/ 
#include <iostream>
#include <iomanip>
using namespace std;
int main( )
{ 
    int  a = 0,b = 0,n = 0,i,sum = 0;
    do
    {
        cout<<"Please input a:";
        cin>>a;
        cout<<"Please input n:";
        cin>>n;
     }
     while (a > 9 || a <= 0 || n > 9 || n < 0);
     cout<<"Sum=";
     //以下学生答题  
   
/**********Program**********/
	 for (i = 1; i <= n; ++i)
{
    b = b * 10 + a;
    sum += b;

    if (i > 1)
    {
        cout << '+';
    }
    cout << b;
}

/**********  End  **********/
     cout<<endl<<"Sum="<<sum<<endl;
     return 0;
}

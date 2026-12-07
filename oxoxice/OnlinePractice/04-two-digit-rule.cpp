
/*4【编程】输入一个两位整数n=ab（a取值1~9，b取值0~9），按下面规则做输出：
若a和b都是奇数，输出算式：a+b
若a是奇数，b是偶数，输出算式：a-b
若a和b都是偶数，输出算式：a*b
若a是偶数，b是奇数，输出算式：a/b
【特别提示】
（1）使用if-else嵌套语句实现多路分支结构。
（2）使用已定义的变量。
（3）输入输出格式严格按照样张所示。
*/
#include <iostream>
using namespace std;
int main()
{
    int n;
    cout<<"输入一个2位数的整数：";
    cin>>n;

/**********Program**********/
	
	int a=n/10;
	int b=n%10;
	
	if((a%2 !=0)&&(b%2 !=0))
	{
		cout<<a<<"+"<<b<<endl;
	}
	else if((a%2 !=0)&&(b%2==0))
	{
		cout<<a<<"-"<<b<<endl;
	}
	else if((a%2 ==0)&&(b%2==0))
	{
		cout<<a<<"*"<<b<<endl;
	}
	else
	{
		cout<<a<<"/"<<b<<endl;
	}
/**********  End  **********/
    return 0;
}

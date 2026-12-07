
/*&&65【编程】计算股票经纪人的佣金。
 【要求】当股票通过经纪人进行买卖时，经纪人的佣金往往根据股票交易额采用某种变化的
  比例进行计算。下面的表格显示了实际支付给经纪人的佣金的数额：
       股票交易额范围（不考虑输入负数的情况）           佣金费用
       【0，2500）2500美元                              30美元+1.7%
       【2500 ， 6250)美元                              56美元+0.66%
       【6250 ，20000）美元                             76美元+0.34%
       【20000，50000）美元                              100美元+0.22%
       【50000，500000）美元                              155美元+0.11%
        500000美元及其以上                                     255美元+0.09%
    佣金最低不得少于39美元。
下面的程序要求用户输入股票交易额，然后显示出经纪人佣金的数额。
【特别提示】
1、输入输出格式严格参照样张；
2、使用已定义的变量；
3、选择结构使用if-else嵌套语句实现，输出结果保留2位小数。


*/
#include <iostream>
#include<iomanip>
using namespace std;
int main()
{
    float commission, value;
    cout<<"Enter value of trade:";
    cin>>value;

/**********Program**********/
	if(value<2500)
	{
		commission=30+0.017*value;
	}
	else if(value<6250)
	{
		commission=56+0.0066*value;
	}
	else if(value<20000)
	{
		commission=76+0.0034*value;
	}
	else if(value<50000)
	{
		commission=100+0.0022*value;
	}
	else if(value<500000)
	{
		commission=155+0.0011*value;
	}
	else
	{
		commission=255+0.0009*value;
	}

	if(commission<39)
	{
		commission=39;
	}
/**********  End  **********/
 
    cout<<"Commission: $"<<fixed<<setprecision(2)<<commission;       
    return 0;
 }

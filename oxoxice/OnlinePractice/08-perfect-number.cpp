
/*&&161
【编程】编程找出m~n以内（含m和n）的所有完数。
【要求】一个数如果恰好等于它的因子之和，这个数就称为完数。
例如：6的因子为1、2、3。而6=1+2+3，因此6是完数。
输出格式参见样张（每行一个完数和它的因子）。
【特别提示】
（1）本程序中的循环结构一律使用for语句实现；
（2）使用已定义的变量。
源代码：
*/
#include <iostream>
using namespace std;
int main( )
{ 
    int m,s,i,n,a;
    cout<<"Input m and n:";
    cin>>m>>n;
//以下学生答题  
  

/**********Program**********/
	 for(a=m; a<=n; a++)          
    {
        s=0;                     
        for(i=1; i<a; i++)       
            if(a%i==0)
                s=s+i;

        if(s==a)                
        {
            cout<<a<<"=";   
            for(i=1; i<a; i++)   
                if(a%i==0)
                {
                    if(i>1) cout<<"+";  
                    cout<<i;
                }
            cout<<endl;   
        }
    }



/**********  End  **********/
    return 0;
}

//one header of Battle Of Phantom.

#ifndef _NUMBER_H_
#define _NUMBER_H_
//must stdlib.h & time.h

template <typename _T>
_T CJZAPI pow2(const _T& x)
{
	return (x * x);
}

void CJZAPI RefreshRandom(void)
{	//刷新 
	srand((unsigned int)(time(0)));
}
#define RR_RAND 0
#define RR_RAND2 1
int _ra_seed = 0;	//种子
int CJZAPI rand2()	//伪随机数
{
	_ra_seed =  (_ra_seed * 1818999 + 233333) % 65535;
	return _ra_seed;
}
int CJZAPI getseed(void)
{
	return _ra_seed;
}
void CJZAPI srand2(unsigned int _seed)
{
	_ra_seed = _seed;
}
void CJZAPI RefreshRandom2(void)
{	//刷新 
	srand2((unsigned int)time(0));
}
int CJZAPI RandomRange(int Min=0,int Max=32767,bool rchMin=true,bool rchMax=true, UINT mode = RR_RAND)
{ //随机数值区间 
	UINT a;
	if (mode == RR_RAND)
		a = rand();
	else if (mode == RR_RAND2)
		a = rand2();
	
	if(rchMin && rchMax)	//[a,b]
	   return (a%(Max - Min + 1)) + Min;
    else if(rchMin && !rchMax)		//[a,b)
       return (a%(Max - Min)) + Min;
    else if(!rchMin && rchMax)		//(a,b]
       return (a%(Max - Min)) + Min + 1;
    else							//(a,b)
       return (a%(Max - Min - 1)) + Min + 1;
}
double CJZAPI RandomRangeDouble(double _min,double _max,	//min,max
                                bool rchMin=true,bool rchMax=true,	//开/闭 
								UINT uPrec=2	//精度（位数） 
								)
{	//随机小数区间 
	double p_small=pow(10.0f,-int(uPrec));
	int p_big=(int)pow(10,uPrec);
	int l=int(p_big*_min);
	int r=int(p_big*_max);
	int res;
	res=RandomRange(l,r,rchMin,rchMax);
	if(res!=res)	//Windows.h!
		MessageBoxA(NULL,"这个数字有问题！","number.h RandomRangeDouble()",MB_ICONEXCLAMATION);
	return (p_small*(double)res);
 } 
template <typename _T1,typename _T2>
_T1 CJZAPI Varience(_T1 val,_T2 single_offset,UINT mode=RR_RAND)	//波动 
{
	srand(time(NULL));
	val += RandomRange(0 - single_offset,single_offset,true,true,mode);
	return val;
}
template <typename _T>
_T CJZAPI Clamp(_T val,_T min=0,_T max=2147483647)	//限定范围 
{
	if(val < min) val = min;
	else if(val > max) val = max;
	return val;
}
//以下两个会赋值，首参数为引用。 
template <typename _T1,typename _T2>
_T1 CJZAPI VarienceA(_T1& val,_T2 single_offset,UINT mode = RR_RAND)	//波动 
{
	srand(time(NULL));
	val += RandomRange(0 - single_offset,single_offset,true,true,mode);
	return val;
}
template <typename _T>
_T CJZAPI ClampA(_T& val,_T min=0,_T max=2147483647)	//限定范围 
{
	if(val < min) val = min;
	else if(val > max) val = max;
	return val;
}

template <typename _T>
double CJZAPI mean(_T a, _T b)	//算术平均数
{
	return (a + b) / 2.0f;
}

double CJZAPI Distance(int x1,int y1,int x2,int y2)	//两点距离
{
	return sqrt(pow2(x1 - x2) + pow2(y1 - y2));
}

#endif 

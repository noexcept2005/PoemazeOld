//one header of Poemaze.

#ifndef _VERSIONINFO_H_
#define _VERSIONINFO_H_

#define _strcasecmp _stricmp	//人傻了
#ifdef DEVCPP
void localtime_s(struct tm* dst,const time_t* src)
{
	dst = localtime(src);
}
#endif

int CJZAPI GetYear(void) {
	time_t now = time(0);
	tm ltm;
	localtime_s(&ltm, &now);
	return (ltm.tm_year + 1900);
}
int CJZAPI GetMonth(void) {
	time_t now = time(0);
	tm ltm;
	localtime_s(&ltm, &now);
	return (ltm.tm_mon+1);
}/*
int CJZAPI GetDayInYear(void) {
	time_t now = time(0);
	tm *ltm = localtime(&now);
	return (ltm->tm_yday);
}*/
int CJZAPI GetDay(void) {
	time_t now = time(0);
	tm ltm;
	localtime_s(&ltm, &now);
	return (ltm.tm_mday);
}
int CJZAPI GetHour(void) {
	time_t now = time(0);
	tm ltm;
	localtime_s(&ltm, &now);
	return (ltm.tm_hour);
}
/*
int CJZAPI GetHour12(void) {
	int h = GetHour();
	if (h > 12 && h < 24) h -= 12;
	return h;
}*/
int CJZAPI GetMinute(void) {
	time_t now = time(0);
	tm ltm;
	localtime_s(&ltm, &now);
	return (ltm.tm_min);
}
int CJZAPI GetSecond(void) {
	time_t now = time(0);
	tm ltm;
	localtime_s(&ltm, &now);
	return (ltm.tm_sec);
}

LPCSTR CJZAPI ToTimeStr(time_t t)
{	//标准时间  例如 13:14:24 
	tm timer;
	localtime_s(&timer, &t);
	stringstream ss;
      if(timer.tm_hour<10)	ss<<"0";
	ss<<timer.tm_hour<<":";
	  if(timer.tm_min<10)	ss<<"0";
	ss<<timer.tm_min<<":";
	  if(timer.tm_sec<10)	ss<<"0";
	ss<<timer.tm_sec;
	return ss.str().c_str(); 
}
LPCSTR CJZAPI NowTimeStr(void)
{
	return ToTimeStr(time(nullptr));
}

LPCSTR CJZAPI ToDateStr(time_t t)
{	//标准日期  例如 2021/5/15 06:31:25
	tm timer;
	localtime_s(&timer, &t);
	stringstream ss;
	ss<<timer.tm_year+1900<<"/"<<timer.tm_mon+1<<"/"<<timer.tm_mday<<" ";
	  if(timer.tm_hour<10)	ss<<"0";
	ss<<timer.tm_hour<<":";
	  if(timer.tm_min<10)	ss<<"0";
	ss<<timer.tm_min<<":";
	  if(timer.tm_sec<10)	ss<<"0";
	ss<<timer.tm_sec;
	return ss.str().c_str(); 
}
LPCSTR CJZAPI NowDateStr(void)
{
	return ToDateStr(time(nullptr));
}

int CJZAPI MonthStrToInt_Abbr(string Month)
{	//无视大小写   月份字符串转数字 
	if(strcaseequ((char *)Month.c_str(),"Jan"))
        return 1;
    else if(strcaseequ((char *)Month.c_str(),"Feb"))
        return 2;
    else if(strcaseequ((char *)Month.c_str(),"Mar"))
        return 3;
    else if(strcaseequ((char *)Month.c_str(),"Apr"))
        return 4;
    else if(strcaseequ((char *)Month.c_str(),"May"))
        return 5;
    else if(strcaseequ((char *)Month.c_str(),"Jun"))
        return 6;
    else if(strcaseequ((char *)Month.c_str(),"Jul"))
        return 7;
    else if(strcaseequ((char *)Month.c_str(),"Aug"))
        return 8;
    else if(strcaseequ((char *)Month.c_str(),"Sep"))
        return 9;
    else if(strcaseequ((char *)Month.c_str(),"Oct"))
        return 10;
    else if(strcaseequ((char *)Month.c_str(),"Nov"))
        return 11;
    else if(strcaseequ((char *)Month.c_str(),"Dec"))
        return 12;
    else	//缺省 
    	return 0;
}

LPCSTR CJZAPI ToDateStrByDATE(string __it__)
{	//离谱  __DATE__ 一样的格式，例如 May 15 2021
	//转为 20210515 全拼接格式!!! 
	string t=__it__;
	string smonth="[UNKNOWN]";
	for(int i=0;i<t.size();i++)
	{
		if(t.at(i)==' ')
	    {
	    	smonth = t.substr(0,i);
	    	//                 2ndArg:个数 
//	    	MSGPRINT(smonth);
	    	break;
		}
	}
	if(smonth == "[UNKNOWN]")
	{
		throw runtime_error(string("stdcjz.h ToDateStrByDATE ERROR:\n 提取日期字符串中的月份时出错：\n里面压根就没有空格！"));
		return NULL;
	}
	int month = MonthStrToInt_Abbr(smonth);
	int day,year;
	sscanf_s(t.c_str(),"%*s %d %d",&day,&year);	//这个函数特别好用 
	stringstream ss;
	ss<<year; 
	if(month < 10)	ss<<"0";
    ss<<month;
    if(day < 10) ss<<"0";
 	ss<<day;
 	return ss.str().c_str();
}


#define CURRENT_DATE_STR ToDateStrByDATE(__DATE__)

#endif

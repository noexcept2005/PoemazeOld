//one header of Poemaze.

#ifndef _WINDOWFUNC_H_
#define _WINDOWFUNC_H_

#define HWND_CONSOLE GetConsoleWindow()

RECT CJZAPI GetWindowRect(HWND hwnd=HWND_CONSOLE){
	RECT rt;
	GetWindowRect(hwnd,&rt);
	return rt;
}
RECT CJZAPI GetSystemWorkAreaRect(void) //获取工作区矩形 
{
	RECT rt;
	SystemParametersInfo(SPI_GETWORKAREA, 0, &rt, 0);    // 获得工作区大小
	return rt;
}
LONG CJZAPI GetSystemWorkAreaWidth(void)
{
	RECT rt = GetSystemWorkAreaRect();
	return (rt.right - rt.left);
}
LONG CJZAPI GetSystemWorkAreaHeight(void)
{
	RECT rt = GetSystemWorkAreaRect();
	return (rt.bottom - rt.top);
}
LONG CJZAPI GetTitleHeight(HWND hwnd) {
	/*RECT rect, rectClient;
	GetWindowRect(hwnd, &rect);//-得到窗口矩形大小
	//-rect.bottom ：窗口的高度，rect.right ： 窗口的宽度
	GetClientRect(hwnd, &rectClient);//-得到客户区矩形大小
	//-rectClient.bottom ：客户区的高度，rectClient.right ： 客户区的宽度*/

	return GetSystemMetrics(SM_CYCAPTION)
		//+(rect.right-rectClient.right)/2	//不要用这个←，它会把滚动条算上的！！ 
		;
	//从窗口顶部到客户区开始之间的区域高度，是标题栏高度+上边框高度.
}//from http://www.cjjjs.com/article/2015121905342361

POINT CJZAPI GetCursorPos(VOID)
{
	POINT pt;
	GetCursorPos(&pt);
	return pt;
}

LONG CJZAPI GetWindowWidth(HWND hwnd=HWND_CONSOLE){
	RECT rect=GetWindowRect(hwnd);
	return (rect.right - rect.left);
}
LONG CJZAPI GetWindowHeight(HWND hwnd=HWND_CONSOLE){
	RECT rect=GetWindowRect(hwnd);
	return (rect.bottom - rect.top);
}

LONG CJZAPI GetWindowLeft(HWND hwnd=HWND_CONSOLE){
	RECT rect=GetWindowRect(hwnd);
	return rect.left;
}
LONG CJZAPI GetWindowRight(HWND hwnd=HWND_CONSOLE){
	RECT rect=GetWindowRect(hwnd);
	return rect.right;
}
LONG CJZAPI GetWindowTop(HWND hwnd=HWND_CONSOLE){
	RECT rect=GetWindowRect(hwnd);
	return rect.top;
}
LONG CJZAPI GetWindowBottom(HWND hwnd=HWND_CONSOLE){
	RECT rect=GetWindowRect(hwnd);
	return rect.bottom;
}
#define MOUSE_POS_TIP_PRETEXT "鼠标坐标："
#define MOUSE_COORD_TIP_PRETEXT MOUSE_POS_TIP_PRETEXT
#define MOUSE_POS_TIP_TITLE "鼠标坐标提示"
#define MOUSE_COORD_TIP_TITLE MOUSE_POS_TIP_TITLE

INT CJZAPI MousePosTip(int mx,int my,HWND hwnd=NULL)
{
	if(mx < 0 || my < 0)
		return -1;
	char txt[32];
	sprintf_s(txt,"%s X= %d Y= %d .",MOUSE_POS_TIP_PRETEXT,mx,my);
	MessageBox(hwnd,txt,MOUSE_POS_TIP_TITLE,MB_ICONEXCLAMATION|MB_OK);
	return 0;
}
#define MouseCoordTip MousePosTip //兼容 
#define MouseMsgTip MousePosTip

#endif 

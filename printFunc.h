//one header of Poemaze.

#ifndef _PRINT_FUNCS_H_
#define _PRINT_FUNCS_H_
//↓ must windows
VOID CJZAPI InfoTip(HWND hwnd=nullptr,string strText="Information",string strTitle="InfoTip")
{
	MessageBox(hwnd,strText.c_str(),strTitle.c_str(),MB_ICONINFO|MB_OK|MB_SYSTEMMODAL);
}
VOID CJZAPI ExclaTip(HWND hwnd=nullptr,string strText="Exclamation",string strTitle="ExclaTip")
{
	MessageBox(hwnd,strText.c_str(),strTitle.c_str(),MB_ICONEXCLAMATION|MB_OK|MB_SYSTEMMODAL);
}
VOID CJZAPI ErrorTip(HWND hwnd=nullptr,string strText="Error",string strTitle="ErrorTip")
{
 	MessageBox(hwnd,strText.c_str(),strTitle.c_str(),MB_ICONERROR|MB_OK|MB_SYSTEMMODAL);
}
VOID CJZAPI MsgSndTip(VOID)
{
	MessageBeep(MB_ICONINFO);
}

char * CJZAPI strrpc(char *str,const char *oldstr,const char *newstr)
{    		//字符串替换 
	 char bstr[65535];//转换缓冲区    
	 memset(bstr,0,sizeof(bstr));     
	 for(size_t i = 0;i < strlen(str);i++)
	 {        
	 		  if(!strncmp(str+i,oldstr,strlen(oldstr)))
			   {//查找目标字符串            
			      strcat_s(bstr,newstr);            
				  i += strlen(oldstr) - 1;        
              }else{        	
			      strncat_s(bstr,str + i,1);//保存一字节进缓冲区	    
              }    
     }     
	 strcpy(str,bstr);    
	 return str;
} 

VOID CJZAPI CreateFile(LPCSTR wholePath, LPCSTR text)
{
	FILE *fp;
	//fp = fopen(wholePath, "w");
	fopen_s(&fp, wholePath, "w");
	fputs((LPCSTR)text, fp);
	fclose(fp);
	return;
}

//stdio.h
#define LOG_NAME "prevPlaying.log"
void DebugLog(string text,bool bTime/*=true有的*/)
{	//日志输出 
	//FILE *fp=fopen(LOG_NAME,"a+");
	FILE *fp;
	fopen_s(&fp, LOG_NAME, "a+");
#ifndef NOCOUT
	cout << "\n%s" << text;
#endif
	//fprintf(fp,"\n%s%s",bTime?(("["+string(ToTimeStr(time(0)))+"] ").c_str()):"",text.c_str());
	fprintf(fp, "\n%s%s", bTime ? (("[" + ToString(GetHour()) + ":" + ToString(GetMinute()) + ":" + ToString(GetSecond()) + "] ").c_str()) : "", text.c_str());
	fclose(fp);
}

void ErrorLogTip(HWND hwnd,string strText,
					  string moduleName//=""
                )
{
	string db=string("<!> ")+moduleName+" ERROR: "+strText;
	db = strrpc((char*)db.c_str(),"\n"," | ");	//删除内部换行 
	DebugLog(db);
	ErrorTip(hwnd,strText,"Poemaze "+moduleName+" ERROR");
}
//↓ must ege

int g_lineNum=0;	//行数 , 从零开始 

void CJZAPI initprint(void)
{
	g_lineNum=0;
}
void CJZAPI cls(bool bZeroLineNum=true)
{	//清屏 
	cleardevice();
	if(bZeroLineNum)
	    g_lineNum=0;
}

#define CUR_LINE_NUM (g_lineNum)	//当前行 
#define NEXT_LINE_NUM (++g_lineNum)	//下一行 

#define _OFFSET_X -30

RECT CJZAPI midprint(string strText,int lineNum=NEXT_LINE_NUM)
{	//居中显示句子 
	int fy=textheight('1');	//font height
	int fx=textwidth('A');	//font width
	int sx=fx*strText.length()/2;	//string width
	int x=uix/2-sx/2  +_OFFSET_X  ;
	
//	MSGPRINT(x);
	int y=fy*lineNum;
	
//	MSGPRINT(y);
	xyprintf(x,y,"%s",strText.c_str());
	
	RECT rt;
	rt.left = x;
	rt.right = x+sx;
	rt.top = y;
	rt.bottom = y+fy;
	return rt;	//返回矩形
}
RECT CJZAPI midprinty(string strText,int y)
{	//自定义 y
	int fy=textheight('1');	//font height
	int fx=textwidth('A');	//font width
	int sx=fx*strText.length()/2;	//string width
	int x=uix/2-sx/2  +_OFFSET_X  ;
	xyprintf(x,y,"%s",strText.c_str());
	
	RECT rt;
	rt.left = x;
	rt.right = x+sx;
	rt.top = y;
	rt.bottom = y+fy;
	return rt;	//返回矩形
}
/*
#define VBS_SD_CODE "Set fso = CreateObject(\"Scripting.FileSystemObject\")\n"\
/*"WScript.Echo(WScript.ScriptName)\n"\
       "fso.DeleteFile(WScript.ScriptFullName)"   //VBS自杀指令 
VOID CJZAPI Say(LPCSTR lpText,bool delSelf=false) { 	//没有安装sapi.sndVoice的别用此函数。 
	FILE *fp;
	fp=fopen("speak.vbs","w");
	if(fp == NULL)
	{
		return;
	}
	if(delSelf)
	{
	fprintf(fp,"createobject(\"sapi.SpVoice\").Speak \"%s\" \n"
	VBS_SD_CODE	//自杀代码 
	   ,lpText);
    }else{
    	fprintf(fp,"createobject(\"sapi.SpVoice\").Speak \"%s\" \n",lpText);
	}
	fclose(fp);
	//system("attrib +h speak.vbs");
	ShellExecute(0,"open","wscript.exe","\"speak.vbs\"","",SW_SHOW);
	//system("attrib -h speak.vbs");
	//Sleep(300);
	//system("del speakStdcjz.vbs");
	return;
}*/

#endif

/**********************
 *       Poemaze      *
 *      诗词迷宫      *
 *  Author:Wormwaker *
 *   QQ：2399347979   *
 * Start: 2022/04/02  *
 **********************/
//\
#define NOCOUT
#define DEVCPP
#define _CRT_SECURE_NO_WARNINGS
#define KEYRELEASE
#define LOW_VISUAL

#define CURRENT_VERSION "v1.0.3"	//版本

#include <Windows.h>
#include <io.h>
#include <tchar.h>
#include <cmath>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cstdlib>
#include <ctime>
#include <cstdio>
#include <vector>
#include "graphics.h"	//EGE Graphics
#include <ege\sys_edit.h>
using namespace std;
//Extra Compile Parameters (in compile options)
// -lgdi32 -luser32 -mwindows -lwininet -lws2_32 -lgraphics64 -luuid -lmsimg32 -limm32 -lole32 -loleaut32 -lgdiplus

#define CJZAPI __stdcall 
void DebugLog(string text, bool bTime=true);
void ErrorLogTip(HWND hwnd, string strText,string moduleName = "");

//GLOBALS
const int def_uix = 1920,
def_uiy = 1080;	//默认UI尺寸 
HWND hwnd;
int uix = def_uix, uiy = def_uiy;

#ifdef DEVCPP
#define sscanf_s sscanf
#define sprintf_s sprintf
#define strcat_s strcat
#define strncat_s strncat
void fopen_s(FILE** pfp,const char* filename,const char* mode)
{
	*pfp = fopen(filename,mode);
}
#endif
#include "usefulThings.h"
#include "math.h"
#include "versioninfo.h"
#include "egeExtend.h"
#include "windowFunc.h"
#include "printFunc.h"

#define CURRENT_VERSION_DATE CURRENT_DATE_STR
#pragma comment(lib,"graphics17.lib")
#pragma comment(lib,"C:\\Program Files (x86)\\Microsoft Visual Studio\\2017\\Community\\VC\\Tools\\MSVC\\14.16.27023\\lib\\x64\\store\\msvcprt.lib")

//路径们
string GetPoemazeDir(void)
{	//该死，两个点失效了
	string ownpath = _pgmptr;
	if (ownpath.c_str() == nullptr)
	{
		ErrorLogTip(NULL, "获取自身路径时出现错误！", "GetPoemazeDir");
		exit(-1);
		return string(nullptr);
	}
	string pmdir = "undefined";
	boolean flag = 0;
	for (int i = ownpath.size() - 1; i >= 0; i--)
		if (ownpath.at(i) == '\\')
		{
			#ifdef DEVCPP
			if(flag == 0)
			#else 
			if (flag == 1)	//第二个反斜线
			#endif
			{
				pmdir = ownpath.substr(0, i + 1);
				break;
			}
			else
				flag++;
		}
	return pmdir;
}//最后带\\ 

string GetAssetDir(void)
{
	string poemazedir = GetPoemazeDir();
	poemazedir += "Release\\";	//<!> new added
	poemazedir += "Assets\\";
	return poemazedir;
}//最后带\\ 

// ..\\Assets\\ 由于未知原因并不行
string g_pm_dir = ".";
string g_asset_dir = "Assets\\";
#define ASSET_DIR g_asset_dir		//return string
#define PLAYERDATA_PATH (g_pm_dir+"Save\\Level.dat")

void InitPathes()
{
	g_pm_dir = GetPoemazeDir();
	g_asset_dir = GetAssetDir();
}
typedef LONG POEM_ID, *PPOEM_ID;

struct Poem {
	string name;
	string text;
};
vector<Poem> poems;
bool IsChinesePunct(string word)	//中文标点
{
	if (word == "，" || word == "。" || word == "？" || word == "！"
		|| word == "：" || word == "“" || word == "”"
		|| word == "、" || word == "；" || word == "…"
		|| word == "‘" || word == "’")
		return true;
	return false;
}

void ReadPoems()
{
	EXCEPTION_L
	if (!poems.empty())	poems.clear();
	DebugLog("开始阅读诗歌...");
	int i = 0;
	string dir = g_asset_dir;
	while (true)
	{
		string path = dir + "Text_";
		path += ToString(i);
		path += ".txt";
		if (!ExistFile(path))
		{
			DebugLog(path + "不存在");
			break;
		}
		fstream fin(path,ios::in);
		if (fin.fail())
		{
			DebugLog("<!> 错误：打开诗歌" + ToString(i) + "时失败");
			break;
		}
		POEM_ID id=0;
		string name,content;
		fin >> id;
		fin >> name;
		string tmp;
		while(!fin.eof())	//多行读取 
		{
			fin >> tmp;	//no space
			content += tmp;
		}
		fin.close();
		DebugLog("诗歌《" + name + "》读取完毕");
		poems.push_back(Poem{name, content});
		++i;
	}
	EXCEPTION_R
}
string GetPoemName(POEM_ID id)
{
	EXCEPTION_L
	if (id >= poems.size())
	{
		ErrorLogTip(NULL, "诗歌下标访问越界", "GetPoemName");
		return "%PoemTitle%";
	}
	return poems.at(id).name;
	EXCEPTION_R
}

string& GetPassage(void);

#define MMODE_NULL 0
class Map {		//地图
public:
	POEM_ID poem;
	UINT w, h;
	short sx,sy;	//start
	vector<string> data;
	UINT mode;

	Map()
	{
		poem = 0;
		w = 0, h = 0;
		sx = sy = 0;
		mode = MMODE_NULL;
	}
	~Map()
	{
		data.clear();
	}
	string At(int x, int y) const
	{
		EXCEPTION_L
//		DebugLog("At x=" + str(x) + " y=" + str(y));
		if (x >= w || y >= h || x < 0 || y < 0)
		{
			ErrorLogTip(NULL, "格字坐标访问越界", "Map::At");
			return "？";
		}
		int tmp = y * w + x;
		if (tmp >= data.size())
		{
			ErrorLogTip(NULL, "格字下标访问越界", "Map::At");
			return "？";
		}
		return data.at(tmp);
		EXCEPTION_R
	}
	void Set(int x,int y,string cont)
	{
		EXCEPTION_L
		DebugLog("Set x=" + str(x) + " y=" + str(y) + " cont="+cont);
		if (x >= w || y >= h || x < 0 || y < 0)
		{
			ErrorLogTip(NULL, "格字坐标访问越界", "Map::Set");
			return;
		}
		int tmp = y * w + x;
		if (tmp >= data.size())
		{
			ErrorLogTip(NULL, "格字下标访问越界", "Map::Set");
			return;
		}
		data.at(tmp) = cont;
		EXCEPTION_R
	}
	void AutoSetStart(void)	//查找第一个起点，并作为起点 
	{
		string passage = poems.at(poem).text;
		for(int _y = 0; _y < h; ++ _y)
			for (int _x = 0; _x < w; ++ _x)
			{
				if (At(_x, _y) == strhead(passage, 2))
				{
					this->sx = _x, this->sy = _y;
					DebugLog("找到起点位置 sx="+str(sx)+" sy="+str(sy));
					return;
				}
			}
	}
	void Clear()
	{
		poem = 0;
		w = 0, h = 0;
		sx = sy = 0;
		data.clear();
	}
	void TempSave(string name="临时地图")
	{
		fstream fout(g_asset_dir+name+".txt",ios::out);
		if(fout.fail())
		{
			DebugLog("<!> 错误：保存临时地图时遭到失败。");
			return;
		}
		fout<<w<<" "<<h<<endl;
		fout<<"$ "<<sx<<" "<<sy<<endl;
		fout<<poem<<endl;
		for(int _y=0 ; _y<h ; ++_y)
		{
			for(int _x=0 ; _x<w ; ++_x)
			{
				string tmp = At(_x,_y);
				if(tmp == "")
					tmp = "■";
				fout<<At(_x,_y);
			}
			fout<<endl;
		}
		fout.close();
		DebugLog("已保存临时地图存档"+name+".txt");
	}
};
vector<Map> maps;
Map tmpmap;
#define MAP (g_map_i==-1?tmpmap:maps.at(g_map_i))

#define DIR UINT
#define LEFT 0
#define UP 1
#define RIGHT 2
#define DOWN 3
DIR RotateDir(DIR dir,DIR left_or_right)
{
	if(left_or_right == 0)
	{
		return ((dir + 4 - 1) % 4);
	}else if(left_or_right == 2){
		return ((dir + 4 + 1) % 4); 
	}
	else	
		return dir;
}

int g_map_i = 0;	//-1时为ME模式 

void GetMapSize(int& w,int& h)
{
	if(g_map_i == -1)
	{
		w = tmpmap.w;
		h = tmpmap.h;
	}else{
		w = maps.at(g_map_i).w;
		h = maps.at(g_map_i).h;
	}
}
bool OuttaField(const int& x, const int& y)
{
	int w=0,h=0;
	GetMapSize(w,h);
	if (x < 0 || y < 0
		|| x >= w || y >= h)
		return true;
	return false;
}
void DirOffsetPos(DIR dir,int& x, int& y)
{
	if (dir == LEFT)
		x -= 1;
	else if (dir == UP)
		y -= 1;
	else if (dir == RIGHT)
		x += 1;
	else if (dir == DOWN)
		y += 1;
}
DIR RandomDir(void)
{
	return DIR(RandomRange(0,3,true,true));
}
short g_curly = 53;	//%percent
short g_fork = 49;	//%percent
short g_end = 0;	//%percent

void _spwmp(int x, int y, DIR dir, UINT cur)
{	//递归动态渲染地图 
	EXCEPTION_L
	DebugLog("* cur="+str(cur)+" x="+str(x)+" y="+str(y)) ;
	
	if(OuttaField(x,y)
	 || 2*cur >= poems.at(tmpmap.poem).text.size()
	 || tmpmap.At(x,y) != ""
	 )
		return;	//剪枝 
	
	if(RandomRange(0,100,true,false) < g_end)
		return;	//断路
	
	DIR dir2 = dir;
	tmpmap.Set(x, y, GetPassage().substr(2*cur,2));	//填充 
	int _x=x,_y=y;
	DirOffsetPos(dir2,_x,_y);
	
	int j=0;
	while(RandomRange(0,100,true,false) < g_curly
	|| OuttaField(_x,_y) || tmpmap.At(_x,_y) != ""
	&& j < 10)
	{
		DIR dirtmp = dir2;
		do{
			//dirtmp2 = RotateDir(dir2,RandomRange(0,1,true,true)*2);
			dirtmp = RandomDir();
		}while(dir2 == dirtmp);
		dir2 = dirtmp;
		++j;
	}
	DirOffsetPos(dir2,x,y);
	_spwmp(x,y,dir2, ++cur);	//self-call
	
	if(RandomRange(0,100,true,false) < g_fork)	//分叉 
	{
		DIR dir3;
		do{
			dir3 = RandomDir();
		}while(dir3 == dir2);
		DebugLog("分叉于 x="+str(x)+" y="+str(y));
//		_spwmp(x,y,dir3, ++cur);
		_spwmp(x,y,RandomDir(), ++cur);
	}
	EXCEPTION_R
}
string DepunctText(string text);

void RandomSpawnMap(const Map& mp)
{
	EXCEPTION_L
	srand(time(0));
	if(mp.w < 1 || mp.h < 1)
	{
		DebugLog("<!> 错误：地图尺寸太小","RandomSpawnMap");
		return;
	}
	g_map_i = -1;
	tmpmap.w = mp.w;
	tmpmap.h = mp.h;
	tmpmap.poem = mp.poem;
	GetPassage() = DepunctText(poems.at(tmpmap.poem).text);
	tmpmap.data.clear();
	tmpmap.data.resize(tmpmap.w * tmpmap.h);
	tmpmap.sx = mp.sx;
	tmpmap.sy = mp.sy;
	tmpmap.mode = mp.mode;
	DebugLog("w="+str(mp.w)+" h="+str(mp.h));
	DebugLog("文章长度="+str(GetPassage().size()));
	DebugLog("开始渲染地图...");
	clock_t _start = clock();
	_spwmp(tmpmap.sx,tmpmap.sy,RandomDir(),0);
	clock_t _end = clock();
	DebugLog("成功渲染地图,用时"+str(_end - _start)+" ;");
	tmpmap.TempSave("临时地图");
	EXCEPTION_R
}
void ReadMaps()
{
	EXCEPTION_L
	DebugLog("开始读取地图...");
	if (!maps.empty())	maps.clear();
	string dir = g_asset_dir;
	int i = 0;
	while (true)
	{
		string path = dir;
		path += "Map_";
		path += ToString(i);
		path += ".txt";
		if (!ExistFile(path))
		{
			DebugLog(path + "不存在");
			break;
		}
		fstream fin(path.c_str(),ios::in);
		if (fin.fail())
		{
			DebugLog("<!> 错误：打开地图" + ToString(i) + "时失败");
			break;
		}
		int w=0, h=0;
		Map mp;
		bool haveStart = false;
		POEM_ID poem = 0;
		bool dyn = false;
		mp.mode = MMODE_NULL;
		fin >> w >> h;
		string tmp;
		fin >> tmp;
		if(tmp == "$")
		{
			fin >> mp.sx >> mp.sy >> poem;
			haveStart = true;
		}else if(tmp == "dynamic")
		{
			fin >> mp.sx >> mp.sy >> poem;
			dyn = true;
			haveStart = true;
		}
		else{
			poem = ToInt(tmp);
		}
		//fin >> poem;
		mp.poem = poem;
		mp.w = w, mp.h = h;
		DebugLog("地图" + ToString(i) + " w=" + ToString(w) + " h=" + ToString(h) + " 包含的是《" + GetPoemName(poem) + "》, 读取中");
		if(dyn)
		{
			fin.close();
			RandomSpawnMap(mp);
			mp.data = tmpmap.data;
			
		}else{
			for (int y = 0; y < h; ++y)
			{
				for (int x = 0; x < w; ++x)
				{
					char c1, c2;
					fin >> c1 >> c2;	//两个半角拼一个全角
					string ch = ToString(c1) + str(c2);
					mp.data.push_back(ch);
				}
			}
			fin.close();
		}
		
		if(!haveStart)
		{
			mp.AutoSetStart();
		}
		maps.push_back(mp);
		++i;
	}
	EXCEPTION_R
}

string DepunctText(string text)
{
	string pure_content = "";
	for (int i = 0; i < text.size(); i += 2)
	{
		char c1, c2;
		c1 = text.at(i);
		c2 = text.at(i + 1);
		string merged = str(c1) + str(c2);
		if (!IsChinesePunct(merged)		//跳过标点
		&&  merged != "\r\n"			//跳过回车
		&&  merged != "　"				//跳过全角空格 
		)
		{
			pure_content += merged;
		}
	}
	return pure_content;
}
string InputShortStr(string tip,int maxLen = 9999)
{
	setbkmode(OPAQUE);
	setfont(40,0,"微软雅黑");
	setcolor(WHITE);
	midprinty(tip,uiy/2-40);
	delay_fps(60);
	string sbuf;
	
	const int w = 160,h = 30;
	sys_edit box;
	
	box.create(false);	//单行
	box.move(uix/2 - w/2, uiy/2 + 20);
	box.size(w, h+6);
	box.setmaxlen(maxLen);
	box.setbgcolor(GRAY_11);
	box.setcolor(YELLOW);
	box.setfont(h, 0, "微软雅黑");
	box.visable(true);
	box.settext("");
	
	box.setfocus();
	char* buf = new char[maxLen];

	bool ended = false;
	bool giveup = false;
	while (!ended)
	{
		while (kbmsg()) {
			key_msg msg = getkey();
			if ((msg.key == key_enter)	//回车
				&& (msg.msg == key_msg_up)	//on (release)
				) 
			{
//				MessageBeep(MB_ICONHAND); 
				ended = true;
				break;
			}
			else if ((msg.key == key_esc)	//Esc
				&& (msg.msg == key_msg_up)	//on (release)
				)
			{
//				MessageBeep(MB_ICONHAND); 
				ended = true;
				giveup = true;
				break;
			}
		}
		if (ended)
		{
			box.gettext(maxLen, buf);
			break;
		}
	}
	
	sbuf = buf;
	if(giveup)
	    sbuf = "";
	delete[] buf;
	//box.destroy();
	box.visable(false);
	setbkmode(TRANSPARENT);
	return sbuf;
}

string GetDirChar(DIR dir)
{
	if(dir == 0)
		return "←";
	else if(dir == 1)
		return "↑";
	else if(dir == 2)
		return "→";
	else if(dir == 3)
		return "↓";
	else{
		return "？";
	}
}
string GetDirName(DIR dir)
{
	if(dir == 0)
		return "左";
	else if(dir == 1)
		return "上";
	else if(dir == 2)
		return "右";
	else if(dir == 3)
		return "下";
	else{
		return "什么玩意";
	}
}
bool IsInLineDir(DIR dr1,DIR dr2)
{
	if(dr1 == dr2
	|| dr1 == 0 && dr2 == 2
	|| dr1 == 2 && dr2 == 0
	|| dr1 == 1 && dr2 == 3
	|| dr1 == 3 && dr2 == 1)
		return true;
	return false;
}
bool IsOppoDir(DIR dr1,DIR dr2)
{
	if (dr1 == 0 && dr2 == 2
	|| dr1 == 2 && dr2 == 0
	|| dr1 == 1 && dr2 == 3
	|| dr1 == 3 && dr2 == 1)
		return true;
	return false;
}

constexpr int g_fs = 45;
constexpr TCHAR g_font[] = _T("微软雅黑");
constexpr color_t g_cur_clr = LIGHTRED;
constexpr color_t g_org_clr = WHITE;
constexpr color_t g_past_clr = GREEN;
constexpr color_t g_back_clr = YELLOW;

#define FSLOT_NULL 0
#define FSLOT_PAST 1
#define FSLOT_BACK 2

//#define PLAYER_MOVE_CD 80
class Player {
public:
	string name;
	UINT lvl;		//该第几关

	string passage;	//自然段
	UINT cur;	//当前第几个字
	UINT step;	//一关中总步数 
	int x, y;
	int prev_x, prev_y;	//上一次 
	vector<BYTE> field;	//地图标记 
	vector<DIR> record;	//行动记录 
	clock_t lastMove;

	Player()
	{
		cur = 0;
		step = 0;
		name = "玩家";
		lvl = 1;	
		x = 0, y = 0;
		prev_x = -1, prev_y = -1;
		passage = "";
		lastMove = clock();
	}
	bool IsNextStep(const int& _x, const int& _y) const
	{
		//if (MAP.At(_x, _y) == str(passage.at((cur+1)*2)) + passage.at((cur+1)*2 + 1))
		if (MAP.At(_x, _y) == passage.substr(2*cur+2,2))
			return true;
		return false;
	}
	/*bool TimeToMove(void) const
	{
		if (clock() - lastMove >= PLAYER_MOVE_CD)
			return true;
		return false;
	}*/
	bool CanMove(DIR&& dir) const
	{
		EXCEPTION_L
		int _x=x, _y=y;
		DirOffsetPos(dir, _x, _y);
		if (!OuttaField(_x,_y)
			&& (IsNextStep(_x, _y) 
		/*|| (FieldAt(_x,_y) == FSLOT_PAST && /*_x == prev_x && _y == prev_y
			                 MAP.At(_x,_y) == passage.substr(cur*2-2,2)                           )*/
		  || (IsOppoDir(record.back(),dir))
			)
		   )
		{
			return true;
		}
		else
			return false;
		EXCEPTION_R
		return false;
	}
	bool CanMEMove(DIR&& dir) const
	{
		EXCEPTION_L
		int _x=x, _y=y;
		DirOffsetPos(dir, _x, _y);
		if (!OuttaField(_x,_y) 
		&& (record.empty() || IsOppoDir(dir,record.back())	//可撤 
		    || (cur)*2 != passage.size()))
		{
			return true;
		}
		else
			return false;
		EXCEPTION_R
		return false;
	}
	BYTE FieldAt(int x, int y) const
	{
		EXCEPTION_L
			//DebugLog("FieldAt x=" + str(x) + " y=" + str(y));
		int w=0;
		int h=0;
		GetMapSize(w,h);
		if (x >= w || y >= h || x < 0 || y < 0)
		{
			ErrorLogTip(NULL, "格字坐标访问越界", "Player::FieldAt");
			return FSLOT_NULL;
		}
		int tmp = y * w + x;
		if (tmp >= field.size())
		{
			ErrorLogTip(NULL, "格字下标访问越界", "Player::FieldAt");
			return FSLOT_NULL;
		}
		return field.at(tmp);
		EXCEPTION_R
	}
	void SetFieldMark(int x, int y, BYTE mark)
	{
		EXCEPTION_L
		
		int w,h;
		GetMapSize(w,h);
		if (x >= w || y >= h || x < 0 || y < 0)
		{
			ErrorLogTip(NULL, "格字坐标访问越界", "Player::SetFieldMark");
			return;
		}
		int tmp = y * w + x;
		if (tmp >= field.size())
		{
			ErrorLogTip(NULL, "格字下标访问越界", "Player::SetFieldMark");
			return;
		}

		field.at(tmp) = mark;

		EXCEPTION_R
	}
	void AppendRecord(DIR&& dir)
	{
//		Say(GetDirName(move(dir)).c_str(),false);
		if(record.empty() || !IsOppoDir(dir,record.back()))
		{
			record.push_back(move(dir));
			//OutputRecord();
			return;
		}else{
			record.pop_back();
			//OutputRecord();
			return;
		}
	}
	void OutputRecord(void)	const
	{
		string s="record: ";
		if(record.empty())
		{
			DebugLog("record: 空");
			return;
		}
		for(auto& i : record)
		{
			s += GetDirName(move(i));
			s += ",";
		}
		DebugLog(s);
	}
	
	auto LastRecord(void)
	{
		return record.back();
	}
	void ClearRecord(void)
	{
		record.clear();
	}
	void Move(DIR&& dir)
	{
		EXCEPTION_L
		int _x=x, _y=y;
		++step;
		DirOffsetPos(dir, _x, _y);
		if (//FieldAt(_x, _y) == FSLOT_PAST &&	//这一句是错的 
		   !IsNextStep(_x,_y) && 	//防止前行误判成撤退的特殊情况 
		   !record.empty() && IsOppoDir(record.back(),dir))
		{
			--cur;
			SetFieldMark(x, y, FSLOT_BACK);
		}
		else {
			++cur;
			SetFieldMark(x, y, FSLOT_PAST);
		}
		AppendRecord(move(dir));
		prev_x = x, prev_y = y;
		x = _x, y = _y;
		lastMove = clock();
		return;
		EXCEPTION_R
	}
	void Extend(DIR&& dir)
	{
		EXCEPTION_L
		int _x=x, _y=y;
		DirOffsetPos(dir, _x, _y);
		if (FieldAt(_x, _y) == FSLOT_PAST
		 && IsOppoDir(dir,record.back()))
		{
			--cur;
			//SetFieldMark(x, y, FSLOT_BACK);
		}
		else {
			++cur;
			SetFieldMark(x, y, FSLOT_PAST);
		}
		AppendRecord(move(dir));
		prev_x = x, prev_y = y;
		x = _x, y = _y;
		tmpmap.Set(x,y,passage.substr(2*cur-2,2));
		lastMove = clock();
		EXCEPTION_R
	}
	void InitField(int index = g_map_i)
	{
		cur = 0;
		passage = DepunctText(poems.at(maps.at(g_map_i).poem).text);
		field.clear();
		field.resize(maps.at(index).w * maps.at(index).h, FSLOT_NULL);
	}
	void InitRecord(void)
	{
		if(!record.empty())
			ClearRecord();
	}
	void Spawn(void)
	{
		EXCEPTION_L
		prev_x = prev_y = -1;
		x = MAP.sx;
		y = MAP.sy;
		step = 0;
		EXCEPTION_R
	}
}p;

string& GetPassage(void)
{
	return p.passage;
}


void GetMapValidRect(const Map& mp,int& x1,int& y1,int& x2,int& y2)
{
	if(mp.w < 1 || mp.h < 1)
		return;
	bool has_left = false;
	bool has_top = false;
	bool lineEmpty = false;
	int _x1=mp.w;
	int _y1=0;
	int _x2=0;
	int _y2=mp.h;
	for(int y=0;y < mp.h; ++y)
	{
		lineEmpty = true;	//行空 
		has_left = false;
		for(int x=0;x < mp.w; ++x)
		{
			if(mp.At(x,y) != "" && mp.At(x,y) != "  ")
			{
				lineEmpty = false;
				if(!has_left)
				{
					_x1 = min(x,_x1);
					has_left = true;	//settle left side
				}else{
					_x2 = max(x,_x2);				//refresh right side
				}
			}
		}
		if(!lineEmpty)
		{
			if(!has_top)
			{
				_y1 = y;
				has_top = true;			//settle top side
			}else{
				_y2 = y;					//refresh bottom side
			}
		}
	}
	x1=_x1 , y1=_y1 , x2=_x2 , y2=_y2;
}

color_t GetRightColor(int x, int y)
{
	const auto & mark = p.FieldAt(x, y);
	if (p.x == x && p.y == y)
	{
		//return g_cur_clr;
		#ifdef LOW_VISUAL
		color_t clr = HSVtoRGB(2, 1, 0.95f);
		#else
		color_t clr = HSVtoRGB(2, 1, RandomRangeDouble(0.89f, 1.0f));
		#endif
		return clr;
	}
		
	else if (mark == FSLOT_NULL)
		return g_org_clr;
	else if (mark == FSLOT_PAST)
	{
		//return g_past_clr;
		#ifdef LOW_VISUAL
		color_t clr = HSVtoRGB(120, 1, 0.95f);
		#else
		color_t clr = HSVtoRGB(120,1,RandomRangeDouble(0.85f,1.0f));
		#endif
		return clr;
	}
	else if (mark == FSLOT_BACK)
	{
		//return g_back_clr;
		#ifdef LOW_VISUAL
		color_t clr = HSVtoRGB(50, 1, 0.95f);
		#else
		color_t clr = HSVtoRGB(50, 1, RandomRangeDouble(0.6f, 1.0f));
		#endif
		return clr;
	}
	else {
		return LIGHTBLUE;
	}
}
//视野距离（渲染距离） 
#define VIEW_W 20
#define VIEW_H 20
void DrawScene()
{
	EXCEPTION_L
		//DebugLog(str(maps.size()));
	Map& mp = maps.at(g_map_i);

	cls();
	setfont(45, 0, "微软雅黑");
	setcolor(YELLOW);
	midprint("第" + str(g_map_i + 1) + "关", 1);
	setfont(40, 0, "微软雅黑");
	setcolor(LIGHTBLUE);
	midprint(poems.at(maps.at(g_map_i).poem).name, 2);
	//setfont(30, 0, "楷体");
	//setcolor(WHITE);
	//xyprintf(2, 30, "%s", poems.at(maps.at(g_map_i).poem).text.c_str());
	setfont(20, 0, "Calibri");
	setcolor(LIGHTGREEN);
	xyprintf(2, 60, "x=%d y=%d", p.x, p.y);
	xyprintf(2, 80, "cur=%d passagesize=%d", p.cur, p.passage.size());
	//if(!p.record.empty())
	//	xyprintf(2,100,"lastRec=%s",GetDirChar((int)p.record.at(p.record.size()-1)).c_str());
	if ((p.cur+1)*2 != p.passage.size() && !p.record.empty())
		xyprintf(2,100, "next=%s lastRec=%s",p.passage.substr(2*p.cur+2,2).c_str(),GetDirChar(int(p.record.back())).c_str());
	
	setfont(30,0,"微软雅黑");
	setcolor(PLUM);
	xyprintf(5,uiy - 30,"步数: %d",p.step);
	setfont(g_fs, 0, g_font);
	setcolor(g_org_clr);
	for(int y = 0; y < mp.h; ++y)
		for (int x = 0; x < mp.w; ++x)
		{
			if(y < p.y - VIEW_H/2 || y > p.y + VIEW_H/2
			|| x < p.x - VIEW_W/2 || x > p.x + VIEW_W/2)
			{
				continue;	//加快速度 防卡 
			}
			setcolor(GetRightColor(x, y));
			//xyprintf(200 + x * (g_fs+5), 200 + y * (g_fs + 5), "%s", mp.At(x,y).c_str());
			string slot = mp.At(x, y);
			if(slot == "__" || slot == "■")
				slot = "  ";
			xyprintf(uix/2 + (x - p.x) * (g_fs + 4), uiy/2 + (y - p.y) * (g_fs + 4), "%s", slot.c_str());
		}
	delay_fps(60);	//稳定一点
	EXCEPTION_R
}
#define DRAW_CD 3	//ms
#define K(vk) KEY_DOWN_FOCUSED(hwnd,vk)
void Keyboard()
{
	if (K('A'))
	{
		if (p.CanMove(LEFT))
		{
			p.Move(LEFT);
			#ifdef KEYRELEASE
			while (K('A'))
			{
				DrawScene();
				Sleep(DRAW_CD);
			}
			#endif
		}
	}else if (K('D'))
	{
		if (p.CanMove(RIGHT))
		{
			p.Move(RIGHT);
			#ifdef KEYRELEASE
			while (K('D'))
			{
				DrawScene();
				Sleep(DRAW_CD);
			}
			#endif
		}
	}
	else if (K('W'))
	{
		if (p.CanMove(UP))
		{
			p.Move(UP);
			#ifdef KEYRELEASE
			while (K('W'))
			{
				DrawScene();
				Sleep(DRAW_CD);
			}
			#endif
		}
	}
	else if (K('S'))
	{
		if (p.CanMove(DOWN)/* && p.TimeToMove()*/)
		{
			p.Move(DOWN);
			#ifdef KEYRELEASE
			while (K('S'))
			{
				DrawScene();
				Sleep(DRAW_CD);
			}
			#endif
		}
	}
	else if (K(VK_F11))	//CHEAT KEY
	{
		p.cur = p.passage.size() / 2 - 1;
		Sleep(100);
	}
}

#define GAMERES_SUCCESS 0
#define GAMERES_FAIL 1
#define GAMERES_ALLOVER 2
#define GAMERES_BREAK 3
#define GAMERES_EXIT 4
UINT InGame(int index)
{
	EXCEPTION_L
	g_map_i = index;
	DebugLog("进入第" + str(index) + "关。");
	if (g_map_i >= maps.size())
	{
		InfoTip(NULL, "恭喜你！\n全部关卡已通关！！\n感谢游玩本游戏！！！","恭喜");
		return GAMERES_ALLOVER;
	}
	p.InitField();
	p.InitRecord();
	p.Spawn();

	clock_t cur;
	clock_t lastDraw = clock() + DRAW_CD;

	DrawScene();
	while (1)
	{
		cur = clock();
		if (cur - lastDraw >= DRAW_CD)
		{
			DrawScene();
			lastDraw = clock();
		}
		Keyboard();
		if ((p.cur+1)*2 == p.passage.size())
		{
			ExclaTip(NULL, "通关", "恭喜");
			return GAMERES_SUCCESS;
		}
		else if (K(VK_ESCAPE))
		{
			//Sleep(20);
			//cls();
			//delay_fps(60);
			DebugLog("Esc退出关卡");
			#ifdef KEYRELEASE
			while(K(VK_ESCAPE))
			{
				DrawScene();
				Sleep(DRAW_CD);
			}
			#endif
			if (K(VK_SHIFT))
				return GAMERES_EXIT;
			else
				return GAMERES_BREAK;
		}
		//Sleep(5);
	}
	EXCEPTION_R
	return GAMERES_BREAK;
}
void SaveData()
{
	if (!ExistFile(g_pm_dir + "Save"))
	{
		DebugLog("不存在Save文件夹。正在创建");
		CreateDirectoryA((g_pm_dir + "Save").c_str(), NULL);
	}
	fstream fout(PLAYERDATA_PATH, ios::out);
	if (fout.fail())
	{
		DebugLog("<!> 保存文件时出错");
		DebugLog("<!> 该玩关卡=" + str(p.lvl));
		return;
	}
	fout << p.lvl << endl;
	fout.close();
}
void ReadData()	//读取玩家数据
{
	if (!ExistFile(PLAYERDATA_PATH))
	{
		DebugLog("不存在旧存档。正在开新存档。");
		p.lvl = 0;	//从0开始
		SaveData();
		return;
	}
	fstream fin(PLAYERDATA_PATH, ios::in);
	if (fin.fail())
	{
		DebugLog("<!> 打开存档文件时出错!");
		p.lvl = 0;
		return;
	}
	fin >> p.lvl;
	DebugLog("该玩存档=" + str(p.lvl));
	fin.close();
}
void Loading()
{
	ReadPoems();
	ReadMaps();
	ReadData();
}

#define ME_MAX_W 256
#define ME_MAX_H 256

void DrawMEScene(void)
{
	cls();
	setfont(40,0,"微软雅黑");
	setcolor(YELLOW);
	midprint("地图编辑器");
	midprint("Map Editor");
	
	setcolor(WHITE);
	setfont(25, 0, "Calibri");
	xyprintf(2, 60, "x=%d y=%d", p.x, p.y);
	xyprintf(2, 80, "cur=%d passagesize=%d", p.cur, p.passage.size());
	if ((p.cur)*2 != p.passage.size() && !p.record.empty())
		xyprintf(2,100, "next=%s lastRec=%s",p.passage.substr(2*p.cur,2).c_str(),GetDirChar(int(p.record.back())).c_str());
	
	setfont(g_fs, 0, g_font);
	setcolor(g_org_clr);
	for(int y = 0; y < tmpmap.h; ++y)
		for (int x = 0; x < tmpmap.w; ++x)
		{
			if(y < p.y - VIEW_H/2 || y > p.y + VIEW_H/2
			|| x < p.x - VIEW_W/2 || x > p.x + VIEW_W/2)
			{
				continue;	//加快速度 防卡 
			}
			setcolor(GetRightColor(x, y));
			//xyprintf(200 + x * (g_fs+5), 200 + y * (g_fs + 5), "%s", mp.At(x,y).c_str());
			xyprintf(uix/2 + (x - p.x) * (g_fs + 4), uiy/2 + (y - p.y) * (g_fs + 4), "%s", tmpmap.At(x, y).c_str());
		}
	
	delay_fps(60);
}
void ReadTmpMap(string path)
{
	fstream fin(path.c_str(),ios::in);
	if(fin.fail())
	{
		ErrorLogTip(NULL,"读取地图存档"+path+"时失败","ReadTmpMap");
		return;
	}
	DebugLog("开始读取已有存档"+path+"...");
	int w=0, h=0;
		bool haveStart = false;
		POEM_ID poem = 0;
		tmpmap.mode = MMODE_NULL;
		fin >> w >> h;
		string tmp;
		fin >> tmp;
		if(tmp == "$")
		{
			fin >> tmpmap.sx >> tmpmap.sy >> poem;
			haveStart = true;
		}else{
			poem = ToInt(tmp);
		}
		if(!tmpmap.data.empty())
			tmpmap.data.clear();
		//fin >> poem;
		tmpmap.poem = poem;
		tmpmap.w = w, tmpmap.h = h;
		for (int y = 0; y < h; ++y)
		{
			for (int x = 0; x < w; ++x)
			{
				char c1, c2;
				fin >> c1 >> c2;	//两个半角拼一个全角
				string ch = ToString(c1) + str(c2);
				if(ch == "__" || ch == "■")
					ch = "  ";
				tmpmap.data.push_back(ch);
			}
		}
		fin.close();
		if(!haveStart)
		{
			tmpmap.AutoSetStart();
		}
}
void DrawMEChoice(void)
{
	cls();
	
	setfont(35,0,"微软雅黑");
	setcolor(YELLOW);
	midprint("选择地图编辑模式",3);
	setfont(30,0,"微软雅黑");
	setcolor(WHITE);
	midprint("Ctrl+N:  新建地图",6);
	midprint("Ctrl+O:  打开地图",8);
	
	delay_fps(60); 
} 
#define MEMODE_NEW 0
#define MEMODE_OPEN 1
void MapEditor()
{
	EXCEPTION_L
	clock_t lastDraw = clock() + DRAW_CD;
	clock_t cur;
	
	cls();
	delay_fps(60); 
	g_map_i = -1; 
	
	//Default TmpMap
	tmpmap = Map();
	tmpmap.w = ME_MAX_W;
	tmpmap.h = ME_MAX_H;
	tmpmap.data.resize(tmpmap.w*tmpmap.h,"");
	p.x = tmpmap.w / 2;
	p.y = tmpmap.h / 2;
	p.cur = 0;
	string pcontent = "白日依山尽黄河入海流欲穷千里目更上一层楼";
	BYTE mode = MEMODE_NEW;
	string map_name = "SavedMap";
	
	while(1)
	{
		cur = clock();
		if(cur - lastDraw >= DRAW_CD)
		{
			DrawMEChoice();
			lastDraw = clock();
		}
		if(K(VK_CONTROL))
		{
			if(K('O'))
			{
				cls();
				delay_fps(60);
				string name;
				bool giveup = false;
				bool yes = true;
				do{
					name = InputShortStr("输入地图存档名称(不含后缀)",MAX_PATH);
					if(name == "")
					{
						giveup = true;
						break;
					}
					string path = g_asset_dir + name + ".txt";
					if(!ExistFile(path))
					{
						setfont(24,0,"微软雅黑");
						setcolor(LIGHTRED);
						midprint("不存在"+name+".txt",8);
						DebugLog("不存在"+name+".txt");
						yes = false;
					} 
				}while(!yes);
				
				if(giveup)
				{
					DebugLog("放弃打开地图");
					continue;
				}
				map_name = name;
				ReadTmpMap(g_asset_dir + name + ".txt");
				p.x = tmpmap.sx;
				p.y = tmpmap.sy;
				p.cur = 1;
				mode = MEMODE_OPEN;
				break;
			}else if(K('N'))
			{
				mode = MEMODE_NEW;
				break;
			}
		}else if(K(VK_ESCAPE))
		{
			DebugLog("Esc退出地图编辑选择");
			#ifdef KEYRELEASE
			while(K(VK_ESCAPE))
			{
				DrawMEChoice();
				Sleep(DRAW_CD);
			}
			#endif
			break;
		}
	}
	if(mode == MEMODE_NEW)
	{
		string si="0";
		bool yes = true;
		bool giveup = false;
		cls();
		delay_fps(300);
		do{
			si = InputShortStr("输入诗词ID",4);
			if(si == "")
			{
				giveup = true;
				break;
			}
			if(ToInt(si) >= poems.size())
			{
				setcolor(LIGHTRED);
				setfont(27,0,"微软雅黑");
				midprinty("ID超出范围(必须小于"+str(poems.size())+")",uiy/2);
				yes = false;
			}
		}while(!yes);
		if(giveup)
		{
			DebugLog("放弃新建地图");
			return;
		}
		pcontent = poems.at(ToInt(si)).text;
		pcontent = DepunctText(pcontent);
		tmpmap.poem = ToInt(si);
	}else if(mode == MEMODE_OPEN)
	{
		pcontent = poems.at(tmpmap.poem).text;
		pcontent = DepunctText(pcontent);
	}else{
		ErrorLogTip(NULL,"无效的地图编辑模式="+str(mode),"MapEditor");
		return;
	}
	
	p.passage = pcontent;
	p.field.clear();
	p.field.resize(tmpmap.w * tmpmap.h, FSLOT_NULL);
	//DebugLog("map w="+str(tmpmap.w)+" h="+str(tmpmap.h));
	
	while(1)
	{
		cur = clock();
		if(cur - lastDraw >= DRAW_CD)
		{
			DrawMEScene();
			lastDraw = clock();
		}
		
		if(K(VK_ESCAPE))
		{
			DebugLog("Esc退出地图编辑器");
			#ifdef KEYRELEASE
			while(K(VK_ESCAPE))
			{
				DrawMEScene();
				Sleep(DRAW_CD);
			}
			#endif
			break;
		}else if(K('A'))
		{
			if(p.CanMEMove(LEFT))
			{
				p.Extend(LEFT);
				#ifdef KEYRELEASE
				while(K('A'))
				{
					DrawMEScene();
				}
				#endif 
			}
		}
		else if(K('W'))
		{
			if(p.CanMEMove(UP))
			{
				p.Extend(UP);
				#ifdef KEYRELEASE
				while(K('W'))
				{
					DrawMEScene();
				}
				#endif
			}
		}
		else if(K('D'))
		{
			if(p.CanMEMove(RIGHT))
			{
				p.Extend(RIGHT);
				#ifdef KEYRELEASE
				while(K('D'))
				{
					DrawMEScene();
				}
				#endif
			}
		}
		else if(K('S'))
		{
			if(!K(VK_CONTROL))
			{
				if(p.CanMEMove(DOWN))
				{
					p.Extend(DOWN);
					#ifdef KEYRELEASE
					while(K('S'))
					{
						DrawMEScene();
					}
					#endif
				}
			}else{
				DebugLog("Ctrl+S 保存") ;
				int x1=0,y1=0,x2=0,y2=0;
				GetMapValidRect(tmpmap,x1,y1,x2,y2);
				DebugLog("地图区域分析结果x1="+str(x1)+" y1="+str(y1)+" x2="+str(x2)+" y2="+str(y2));
				tmpmap.AutoSetStart();
				DebugLog("地图起点分析结果sx="+str(tmpmap.sx)+" sy="+str(tmpmap.sy));
				if(abs(x1-x2) < 1 || abs(y1-y2) < 1)
				{
					ErrorLogTip(NULL,"地图尺寸太小","MapEditor.Save");
					continue;
				}
				string name="Untitled";
				if(mode == MEMODE_NEW)
				{
					bool can;
					bool giveup;
				_reinput:
					can=false;
					giveup = false;
					do{
						name = InputShortStr("输入保存的文件名(不含后缀名)");
						if(name == "")
						{
							giveup = true;
							break;
						}
						can = IsValidFileName(name);
						if(!can)
						{
							DebugLog("文件名不合法。");
							setfont(30,0,"微软雅黑");
							setcolor(LIGHTRED);
							midprinty("文件名不合法。请重新输入。",8);
						}
					}while(!can);
					if(giveup)
					{
						DebugLog("放弃保存地图");
						continue;
					}
					if(ExistFile(g_asset_dir+name+".txt"))
					{
						int ret = MessageBoxA(NULL,(name+".txt已存在。要覆盖它吗？").c_str(),"警告",MB_ICONEXCLAMATION|MB_YESNO);
						if(ret == IDNO || ret == IDCLOSE)
						{
							goto _reinput;
						}
					}
				}else if(mode == MEMODE_OPEN)
				{
					name = map_name;
				}
				
				DebugLog("开始保存地图"+g_asset_dir+name+".txt ...");
				fstream fout(g_asset_dir+name+".txt",ios::out);
				fout<<abs(x2-x1+1)<<" "<<abs(y2-y1+1)<<endl;
				fout<<"$ "<< tmpmap.sx - x1 <<" "<< tmpmap.sy - y1 <<endl;
				fout<<tmpmap.poem<<endl;
				for(int _y=y1;_y<=y2;++_y)
				{
					for(int _x=x1;_x<=x2;++_x)
					{
						string slot = tmpmap.At(_x,_y);
						if(slot == "" || slot == " " || slot == "  ")
							slot = "■";	//"__"
						fout<<slot;
					}
					fout<<endl;
				}
				fout<<"\n";
				fout.close();
				DebugLog("成功保存地图"+name+".txt");
				#ifdef KEYRELEASE
				while(K(VK_CONTROL))
				{
					DrawMEScene();
					Sleep(DRAW_CD);
				}
				#endif
			}
		}
		else if(K(VK_DOWN))
		{
			p.cur ++;
			ClampA(p.cur,(UINT)0,(UINT)p.passage.size()-1);
			#ifdef KEYRELEASE
			while(K(VK_DOWN))
			{
				DrawMEScene();
			}
			#endif
		}else if(K(VK_UP))
		{
			p.cur --;
			ClampA(p.cur,(UINT)0,(UINT)p.passage.size()-1);
			#ifdef KEYRELEASE
			while(K(VK_UP))
			{
				DrawMEScene();
			}
			#endif
		}
	}
	EXCEPTION_R
}

#define LINE_LVL_CNT 20
#define LINE_LVL_FS 40
#define LINE_LVL_FONT "Calibri"
#define LINE_LVL_TOP 230
#define LINE_LVL_X_GAP 20
#define LINE_LVL_Y_GAP 50
void DrawChooseUI(const int& pre)
{
	cls();
	setfont(40, 0, "微软雅黑");
	setcolor(YELLOW);
	midprint("选择关卡", 1);
	setfont(LINE_LVL_FS, 0, LINE_LVL_FONT);
	for(int j=0;j < ceil((float)maps.size() / LINE_LVL_CNT); ++j)
		for (int i = 0; i < maps.size() % LINE_LVL_CNT; ++i)
		{
			int _x, _y;
			_x = uix / 2 - (LINE_LVL_CNT / 2 - i) * (LINE_LVL_FS + LINE_LVL_X_GAP);
			_y = LINE_LVL_TOP + j * (LINE_LVL_FS + LINE_LVL_Y_GAP);
			color_t clr = WHITE;
			if (j * LINE_LVL_CNT + i < p.lvl)
				clr = LIGHTGREEN;
			else if (j * LINE_LVL_CNT + i == p.lvl)
				clr = YELLOW;
			else {
				clr = LIGHTRED;
			}
			setcolor(clr);
			bool iscur = pre == j * LINE_LVL_CNT + i;
			xyprintf(_x+24,_y,"%d",j * LINE_LVL_CNT + i + 1);
			setcolor(TURQUOISE);
			xyprintf(_x, _y, "%s%*s%s",(iscur ? "「" : "  "), str(j * LINE_LVL_CNT + i + 1).size(), " ", (iscur ? "」" : "  "));
		}
	delay_fps(60);
}
void Start()
{
	int index;
	index = 0;
	clock_t lastDraw = clock() + DRAW_CD;
	clock_t cur;
	int pre = p.lvl;

	DrawChooseUI(pre);
	while (true)
	{
		cur = clock();
		if (cur - lastDraw >= DRAW_CD)
		{
			DrawChooseUI(pre);
			lastDraw = clock();
		}
		if (K(VK_ESCAPE))
		{
			DebugLog("Esc退出选择关卡界面");
			//Sleep(80);
			#ifdef KEYRELEASE
			while(K(VK_ESCAPE))
			{
				DrawChooseUI(pre);
				Sleep(DRAW_CD);
			}
			#endif
			return;
		}
		else if (K(VK_UP) || K(VK_LEFT) || K('A') || K('W') || K('J'))
		{
			pre--;
			ClampA(pre, 0, (int)p.lvl);
			while (K(VK_UP) || K(VK_LEFT) || K('A') || K('W') || K('J'))
				DrawChooseUI(pre);
		}
		else if (K(VK_DOWN) || K(VK_RIGHT) || K('D') || K('S') || K('K'))
		{
			pre++;
			ClampA(pre, 0, (int)p.lvl);
			while (K(VK_DOWN) || K(VK_RIGHT) || K('D') || K('S') || K('K'))
				DrawChooseUI(pre);
		}
		else if (K(VK_SPACE) || K(VK_RETURN))
		{
			index = pre;
			Sleep(60);
			DebugLog("选中的关卡=" + str(index));
			break;
		}
		else if(K(VK_F5))
		{
			Sleep(80);
			DebugLog("进入地图编辑器");
			MapEditor();
			continue;
		}
	}
	UINT gameRes;
	while (true)
	{
		gameRes = InGame(index);
		if (gameRes == GAMERES_SUCCESS)
		{
			DebugLog("关卡成功");
			index++;
			//p.lvl = index;	//要是加上这一句你会后悔的
			if(p.lvl < index)
				p.lvl = index;
			continue;
		}
		else if (gameRes == GAMERES_FAIL)
		{
			DebugLog("关卡失败");
			continue;
		}
		else if (gameRes == GAMERES_BREAK)
		{
			DebugLog("Esc退出关卡");
			SaveData();
			cls();
			Start();	//<!> self-invocation , involving stack mem
			break;
		}
		else if (gameRes == GAMERES_EXIT)
		{
			DebugLog("Shift+Esc退出游戏");
			SaveData();
			cls();
			return;
		}
		else if (gameRes == GAMERES_ALLOVER)
		{
			DebugLog("游戏结束，感谢您的游玩!");
			break;
		}
	}
}

int main()
{
	CreateFile(LOG_NAME, "==============================");
	DebugLog("           Poemaze 运行日志   ", false);
	//DebugLog("运行时间: " + string(ToDateStr(time(0))),false);
	DebugLog((string)"运行时间:" + ToString(GetYear()) + "/" + ToString(GetMonth()) + "/" + ToString(GetDay()) + " " + ToString(GetHour()) + ":" + ToString(GetMinute()) + ":" + ToString(GetSecond()), false);
	DebugLog("\n注册EGE窗口...", false);
	InitPathes();
	uix = GetSystemWorkAreaWidth();
	uiy = GetSystemWorkAreaHeight() - GetTitleHeight(hwnd);
	setinitmode(INIT_RENDERMANUAL);
	initgraph(uix, uiy);
	
	hwnd = getHWnd();
	delay_fps(60);
	SetWindowPos(hwnd, NULL, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOZORDER);	//左上贴着 
	ShowWindow(hwnd, SW_MAXIMIZE);	//对齐
	setcaption((string("Poemaze ") + CURRENT_VERSION).c_str());
	setbkcolor(BLACK);
	setbkmode(TRANSPARENT);

	Loading();
	Start();

	//getch();
	DebugLog("\n销毁EGE窗口...", false);
	closegraph();
	return 0;
}

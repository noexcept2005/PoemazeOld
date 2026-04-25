#ifndef _USEFULTHINGS_H
#define _USEFULTHINGS_H

#define var auto
#define MB_ICONINFO MB_ICONINFORMATION 
#define MB_ICONEXCLA MB_ICONEXCLAMATION 

#define KEY_DOWN(vk) ((GetAsyncKeyState(vk)& 0x8000 ? 1:0))
#define KEY_DOWN_FOREMOST(hWnd,vk) (KEY_DOWN(vk) && GetForegroundWindow()==hWnd)	//最前面 
#		define KEY_DOWN_FOCUSED(hWnd,vk) KEY_DOWN_FOREMOST(hWnd,vk)	//带焦点 

bool CJZAPI strcaseequ(char *str,const char *obj)
{	//无视大小写的比较 
	return (strcasecmp((const char *)str,obj) == 0 ? true : false);
}
bool CJZAPI sequ(string s, string obj)
{
	return strcaseequ((char*)s.c_str(), obj.c_str());
}
template <typename _T>
string str(_T value)
{
	stringstream ss;
	ss << value;
	return ss.str();
}
#define ToString str

template <typename _T>
int CJZAPI ToInt(_T value)
{
	stringstream ss;
	ss << value;
	int ret;
	ss >> ret;
	return ret;
}

string CJZAPI strtail(string s, int cnt = 1)
{
	if (cnt > s.size())
		return s;
	return s.substr(s.size() - cnt + 1, cnt);
}
string CJZAPI strhead(string s, int cnt = 1)
{
	if (cnt > s.size())
		return s;
	return s.substr(0, cnt);
}
string CJZAPI strxtail(string s, int cnt = 1)
{
	if (cnt > s.size())
		return "";
	return s.substr(0, s.size() - cnt);
}
string CJZAPI strxhead(string s, int cnt = 1)
{
	if (cnt > s.size())
		return "";
	return s.substr(cnt, s.size() - cnt);
}

vector<string> CJZAPI CutLine(string line, char sep = ' ')
{
	vector<string> ret{};
	if (line.empty()) return ret;
	int p1 = 0, p2 = 0;
	for (int i = 0; i < line.size(); i++)
	{
		if (line.at(i) == sep
			|| i == line.size() - 1)
		{
			p2 = i;
			string s = line.substr(p1, p2 - p1 + (i == line.size() - 1 ? 1 : 0));
			ret.push_back(s);
			p1 = i + 1;
		}
	}
	return ret;
}
vector<string> CJZAPI ReadFileLines(string filePath)
{	//读取文件每一行 
	vector<string> ret{};
	const int lineMaxCharCnt = 65535;
	fstream fin(filePath, ios::in);
	if (fin.fail())
		return ret;
	while (1)
	{
		CHAR s[lineMaxCharCnt];

		if (fin.eof())
			break;

		fin.getline(s, lineMaxCharCnt);
		//MSGPRINT(s);
//        cout<<s<<endl;
		ret.push_back(ToString(s));
	}
	fin.close();
	return ret;
}

vector<string> CJZAPI CSVCutLine(string line, char sep = ',')
{	//数据分开，单独取出 
	//CSV 逗号分隔值文件 , 处理略有不同 
	vector<string> data{};
	int p1 = 0, p2 = 0;

	for (int i = 0; i < line.size(); i++)
	{
		if (line.at(i) == sep
			|| /*line.at(i) == '\n' NO USE*/
			i == line.size() - 1)	//别漏了最后一个数据 
		{
			p2 = i;
			string v = line.substr(p1, p2 - p1
				+ ((i == line.size() - 1
					&& line.at(i) != sep)	//防止最后多个逗号 
					? 1 : 0));	//别漏了最后一个字符 
			if (v.empty())
				break;

			//            MSGPRINT(v);
			data.push_back(v);	//<!>警告：有可能会放空的str 
			p1 = i + 1;
		}
	}
	return data;
}

string CJZAPI ResplitLine(string line, char sep = ',', char newSep = ' ')
{	//重新分隔 并合并成一句 
	vector<string> data = CSVCutLine(line, sep);
	string ret;
	for (int i = 0; i < data.size(); i++)
	{
		ret += data.at(i);
		//		MSGPRINT(ret);

		if (i != data.size() - 1)
			ret += newSep;
	}
	return ret;
}
string CJZAPI CSVResplitLine(string line, char sep = ',', char newSep = ' ')
{
	return ResplitLine(line, sep, newSep);
}
BOOL CJZAPI ExistFile(string strFile)
{	//文件或文件夹都可以 
	return !_access(strFile.c_str(), S_OK);//S_OK表示只检查是否存在 
}

bool CJZAPI IsValidFileName(string filename)	//仅文件名与后缀 
{
	if(filename == "")
	{
		return false;
	}
	if(filename.find("*") != string::npos || filename.find("<") != string::npos
	 || filename.find(">") != string::npos || filename.find("\"") != string::npos
	  || filename.find("?") != string::npos || filename.find("|") != string::npos
	   || filename.find("<") != string::npos || filename.find(":") != string::npos
	    || filename.find("/") != string::npos || filename.find("\\") != string::npos)
	    return false;
	int cnt=0;
	for(int i=0;i<filename.size();++i)
		if(filename.at(i) != ' ' && filename.at(i) != '.')
			++cnt;
	if(cnt == 0)	return false;	//不能全是空格或点 
	if(sequ(filename,"con") || sequ(filename,"prn") || sequ(filename,"aux")
	 || sequ(filename,"com1") || sequ(filename,"com2") || sequ(filename,"nul"))
	 {
	 	return false;
	 }
	return true;
}

#define EXCEPTION_L try {
#define EXCEPTION_R }catch(exception &e)	\
					{									\
				 		ErrorLogTip(NULL,e.what(),(string)"Poemaze EXCEPTION in "+__func__);	\
						exit(0);					\
					}

#endif

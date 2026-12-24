#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <system_error>
#include <filesystem>
#ifdef _WIN32
#include <windows.h>
/*std::string utf8_to_ansi(const std::string& s) {
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, w.data(), n);

    n = WideCharToMultiByte(CP_ACP, 0, w.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string a(n, '\0');
    WideCharToMultiByte(CP_ACP, 0, w.c_str(), -1, a.data(), n, nullptr, nullptr);
    return a;
}*/
std::string gbk_to_utf8(const std::string& gbk) {
    // GBK(936) -> UTF-16
    int wlen = MultiByteToWideChar(936, 0, gbk.c_str(), -1, nullptr, 0);
    if (wlen <= 0) return {};
    std::wstring wstr(wlen, L'\0');
    MultiByteToWideChar(936, 0, gbk.c_str(), -1, wstr.data(), wlen);

    // UTF-16 -> UTF-8
    int ulen = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (ulen <= 0) return {};
    std::string utf8(ulen, '\0');
    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, utf8.data(), ulen, nullptr, nullptr);
    utf8.pop_back(); // 去掉末尾 '\0'
    return utf8;
}
#endif

using namespace std;
using std::filesystem::create_directory;
using std::filesystem::current_path;
int now=1;
int ccut=10;
int zero=3;
int cnt=0,output=0;
FILE* fo;
string txtn;
void check();
void create_txt();
int main(int argc,char **argv){
	if(argc==1){
		cout<<"请输入参数! cut-txt -h / --help 会告诉你参数用途\n";
		return 0;
	}
	if(argc==2){
		string arg=argv[1];
		if(arg=="-h"||arg=="--help"){
			cout<<R"(cut-txt 文件名 多少章分成一个txt文件 输出文件名长度(数字编号，不含扩展名，不够前位补零，0为不补零) 
			如：cut-txt 1.txt 10
			cut-txt 2.txt 20 3
			)";
			return 0;
		}
	}
	txtn=argv[1];
	ifstream fin(txtn);
	check();
	#ifdef _WIN32
	    txtn = gbk_to_utf8(txtn);
	#endif
	bool ret=create_directory(txtn);
	if(!ret){
		cout<<"文件夹创建失败\n";
		//return 114;
	}
	current_path(txtn);
	
	if(argc==2){
		cout<<"不完整的参数(默认每"<<ccut<<"章分割，不满"<<zero<<"位补零)\n";
	}
	else if(argc==3){
		int a=0;
		sscanf(argv[2],"%d",&a);
		if(a>0)ccut=a;
		cout<<"不完整的参数(默认每"<<ccut<<"章分割，不满"<<zero<<"位补零)\n";
	}
	else if(argc>=4){
		int a=0,b=-1;
		sscanf(argv[2],"%d",&a);
		sscanf(argv[3],"%d",&b);
		if(a>0)ccut=a;
		if(b>=0)zero=b;
		if(argc>4)cout<<"多余参数已忽略\n";
		cout<<"每"<<ccut<<"章分割，";
		if(zero==0)cout<<"不补零\n";
		else cout<<"不满"<<zero<<"位补零\n";
	}
	string str;
	create_txt();
	while(getline(fin,str)){
		auto di=str.find(reinterpret_cast<const char*>(u8"第"));
		auto zhang=str.find(reinterpret_cast<const char*>(u8"章"));
		if (di!=string::npos&&
		    zhang!=string::npos &&
		    di<zhang) {
		    cnt++;
			if(cnt==ccut+1){
				cnt%=ccut;
				create_txt();
			}
		}
		fprintf(fo,(const char*)u8"%s\n",str.c_str());
	}
	return 0;
}
void check(){
	auto pos=txtn.rfind(".");
	if(pos==string::npos){
		cout<<"无后缀名\n";
		exit(514);
	}
	txtn=txtn.substr(0,pos);
	return ;
}
void create_txt(){
	output++;
	char tmp[255];
	if(zero==0){
		sprintf(tmp,"%d.txt",output);
	}
	else {
		char tmp2[255];
		sprintf(tmp2,"%%0%dd.txt",zero);
		sprintf(tmp,tmp2,output);
	}
	fo=fopen(tmp,"w");
	return;
}

# 赤石科技————小说文本分割器

注意：1.该项目为纯命令行应用，只适合了解命令行的人使用（不然为什么叫赤石呢？）

2.该项目使用C++单文件编写，需要自己编译

3.cpp文件为UTF-8编码，不要乱改编码

4.我不知道用什么版本的C++，你们可以试试看

## 介绍

该命令行应用能指定被分割的文件，每多少章分割一次（最后一次可能不满），分割后文件命名规则（是否补零）。例：

```bash
cut-txt 小说.txt 20 3
```

这样就会创建 /小说 这一文件夹，里面包含了001.txt 002.txt ... 999.txt(如果章数足够多) 1000.txt(超出位数就不会补零了) 1001.txt ...

## 使用方法
### Windows
在IDE或其他C++环境下编译该cpp，然后打开cmd/Powershell输入命令:
```cmd
cut-txt 小说.txt 20 3  ::cmd
``` 
```Powershell
./cut-txt 小说.txt 20 3  #Powershell
```
### Linux
安装C++环境
```bash
sudo apt update
sudo apt install -y gcc
```
在命令行环境下编译该cpp
```bash
sudo gcc cut-txt.cpp -o cut-txt
```
赋予执行权限
```bash
sudo chmod +x cut-txt
```
最后输入命令，如
```bash
./cut-txt 小说.txt 20 3
```
### Android(Termux)
安卓设备使用Termux安装(参考Linux)
```bash
pkg update
pkg install -y gcc
```
同样编译该cpp文件，非Root用户建议在Termux私有目录编译，以免不能运行
```bash
gcc cut-txt.cpp -o cut-txt
```
赋予执行权限
```bash
chmod +x cut-txt
```
最后输入命令，如
```bash
./cut-txt 小说.txt 20 3
```

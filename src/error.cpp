#include "error.h"
#include <iostream>

using std::cerr;    using std::endl;
using std::string;

void errorPrint(const std::string& msg, const std::string& leftDisp) {
    cerr << leftDisp << msg << endl;
}
/*error.cpp定义函数，作为实现，“具体怎么做”
 *
 * cerr 标准错误流，与cout类似，但专门用于输出错误信息
 msg要显示的错误信息
leftDisp消息的前缀 如Error:


cout 和cerr的区别：
std::cout<<"正常信息"<<std::endl;
std::cerr<<"错误信息"<<std::endl;
cout 有缓冲，可重定向到文件
cerr无缓冲立即输出，通常显示在屏幕


在命令行中可以分别对cout和cerr内容进行重定向

./program>output.txt 2>error.txt  */

#ifndef ERROR_H
#define ERROR_H

#include <string>

void errorPrint(const std::string& msg = "", const std::string& leftDisp = "===Error== ");
#endif // ERROR_H
/* 包含error.cpp中要用到的函数声明
 error.h作为接口，声明函数，“能做什么” */

#ifndef WIKISCRAPER_H
#define WIKISCRAPER_H //头文件保护机制，如果多次#include这个头文件，只会被处理一次

#include <QtNetwork> //Qt网络库
#include <string>
#include <unordered_map> //哈希映射容器
#include <unordered_set> //哈希集合容器

class WikiScraper {

public:
    WikiScraper(); //构造函数
    std::unordered_set<std::string> getLinkSet(const std::string& page_name); //函数返回类型是字符串（网页上的所有链接）的无序集合


private:
    QNetworkAccessManager manager; //是Qt框架提供的类，声明在<QtNetwork>头文件里面
    std::string getPageSource(const std::string& page_name); //获取网页的HTML源代码，只能在类内部用
    std::unordered_map<std::string, std::string> page_cache;//存储已下载的网页
    std::unordered_map<std::string, std::unordered_set<std::string>> linkset_cache;//存储已解析的链接集合
};


/* This fix so that we can initalize a QCoreApplication
 * object to use the async networking facilities for
 * the WikiScraper.
 *
 * In particular, we use a QEventLoop, which needs the existence
 * of a QCoreApplication instance in the program.
 */
#undef main
#define main main(int argc, char** argv) { \
                QCoreApplication a(argc, argv); \
                extern int StudentMain(); \
                return StudentMain(); \
            } \
            int StudentMain


#endif // WIKISCRAPER_H



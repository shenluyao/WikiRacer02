#include <iostream>
#include <algorithm>
#include <unordered_set>
#include <unordered_map>
#include "wikiscraper.h"
#include "error.h"

using std::cout;            using std::endl;
using std::cerr;            using std::string;
using std::unordered_map;   using std::unordered_set;

/*
 * You should delete the code in this function and
 * fill it in with your code from part A of the assignment.
 *
 * If you used any helper functions, just put them above this function.
 */

 //这是一个从HTML源代码中获取有效链接的函数
unordered_set<string> findWikiLinks(const string& inp) {
//返回值是无序字符串集合，参数是HTML源代码的常量引用（这样非常高效，可以避免拷贝源代码）

    unordered_set<string> links;
    //创建一个空的哈希集合，用来存储提炼出来的链接
    string prefix ="href=\"/wiki/";
    //前缀

    size_t pos=0;
    //初始化搜索位置，size_t表示无符号、表示位置的整数
    while((pos=inp.find(prefix,pos))!=string::npos){
        //查找函数.find(),表示从pos开始找字符串prefix，找到了就把位置返回给pos，没找到就返回npos
        size_t start=pos+prefix.length();
        //链接开始的位置
        size_t end=inp.find("\"",start);
        //链接结束的位置
        if(end!=string::npos){
            //确认找到结束引号，否则链接不完整
            string link=inp.substr(start,end-start);
            //从start开始提取end-start个字符长度的字符串并赋值给link
            if(link.find(':')==string::npos && link.find('#')==string::npos){
                //确保链接中没有无效字符
                links.insert(link);
                //把链接插进links无序集合，已经存在就不再插入
            }
        }
        pos=start;
        //回到开始位置
    }
    return links;

}


/*
 * ==================================================================================
 * |                           DON"T EDIT ANYTHING BELOW HERE                       |
 * ==================================================================================
 */
unordered_set<string> WikiScraper::getLinkSet(const string& page_name) {
    if(linkset_cache.find(page_name) == linkset_cache.end()) {
        auto links = findWikiLinks(getPageSource(page_name));
        linkset_cache[page_name] = links;
    }
    return linkset_cache[page_name];
}


WikiScraper::WikiScraper() {
    (void)getPageSource("Main_Page");
#ifdef _WIN32
    // define something for Windows
    system("cls");
#else
    // define it for a Unix machine
    system("clear");
#endif
}


string createPageUrl(const string& page_name) {
    return "https://en.wikipedia.org/wiki/" + page_name;
}

void notFoundError(const string& msg, const string& page_name, const string& url) {
    const string title = "    AN ERROR OCCURED DURING EXECUTION.    ";
    const string border(title.size() + 4, '*');
    cerr << endl;
    errorPrint(border);
    errorPrint("* " + title + " *");
    errorPrint(border);
    errorPrint();
    errorPrint("Reason: " + msg);
    errorPrint();
    errorPrint("Debug Information:");
    errorPrint();
    errorPrint("\t- Input parameter: " + page_name);
    errorPrint("\t- Attempted url: " + url);
    errorPrint();
}

string WikiScraper::getPageSource(const string &page_name) {
    const static string not_found = "Wikipedia does not have an article with this exact name.";
    if(page_cache.find(page_name) == page_cache.end()) {
        QUrl url(createPageUrl(page_name).c_str()); // need c string to convert to QString

        QNetworkRequest request(url);

        QNetworkReply *reply(manager.get(request));

        QEventLoop loop;
        QObject::connect(reply, SIGNAL(finished()) , &loop, SLOT(quit()));
        loop.exec();

        string ret = reply->readAll().toStdString();
        if(std::search(ret.begin(), ret.end(), not_found.begin(), not_found.end()) != ret.end()){
            notFoundError("Page does not exist!", page_name, url.toString().toStdString());
            return "";
        }
        size_t indx = ret.find("plainlinks hlist navbar mini");
        if(indx != string::npos) {
            return ret.substr(0, indx);
        }
        page_cache[page_name] = ret;
    }
    return page_cache[page_name];
}






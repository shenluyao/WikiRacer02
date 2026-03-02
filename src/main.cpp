#include <iostream>     // for cout, cin
#include <fstream>      // for ifstream
#include <sstream>      // for stringstream
#include <unordered_set>
#include <vector>
#include <queue>
#include <unordered_map>
#include "wikiscraper.h"
#include "error.h"

using std::cout;            using std::endl;
using std::ifstream;        using std::stringstream;
using std::string;          using std::vector;
using std::priority_queue;  using std::unordered_map;
using std::unordered_set;   using std::cin;

/*
 * This is the function you will be implementing. It takes
 * two string representing the names of a start_page and
 * end_page and is supposed to return a ladder, represented
 * as a vector<string>, of links that can be followed from
 * start_page to get to the end_page.
 *
 * For the purposes of this algorithm, the "name" of a Wikipedia
 * page is what shows at the end of the URL when you visit that page
 * in your web browser. For ex. the name of the Stanford University
 * Wikipedia page is "Stanford_University" since the URL that shows
 * in your browser when you visit this page is:
 *
 *       https://en.wikipedia.org/wiki/Stanford_University
 */
vector<string> findWikiLadder(const string& start_page, const string& end_page) {
    // TODO: 1. Once your file reading is working, replace the below
    //          return statement with "return {};".
    //       2. Make sure that you've copied over your findWikiLinks method
    //          from Part A into wikiscraper.cpp.
    //       3. Finally, implement this function per Part B in the handout!
    //
    //                Best of luck!
    cout<<"==begin BFS search=="<<endl<<"from"<<start_page<<"to"<<end_page<<endl;
    cout.flush();
    WikiScraper scraper;
    cout<<"is capturing target links"<<endl;
    cout.flush();
    auto target_set=scraper.getLinkSet(end_page);//获取终点页面所有链接（用于优先级排序）
    std::queue<vector<string>>paths;//BFS队列，存储路径（vector<string>)
    std::unordered_set<string> visited;//已访问的页面集合，避免重复访问
    paths.push({start_page});
    visited.insert(start_page);//初始化：起点路径

    while(!paths.empty()){
        vector<string>current_path=paths.front();
        paths.pop();//取出当前路径

        string current_page=current_path.back();//当前页面是路径的最后一个元素
        auto links=scraper.getLinkSet(current_page);//获取当前页面所有链接
        vector<string> link_vec(links.begin(),links.end());//将链接转换为vector以便排序
        // 简单排序：只检查链接是否在目标集合中
        std::sort(link_vec.begin(), link_vec.end(),
                  [&target_set](const string& a, const string& b) {
                      return target_set.count(a) > target_set.count(b);
                  }
                  );
            for(const string&link:link_vec){
            if(link==end_page){
                current_path.push_back(link);
                return current_path;
            } //遍历所有链接，如果找到终点，返回完整路径

            if(visited.find(link)==visited.end()){
                visited.insert(link);
                vector<string> new_path=current_path;
                new_path.push_back(link);
                paths.push(new_path);
            }//如未访问过，加入队列
        }

    }
        return {};//未找到路径，返回空
    }





int main() {
    /* Container to store the found ladders in */
    vector<vector<string>> outputLadders;

    cout << "Enter a file name: ";
    cout.flush();
    string filename;
    getline(cin, filename);


    // TODO: Create a filestream from the filename.
    //       For each pair {start_page, end_page} in the input file,
    //       retrieve the result of findWikiLadder(start_page, end_page)
    //       and append that vector to outputLadders.

    // Write code here
    std::ifstream file(filename);
    if(!file.is_open()){
        errorPrint("Cannot open file: "+filename,"Error :");
        return 1;
    }
    int num_pairs;
    file >> num_pairs;
    string start_page,end_page;
    while(file>>start_page>>end_page){//逐行读取，每行包含start_page,end_page
        cout.flush();
        vector<string>ladder=findWikiLadder(start_page,end_page);
        outputLadders.push_back(ladder);
    }
    file.close();

    /*
     * Print out all ladders in outputLadders.
     * We've already implemented this for you!
     */
    for (auto& ladder : outputLadders) {
        if(ladder.empty()) {
            cout << "No ladder found!" << endl;
        } else {
            cout << "Ladder found:" << endl;
            cout << "\t" << "{";

            std::copy(ladder.begin(), ladder.end() - 1,
                      std::ostream_iterator<string>(cout, ", "));
            /*
             * The above is an alternate way to print to cout using the
             * STL algorithms library and iterators. This is equivalent to:
             *    for (size_t i = 0; i < ladder.size() - 1; ++i) {
             *        cout << ladder[i] << ", ";
             *    }
             */
            cout << ladder.back() << "}" << endl;
        }
    }
    return 0;
}





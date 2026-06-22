#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <cctype>
#include <chrono>
#include <functional>
#include <stdexcept>

using namespace std;

class BufferedFileReader {
private:
    size_t bufferSize;

public:
    BufferedFileReader(size_t size) : bufferSize(size) {}

    void readFile(const string &path, function<void(string)> callback) {

        ifstream file(path);
        if (!file)
            throw runtime_error("Unable to open file");

        vector<char> buffer(bufferSize);

        while (file.read(buffer.data(), bufferSize) || file.gcount()) {
            string chunk(buffer.data(), file.gcount());
            callback(chunk);
        }
    }
};

class Tokenizer {
public:

    static vector<string> tokenize(const string &text) {

        vector<string> tokens;
        string word;

        for (char c : text) {

            if (isalnum(c))
                word += tolower((unsigned char)c);

            else {
                if (!word.empty()) {
                    tokens.push_back(word);
                    word.clear();
                }
            }
        }

        if (!word.empty())
            tokens.push_back(word);

        return tokens;
    }
};

class VersionedIndexer {

private:

    unordered_map<string,
    unordered_map<string,int>> versionIndex;

public:

    void indexFile(const string &file,
                   const string &version,
                   size_t buffer) {

        BufferedFileReader reader(buffer);

        string carry = "";

        reader.readFile(file,[&](string chunk){

            chunk = carry + chunk;
            carry.clear();

            auto tokens = Tokenizer::tokenize(chunk);

            if(!chunk.empty() && isalnum(chunk.back())){

                if(!tokens.empty()){
                    carry = tokens.back();
                    tokens.pop_back();
                }
            }

            for(auto &w : tokens)
                versionIndex[version][w]++;
        });

        if(!carry.empty())
            versionIndex[version][carry]++;
    }

    int getWordCount(string version, string word) {

    auto &m = versionIndex[version];

    auto it = m.find(word);

    if(it == m.end()) 
        return 0;           // If word not present return 0.

    return it->second;       // This wordcount gives frequency of specific word.
    }

    //Function overloading

    int getWordCount(string version){
    return versionIndex[version].size(); // This wordcount gives number of unique words.
    }

    unordered_map<string,int>& getIndex(string version){

        return versionIndex[version];
    }

};

template<typename T>
vector<pair<string,T>> sortMap(unordered_map<string,T> &m){

    vector<pair<string,T>> v(m.begin(),m.end());

    sort(v.begin(),v.end(),[](auto &a, auto &b){
        return a.second > b.second;
    });

    return v;
}

class Query {

public:

    virtual void execute() = 0;
    virtual ~Query(){}
};

class WordQuery : public Query {

private:

    VersionedIndexer &indexer;
    string version;
    string word;

public:

    WordQuery(VersionedIndexer &i,string v,string w)
        :indexer(i),version(v),word(w){
            for(char &c : word)
            c = tolower( (unsigned char)c);
        }

    void execute(){

        cout << "Count: "
             << indexer.getWordCount(version,word)
             << endl;
    }
};

class DiffQuery : public Query {

private:

    VersionedIndexer &indexer;
    string v1,v2;
    string word;

public:

    DiffQuery(VersionedIndexer &i,string a,string b,string w)
        :indexer(i),v1(a),v2(b),word(w){}

    void execute(){

        int diff =
        indexer.getWordCount(v1,word)
        - indexer.getWordCount(v2,word);

        cout << "Difference: " << diff << endl;
    }
};

class TopKQuery : public Query {

private:

    VersionedIndexer &indexer;
    string version;
    int k;

public:

    TopKQuery(VersionedIndexer &i,string v,int top)
        :indexer(i),version(v),k(top){}

    void execute(){

        auto &m = indexer.getIndex(version);

        auto sorted = sortMap(m);

        for(int i=0;i<k && i<sorted.size();i++){

            cout << sorted[i].first
                 << " : "
                 << sorted[i].second
                 << endl;
        }
    }
};

int main(int argc,char *argv[]){

    try{

        auto start = chrono::high_resolution_clock::now();

        string file,version;
        string file1,file2,version1,version2;
        string queryType,word;

        int buffer=512;
        int top=10;

        for(int i=1;i<argc;i++){

            string arg=argv[i];

            if(arg=="--file") file=argv[++i];
            else if(arg=="--file1") file1=argv[++i];
            else if(arg=="--file2") file2=argv[++i];
            else if(arg=="--version") version=argv[++i];
            else if(arg=="--version1") version1=argv[++i];
            else if(arg=="--version2") version2=argv[++i];
            else if(arg=="--buffer") buffer=stoi(argv[++i]);
            else if(arg=="--query") queryType=argv[++i];
            else if(arg=="--word") word=argv[++i];
            else if(arg=="--top") top=stoi(argv[++i]);
        }

        buffer*=1024;

        VersionedIndexer indexer;

        Query *q=nullptr;

        // WORD QUERY
        if(queryType=="word"){

            indexer.indexFile(file,version,buffer);

            cout<<"Version: "<<version<<endl;

            q=new WordQuery(indexer,version,word);
        }

        // TOP-K QUERY
        else if(queryType=="top"){

            indexer.indexFile(file,version,buffer);

            cout<<"Version: "<<version<<endl;

            q=new TopKQuery(indexer,version,top);
        }

        // DIFF QUERY
        else if(queryType=="diff"){

            indexer.indexFile(file1,version1,buffer);
            indexer.indexFile(file2,version2,buffer);

            cout<<"Version1: "<<version1<<endl;
            cout<<"Version2: "<<version2<<endl;

            q=new DiffQuery(indexer,version1,version2,word);
        }

        if(q){
            q->execute();
            delete q;
        }

        auto end = chrono::high_resolution_clock::now();

        double time = chrono::duration<double>(end-start).count();

        cout<<"Buffer Size (KB): "<<buffer/1024<<endl;
        cout<<"Execution Time (s): "<<time<<endl;

    }

    catch(exception &e){
        cout<<"Error: "<<e.what()<<endl;
    }

    return 0;
}
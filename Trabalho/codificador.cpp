#include <iostream>
#include <fstream>
#include <vector>
#include <utility>
#include <algorithm>

using namespace std;

vector<tuple<char,char,size_t>> CreateTable(const string &text);
string Coder(const vector<tuple<char,char,size_t>> &table,const string &text);
void ShowTable(const vector<tuple<char,char,size_t>> &table);
string CodedTable(const vector<tuple<char,char,size_t>> &table);
string ReadFile();
char coded_char(const vector<tuple<char,char,size_t>> &table, const char &c);
void WriteFile(const string &out);

int main(){
    string input_text = ReadFile();
    string output_text;
    vector<tuple<char,char,size_t>> table;

    table = CreateTable(input_text);
    output_text = Coder(table,input_text);
    cout << "\n" << output_text << "\n" << endl;
    WriteFile(output_text);
 
    return 0;
}
vector<tuple<char,char,size_t>> CreateTable(const string &text){
    vector<tuple<char,char,size_t>> table(256);

    for(size_t i = 0;i<table.size();i++){
        get<0>(table[i]) = i;
	    get<2>(table[i]) = 0;
        get<1>(table[i]) = i;
    }
    for(size_t i = 0;i<text.size();i++){
        get<2>(table.at(text[i])) += 1;
    }
    stable_sort(table.begin(),table.end(), [](const tuple<char,char,size_t> &a, const tuple<char,char,size_t> &b){
        return get<2>(a) > get<2>(b);
    });
    for(size_t i = 0;i<table.size();i++){
        get<1>(table[i]) += (i * i) % 256; //Soma o caractere original á i(index na table) gerando não linearidade Ex(a maior frequencia, c segunda maior frequencia): a -> 97 + 0 % 256 = 97 c -> 99 + 1 % 256 = 100
    }

    return table;
}
string Coder(const vector<tuple<char,char,size_t>> &table,const string &text){
    string coded_text;
    size_t pos_table;
    pos_table = text.size() - get<2>(table[0]);
    for(size_t i = 0;i<pos_table;i++){
        coded_text += coded_char(table,text[i]);
    }
    coded_text += CodedTable(table);
    for(size_t i = pos_table;i<text.size();i++){
        coded_text += coded_char(table,text[i]);
    }
    return coded_text;
}
void ShowTable(const vector<tuple<char,char,size_t>> &table){
    cout << "-------------Table-------------\n";
    for(size_t i = 0;i<table.size();i++){
        cout << "TextAlphabet: " << get<0>(table[i]) << "\nCodedAlphabet: " << get<1>(table[i]) << "\nFrequency: " << get<2>(table[i]) << "\n";
    }
}
string CodedTable(const vector<tuple<char,char,size_t>> &table){
    string coded_table;
    coded_table += "dsar";
    for(size_t i = 0;i<table.size();i++){
        coded_table += get<0>(table[i]);
        coded_table += get<1>(table[i]);
    }
    coded_table += "ndel";
    return coded_table;
}
string ReadFile(){
    ifstream fp("input.text");
    string readed;
    string out;
    if(!fp){
        cout << "Error: File has nothing" << endl;
        return "";
    }
    while(getline(fp,readed)){
        out += readed;
    }
    fp.close();
    return out;
}
void WriteFile(const string &out){
    ofstream fp("encrypted.text");
    fp << out;
    fp.close();
}
char coded_char(const vector<tuple<char,char,size_t>> &table,const char &c){
    for(size_t i = 0;i<table.size();i++){
        if(get<0>(table[i]) == c)return get<1>(table[i]);
    }
    return c;
}

#include <iostream>
#include <vector>
#include <utility>
#include <tuple>
#include <fstream>

using namespace std;

string ReadFile();
vector<pair<char,char>> MakeTable(string &text); //Não vou usar const pois vou deletar a table de dentro do texto
string ShowTable(const vector<pair<char,char>> &table);
void SaveTable(const vector<pair<char,char>> &table);
void SaveDecode(const vector<pair<char,char>> &table,const string &text);
string Decode(const vector<pair<char,char>> &table,const string &text);

int main(){
    string encrypted_text = ReadFile();
    vector<pair<char,char>> table = MakeTable(encrypted_text);
    //cout << ShowTable(table); // Mostra char decodificado : char codificado
    cout << encrypted_text << '\n'; // Mostra texto sem table
    
    SaveTable(table);
    SaveDecode(table,encrypted_text);

    return 0;
}
string ReadFile(){
    string readed;
    string out;
    ifstream fp("encrypted.text");
    if(!fp){
        cout << "Error: File has nothing" << endl;
        fp.close();
        return "";
    }
    while(getline(fp,readed)){
        out += readed;
    }
    fp.close();
    return out;
}
vector<pair<char,char>> MakeTable(string &text){
    vector<pair<char,char>> out;
    size_t start_table = text.find("dsar");
    size_t end_table = text.find("ndel");
    if(start_table == string::npos){
        cout << "Error: No table to decode" << endl;
        return {};
    }
    size_t j = 0;
    for(size_t i = start_table + 4;i+i<end_table;i+=2){
        out.push_back({text[i],text[i+1]});
        /*
        out[j].first = text[i];
        out[j].second = text[i+1];
        */
        j++;
    }
    cout << out[0].first << endl;
    cout << out[0].second << endl;
    text.erase(start_table,end_table + 4 - start_table);

    return out;
}
string ShowTable(const vector<pair<char,char>> &table){
    string out;
    for(size_t i = 0;i<table.size();i++){
        out += table[i].first;
        out += " : ";
        out += table[i].second;
        out += '\n';
    }
    return out;
}
void SaveTable(const vector<pair<char,char>> &table){
    ofstream fp("key.text");
    fp << ShowTable(table);
    fp.close();
}
string Decode(const vector<pair<char,char>> &table,const string &text){
    string out;
    for(size_t i = 0;i<text.size();i++){
        for(size_t j = 0;j<table.size();j++){
            if(text[i] == table[j].second){
                out += table[j].first;
                break;
            }
        }
    }
    return out;
}
void SaveDecode(const vector<pair<char,char>> &table,const string &text){
    ofstream fp("decripted.text");
    fp << Decode(table,text);

    fp.close();
}

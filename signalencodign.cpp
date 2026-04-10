#include<iostream>
#include<string>
using namespace std;

void nrzi(string s){
    int c=0;
    for(int i=0;i<s.size();i++){
        if(s[i]=='1') c++;
    }
    cout<<"no of transition for nrzi : "<<c<<endl;
}
void nrzl(string s){
    int c=0;
    for(int i=1;i<s.size();i++){
        if(s[i]!=s[i-1]) c++;
    }
    cout<<"no of transition for nrzl : "<<c<<endl;
}

void bipolar(string s){
    int c=0;
    for(int i=1;i<s.size();i++){
        if(s[i]!='0' && s[i-1]=='0'){
            c++;
        }
    }
    cout<<"no of transition for bipolar : "<<c<<endl;
}

void pseudo(string s){
    int c=0;
    for(int i=1;i<s.size();i++){
        if(s[i]!='1' && s[i-1]=='1'){
            c++;
        }
    }
    cout<<"no of transition for pseudo : "<<c<<endl;
}

void manchester(string s){
    int n=s.size();
    int c=n;
    for(int i=1;i<n;i++){
        if(s[i]==s[i-1]) c++;
    }
    cout<<"no of transition for manchester : "<<c<<endl;
}

void diffmanchester(string s){
    int n=s.size();
    int c=n;
    for(int i=1;i<n;i++){
        if(s[i]=='0') c++;
    }
    cout<<"no of transition for diff manchester : "<<c<<endl;
}

int main(){
    string s="10000101111";
    nrzi(s);
    nrzl(s);
    bipolar(s);
    pseudo(s);
    manchester(s);
    diffmanchester(s);
    return 0;
}
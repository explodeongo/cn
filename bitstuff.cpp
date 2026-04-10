#include<iostream>
#include<string>
using namespace std;

string bitStuff(string data){
    string stuffed="";
    int count=0;
    for(int i=0;i<data.size();i++){
        stuffed+=data[i];
        if(data[i]=='1'){
            count++;
            if(count==5){
                stuffed+='0'; // insert 0 after 5 consecutive 1s
                count=0;      // reset count
            }
        } else {
            count=0;
        }
    }
    cout<<"stuffed data   : "<<stuffed<<endl;
    return stuffed;
}

void bitDestuff(string data){
    string destuffed="";
    int count=0;
    for(int i=0;i<data.size();i++){
        destuffed+=data[i];
        if(data[i]=='1'){
            count++;
            if(count==5){
                i++;    // skip the stuffed 0
                count=0;
            }
        } else {
            count=0;
        }
    }
    cout<<"destuffed data : "<<destuffed<<endl;
}

int main(){
    string data;
    cout<<"enter binary data : "; cin>>data;
    string stuffed=bitStuff(data);
    bitDestuff(stuffed);
    return 0;
}
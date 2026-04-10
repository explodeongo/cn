#include<iostream>
#include<string>
using namespace std;
void crc(){
    string msg, div;
    cout<<"enter binary data    : "; cin>>msg;
    cout<<"enter divisor string : "; cin>>div;

    int n=msg.size();
    int d=div.size();

    string temp=msg;
    for(int i=0;i<d-1;i++) temp+='0';

    for(int i=0;i<n;i++){
        if(temp[i]=='1'){
            for(int j=0;j<d;j++)
                temp[i+j]=((temp[i+j]-'0')^(div[j]-'0'))+'0';
        }
    }

    string remainder=temp.substr(n,d-1);
    cout<<"crc remainder  : "<<remainder<<endl;
    cout<<"data to be sent: "<<msg+remainder<<endl;
}

int main(){
   
    cout<<"\n=== CRC ==="<<endl;
    crc();

    return 0;
}
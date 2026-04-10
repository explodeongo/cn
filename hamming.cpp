#include<iostream>
#include<string>
#include<cmath>
using namespace std;

void hammingEncode(string data){
    int d=data.size();
    int r=0;

    // find number of parity bits needed
    while(pow(2,r) < d+r+1) r++;

    // build codeword with parity positions empty
    string code(d+r+1, '0');
    int j=0;
    for(int i=1; i<=d+r; i++){
        // skip parity positions (powers of 2)
        if((i & (i-1))==0) continue;
        code[i]=data[j++];
    }

    // calculate parity bits
    for(int i=0; i<r; i++){
        int pos=pow(2,i);
        int count=0;
        for(int k=1; k<=d+r; k++){
            if(k & pos)
                if(code[k]=='1') count++;
        }
        code[pos]=(count%2==0)?'0':'1';
    }

    cout<<"hamming code     : ";
    for(int i=1; i<=d+r; i++) cout<<code[i];
    cout<<endl;
}

void hammingCheck(string recv){
    int n=recv.size();
    string code(n+1,'0');
    for(int i=1;i<=n;i++) code[i]=recv[i-1];

    // find number of parity bits
    int r=0;
    while(pow(2,r)<=n) r++;

    // calculate syndrome
    int error=0;
    for(int i=0;i<r;i++){
        int pos=pow(2,i);
        int count=0;
        for(int k=1;k<=n;k++){
            if(k & pos)
                if(code[k]=='1') count++;
        }
        if(count%2!=0) error+=pos;
    }

    if(error==0){
        cout<<"no error detected"<<endl;
        cout<<"correct code     : "<<recv<<endl;
    } else {
        cout<<"error detected at position : "<<error<<endl;
        // flip the error bit
        code[error]=(code[error]=='0')?'1':'0';
        cout<<"corrected code   : ";
        for(int i=1;i<=n;i++) cout<<code[i];
        cout<<endl;
    }
}

int main(){
    string data, recv;

    cout<<"enter data bits  : "; cin>>data;
    hammingEncode(data);

    cout<<"enter received code : "; cin>>recv;
    hammingCheck(recv);

    return 0;
}
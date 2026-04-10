#include<iostream>
#include<string>
using namespace std;

void simpleParity(string s){
    int c=0;
    for(int i=0;i<s.size();i++)
        if(s[i]=='1') c++;
    if(c%2==0) cout<<"parity bit : 0"<<endl;
    else        cout<<"parity bit : 1"<<endl;
}

void twoDParity(string s, int row, int col){
    int arr[row][col];
    int k=0;
    for(int i=0;i<row;i++)
        for(int j=0;j<col;j++)
            arr[i][j]=s[k++]-'0';

    cout<<"row parities : ";
    for(int i=0;i<row;i++){
        int c=0;
        for(int j=0;j<col;j++)
            if(arr[i][j]==1) c++;
        cout<<c%2<<" ";
    }
    cout<<endl;

    cout<<"col parities : ";
    for(int j=0;j<col;j++){
        int c=0;
        for(int i=0;i<row;i++)
            if(arr[i][j]==1) c++;
        cout<<c%2<<" ";
    }
    cout<<endl;
}
void checksum(){
    string s1, s2;
    cout<<"enter 8 bit sender data   : "; cin>>s1;
    cout<<"enter 8 bit receiver data : "; cin>>s2;

    // convert binary string to int
    int val1=0, val2=0;
    for(int i=0;i<8;i++) val1=val1*2+(s1[i]-'0');
    for(int i=0;i<8;i++) val2=val2*2+(s2[i]-'0');

    // sender: ones complement of data
    int sc = (~val1) & 0xFF;  // 0xFF = 11111111 = keep 8 bits

    // receiver: add data + checksum, wraparound, complement
    int sum = val2 + sc;
    if(sum > 255) sum = (sum & 0xFF) + 1;  // wraparound carry
    int rc = (~sum) & 0xFF;

    // print sender checksum
    cout<<"sender checksum   : ";
    for(int i=7;i>=0;i--) cout<<((sc>>i)&1);
    cout<<endl;

    // print receiver checksum
    cout<<"receiver checksum : ";
    for(int i=7;i>=0;i--) cout<<((rc>>i)&1);
    cout<<endl;

    if(rc==0) cout<<"result : no error"<<endl;
    else      cout<<"result : error detected"<<endl;
}

void crc(){
    string msg, div;
    cout<<"enter binary data    : "; cin>>msg;
    cout<<"enter divisor string : "; cin>>div;

    int n=msg.size();
    int d=div.size();

    string temp=msg;
    for(int i=0;i<d-1;i++) temp+='0';

    for(int i=0;i<=n-1;i++){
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
    string s;
    int row,col;

    cout<<"=== Simple Parity ==="<<endl;
    cout<<"enter data : "; cin>>s;
    simpleParity(s);

    cout<<"\n=== Two Dimensional Parity ==="<<endl;
    cout<<"enter data : "; cin>>s;
    cout<<"enter rows : "; cin>>row;
    cout<<"enter cols : "; cin>>col;
    twoDParity(s,row,col);

    cout<<"\n=== Checksum ==="<<endl;
    checksum();

    cout<<"\n=== CRC ==="<<endl;
    crc();

    return 0;
}
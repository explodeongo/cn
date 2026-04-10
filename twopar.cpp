
#include<iostream>
#include<string>
using namespace std;
void twoDParity(string s, int row, int col){
    int arr[row][col];
    int k=0;
    for(int i=0;i<row;i++)
        for(int j=0;j<col;j++)
            arr[i][j]=s[k++]-'0';

    // calculate row parities
    int rp[row];
    for(int i=0;i<row;i++){
        int c=0;
        for(int j=0;j<col;j++)
            if(arr[i][j]==1) c++;
        rp[i]=c%2;
    }

    // calculate col parities
    int cp[col];
    for(int j=0;j<col;j++){
        int c=0;
        for(int i=0;i<row;i++)
            if(arr[i][j]==1) c++;
        cp[j]=c%2;
    }

    // print data grid with row parity
    cout<<"\ndata grid with parity :\n";
    for(int i=0;i<row;i++){
        for(int j=0;j<col;j++)
            cout<<arr[i][j]<<" ";
        cout<<"| "<<rp[i]<<endl;
    }

    // print col parity row at bottom
    cout<<"-------------------\n";
    for(int j=0;j<col;j++) cout<<cp[j]<<" ";

    // corner parity (parity of col parities)
    int corner=0;
    for(int j=0;j<col;j++) if(cp[j]==1) corner++;
    cout<<"| "<<corner%2<<endl;

    cout<<"\nfull transmitted data :\n";
    // print data + row parity
    for(int i=0;i<row;i++){
        for(int j=0;j<col;j++) cout<<arr[i][j];
        cout<<rp[i]<<" ";
    }
    // print col parity + corner
    for(int j=0;j<col;j++) cout<<cp[j];
    cout<<corner%2<<endl;
}

int main(){
    string s;
    int row, col;
    cout<<"enter data : "; cin>>s;
    cout<<"enter rows : "; cin>>row;
    cout<<"enter cols : "; cin>>col;
    twoDParity(s, row, col);
    return 0;
}  
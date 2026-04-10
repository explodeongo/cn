#include<iostream>
#include<algorithm>
using namespace std;

int main(){
    int packets[]={20,19,23,30,10,10,5};
    int n=7;
    int rate=30, buffer=150;

    int curr=0, iter=0;

    cout<<"Leaky Bucket Simulation\n";

    for(int i=0;i<n;i++){
        iter++;
        cout<<"Iteration "<<iter<<" | packet : "<<packets[i]<<" | buffer : "<<curr<<"\n";
        if(curr+packets[i]<=buffer){
            curr+=packets[i];
            cout<<"Packet "<<packets[i]<<" accepted. Buffer : "<<curr<<"\n";
        } else {
            cout<<"Packet "<<packets[i]<<" dropped! Buffer full\n";
        }
        // leak at rate buffer after just print buffer and curr here 
        int sent=min(curr,rate);
        curr-=sent;
        cout<<"Sent "<<sent<<" | Remaining : "<<curr<<"\n\n";
    }
    cout<<"Total iterations : "<<iter<<endl;
    return 0;
}
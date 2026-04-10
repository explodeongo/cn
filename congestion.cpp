#include<iostream>
#include<queue>
using namespace std;

void leakyBucket(int rate, int cap, queue<int> q){
    int curr=0;
    int t=1;
    while(!q.empty() || curr>0){
        cout<<"At time "<<t<<" : "<<endl;
        if(!q.empty()){
            int s2=q.front();
            if(curr+s2<=cap){
                curr+=s2;
                cout<<"Packet of size "<<s2<<" Accepted. Bucket : "<<curr<<endl;
            } else {
                cout<<"Packet of size "<<s2<<" Dropped."<<endl;
            }
            q.pop();
        }
        if(curr>0){
            int sent=min(curr,rate);
            curr-=sent;
            cout<<sent<<" bytes sent. Remaining : "<<curr<<endl;
        } else {
            cout<<"0 bytes sent. Bucket empty."<<endl;
        }
        cout<<endl;
        t++;
    }
}

void tokenBucket(int rate, int cap, queue<int> q){
    int tokens=0;
    int t=1;
    while(!q.empty()){
        cout<<"At time "<<t<<" : "<<endl;
        tokens=min(tokens+rate, cap);
        cout<<"Tokens available : "<<tokens<<endl;
        int s2=q.front();
        if(s2>cap){
            cout<<"Packet of size "<<s2<<" Dropped (Exceeds max capacity)."<<endl;
            q.pop();
        } else if(s2<=tokens){
            cout<<"Packet of size "<<s2<<" Sent."<<endl;
            tokens-=s2;
            q.pop();
        } else {
            cout<<"Packet of size "<<s2<<" Waiting."<<endl;
        }
        cout<<endl;
        t++;
    }
}

int main(){
    int rate, cap, n, s2;
    queue<int> q;

    cout<<"Enter bucket capacity   : "; cin>>cap;
    cout<<"Enter output rate       : "; cin>>rate;
    cout<<"Enter number of packets : "; cin>>n;
    cout<<"Enter packet sizes      : ";
    for(int i=0; i<n; i++){
        cin>>s2;
        q.push(s2);
    }
    leakyBucket(rate, cap, q);

    while(!q.empty()) q.pop();
    cout<<"Enter max token capacity    : "; cin>>cap;
    cout<<"Enter token generation rate : "; cin>>rate;
    cout<<"Enter number of packets     : "; cin>>n;
    cout<<"Enter packet sizes          : ";
    for(int i=0; i<n; i++){
        cin>>s2;
        q.push(s2);
    }
    tokenBucket(rate, cap, q);

    return 0;
}
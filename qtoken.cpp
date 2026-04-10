#include<iostream>
using namespace std;

int main(){
    int packets[]={200,300,400,100,100,100,700,300,300,200};
    int n=10;
    int tokens=3, rate=1, iter=0;

    cout<<"Token Bucket Simulation\n";
    cout<<"========================\n";

    int i=0;
    while(i<n){
        iter++;
        cout<<"Iteration "<<iter<<" | tokens : "<<tokens<<"\n";
        if(tokens>=packets[i]){
            tokens-=packets[i];
            cout<<"Packet "<<packets[i]<<" sent\n";
            i++;
        } else {
            cout<<"Packet "<<packets[i]<<" waiting, not enough tokens\n";
            tokens+=rate; // generate token after 2ms wait
        }
    }
    cout<<"Total iterations : "<<iter<<endl;
    return 0;
}
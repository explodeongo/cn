#include<iostream>
#include<cmath>
using namespace std;

double shannon_capacity(double B, double S, double N){
    return B * log2(1 + S/N);
    //double snr=pow(10, snrDB/10); 
    //if bandwidth is in mega herts multiple by 2*10^6
}

int main(){
    double B, S, N;
    cout<<"enter bandwidth (hz)      : "; cin>>B;
    cout<<"enter signal power        : "; cin>>S;
    cout<<"enter noise power         : "; cin>>N;

    cout<<"channel capacity          : "<<shannon_capacity(B,S,N)<<" bps"<<endl;

    return 0;
}
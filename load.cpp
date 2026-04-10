#include<iostream>
#include<vector>
#include<cstdlib>
#include<ctime>
using namespace std;

void randomSelect(int cap, vector<int> size){
    int waiting=0;
    for(int i=0;i<size.size();i++) waiting+=size[i];

    int sum=waiting;
    while(waiting>cap){
        int idx=rand()%size.size();
        cout<<"Dropped packet "<<idx+1<<" of size "<<size[idx]<<endl;
        waiting-=size[idx];
        size.erase(size.begin()+idx);
    }
    cout<<"Total dropped : "<<sum-waiting<<endl;
}

void applicationBased(int cap, vector<int> size, vector<int> type){
    int waiting=0;
    for(int i=0;i<size.size();i++) waiting+=size[i];

    int sum=waiting;
    while(waiting>cap){
        int idx=0;
        for(int i=1;i<size.size();i++)
            if(type[i]<type[idx]) idx=i;
        cout<<"Dropped packet "<<idx+1<<" of size "<<size[idx]<<" type "<<type[idx]<<endl;
        waiting-=size[idx];
        size.erase(size.begin()+idx);
        type.erase(type.begin()+idx);
    }
    cout<<"Total dropped : "<<sum-waiting<<endl;
}

void priorityBased(int cap, vector<int> size, vector<int> pri){
    int waiting=0;
    for(int i=0;i<size.size();i++) waiting+=size[i];

    int sum=waiting;
    while(waiting>cap){
        int idx=0;
        for(int i=1;i<size.size();i++)
            if(pri[i]<pri[idx]) idx=i;
        cout<<"Dropped packet "<<idx+1<<" of size "<<size[idx]<<" priority "<<pri[idx]<<endl;
        waiting-=size[idx];
        size.erase(size.begin()+idx);
        pri.erase(pri.begin()+idx);
    }
    cout<<"Total dropped : "<<sum-waiting<<endl;
}

void randomEarly(int cap, vector<int> size){
    int threshold=cap*0.9;
    int curr=0, dropped=0;
    for(int i=0;i<size.size();i++){
        if(curr+size[i]<=threshold){
            curr+=size[i];
            cout<<"Packet "<<i+1<<" of size "<<size[i]<<" accepted\n";
        } else {
            dropped+=size[i];
            cout<<"Packet "<<i+1<<" of size "<<size[i]<<" dropped (RED)\n";
        }
    }
    cout<<"Total dropped : "<<dropped<<endl;
}

void menu(){
    cout<<"\n1. Random Selection\n";
    cout<<"2. Application Based\n";
    cout<<"3. Priority Based\n";
    cout<<"4. Random Early Detection\n";
    cout<<"0. Exit\n";
}

int main(){
    srand(time(0));
    int cap, n, opt;
    cout<<"Enter buffer capacity   : "; cin>>cap;
    cout<<"Enter number of packets : "; cin>>n;

    vector<int> size(n), type(n), pri(n);

    cout<<"Enter packet sizes : ";
    for(int i=0;i<n;i++) cin>>size[i];

    cout<<"Enter app types (1=video 2=audio 3=text) : ";
    for(int i=0;i<n;i++) cin>>type[i];

    cout<<"Enter priorities (1-5) : ";
    for(int i=0;i<n;i++) cin>>pri[i];

    menu();
    do{
        cout<<"Select option : "; cin>>opt;
        switch(opt){
            case 1: randomSelect(cap,size);           break;
            case 2: applicationBased(cap,size,type);  break;
            case 3: priorityBased(cap,size,pri);      break;
            case 4: randomEarly(cap,size);            break;
            case 0: break;
            default: cout<<"Invalid input\n";
        }
    }while(opt!=0);

    return 0;
}
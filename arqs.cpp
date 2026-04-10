#include<iostream>
#include<thread>
#include<chrono>
#include<cstdlib>
#include<vector>
#include<algorithm>
using namespace std;

bool isLost(){
    return rand()%10 < 3;  // 30% loss rate
}

void stopAndWait(int frames){
    cout<<"\n--- Stop and Wait ARQ ---\n";
    for(int i=0; i<frames; i++){
        cout<<"Sending frame "<<i<<"...\n";
        if(isLost()){
            this_thread::sleep_for(chrono::milliseconds(500));
            cout<<"Frame lost! Resending...\n";
            i--;
        } else {
            this_thread::sleep_for(chrono::milliseconds(500));
            cout<<"Acknowledgement received\n";
        }
    }
}

void goBackN(int frames, int windowSize){
    cout<<"\n--- Go Back N ARQ ---\n";
    int base=0;
    while(base<frames){
        cout<<"Sending frames: ";
        for(int i=base; i<min(base+windowSize,frames); i++)
            cout<<i<<" ";
        cout<<endl;

        for(int i=base; i<min(base+windowSize,frames); i++){
            if(isLost()){
                cout<<"Frame "<<i<<" lost! Resending from frame "<<i<<endl;
                this_thread::sleep_for(chrono::milliseconds(500));
                break;
            } else {
                cout<<"Ack received for frame "<<i<<endl;
                this_thread::sleep_for(chrono::milliseconds(500));
                base++;  // only move base forward on success
            }
        }
    }
}

void selectiveRepeat(int frames, int windowSize){
    cout<<"\n--- Selective Repeat ARQ ---\n";
    vector<bool> ack(frames, false);
    int base=0;
    while(base<frames){
        for(int i=base; i<min(base+windowSize,frames); i++){
            if(!ack[i]){
                cout<<"Sending frame "<<i<<"...\n";
                if(isLost()){
                    cout<<"Frame "<<i<<" lost! Resending later\n";
                    this_thread::sleep_for(chrono::milliseconds(500));
                } else {
                    cout<<"Ack received for frame "<<i<<endl;
                    ack[i]=true;
                    this_thread::sleep_for(chrono::milliseconds(500));
                }
            }
        }
        while(base<frames && ack[base]) base++;
    }
}

int main(){
    srand(static_cast<unsigned int>(time(0)));
    int totalFrames, windowSize;

    cout<<"Enter number of frames to send : "; cin>>totalFrames;
    cout<<"Enter size of window           : "; cin>>windowSize;

    stopAndWait(totalFrames);
    goBackN(totalFrames, windowSize);
    selectiveRepeat(totalFrames, windowSize);

    return 0;
}
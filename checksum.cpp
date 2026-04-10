#include <iostream>
#include <vector>
using namespace std;

// binary addition with wrap-around
string add(string a, string b) {
    string res = "";
    int carry = 0;

    for(int i = 7; i >= 0; i--) {
        int s = (a[i]-'0') + (b[i]-'0') + carry;
        res = char((s % 2) + '0') + res;
        carry = s / 2;
    }

    // wrap-around carry
    if(carry) {
        for(int i = 7; i >= 0; i--) {
            if(res[i] == '0') {
                res[i] = '1';
                break;
            } else {
                res[i] = '0';
            }
        }
    }

    return res;
}

// 1's complement
string complement(string s) {
    for(int i = 0; i < 8; i++)
        s[i] = (s[i] == '0') ? '1' : '0';
    return s;
}

int main() {
    int n;
    cout << "Enter number of data words: ";
    cin >> n;

    vector<string> data(n);
    string sum = "00000000";

    // 🔹 Sender
    cout << "Enter data:\n";
    for(int i = 0; i < n; i++) {
        cin >> data[i];
        sum = add(sum, data[i]);
    }

    string checksum = complement(sum);

    cout << "\nChecksum: " << checksum << endl;

    cout << "\nData sent (with checksum):\n";
    for(int i = 0; i < n; i++)
        cout << data[i] << " ";
    cout << checksum << endl;

    // 🔹 Receiver
    cout << "\nEnter received data words:\n";

    string received_sum = "00000000";
    string received;

    for(int i = 0; i < n; i++) {
        cin >> received;
        received_sum = add(received_sum, received);
    }

    cout << "Enter received checksum: ";
    string recv_checksum;
    cin >> recv_checksum;

    received_sum = add(received_sum, recv_checksum);

    if(received_sum == "11111111")
        cout << "\nNo Error\n";
    else
        cout << "\nError Detected\n";

    return 0;
}
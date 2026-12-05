#include <iostream>

using namespace std;

int main() {
    int totalFrames, lossPos;
    cout << "Enter number of frames to send: ";
    cin >> totalFrames;
    cout << "Enter frame error/loss position (0 for none): ";
    cin >> lossPos;

    cout << "Window Size (W): 1" << endl;
    cout << "Sequence Numbers: Alternating (0, 1, 0, 1...)" << endl << endl;

    int seq = 0;
    for (int i = 1; i <= totalFrames; i++) {
        cout << "Frame " << i << " -> Sending Frame (Seq No: " << seq << ")..." << endl;
        if (lossPos != 0 && i == lossPos) {
            cout << "Frame (Seq No: " << seq << ") lost in transit!" << endl;
            cout << "Timeout! No ACK received. Retransmitting Frame (Seq No: " << seq << ")..." << endl;
            cout << "Receiver: Received Frame with Seq No: " << seq << ". Sent ACK (Next expected: " << 1 - seq << ")" << endl;
            cout << "Sender: Received ACK. Frame delivered successfully." << endl << endl;
            seq = 1 - seq;
        } else {
            cout << "Receiver: Received Frame with Seq No: " << seq << ". Sent ACK (Next expected: " << 1 - seq << ")" << endl;
            cout << "Sender: Received ACK. Frame delivered successfully." << endl << endl;
            seq = 1 - seq;
        }
    }

    cout << "Transmission complete: " << totalFrames << " frames delivered successfully." << endl;
    return 0;
}

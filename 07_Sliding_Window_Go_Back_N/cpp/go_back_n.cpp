#include <iostream>

using namespace std;

int main() {
    int m, totalFrames, lossPos;
    cout << "Enter sequence bits (m): ";
    cin >> m;
    cout << "Enter total number of frames: ";
    cin >> totalFrames;
    cout << "Enter frame loss position (0 for no loss): ";
    cin >> lossPos;

    int W = (1 << m) - 1;
    cout << "Calculated Window Size (W = 2^m - 1): " << W << endl;

    int base = 0;
    bool lostHandled = false;

    while (base < totalFrames) {
        int end = base + W;
        if (end > totalFrames) {
            end = totalFrames;
        }

        cout << "\nCurrent Window: [";
        for (int i = base; i < end; i++) {
            cout << i << (i < end - 1 ? " " : "");
        }
        cout << "]" << endl;

        int failFrame = -1;
        for (int i = base; i < end; i++) {
            cout << "Sending Frame " << i << "..." << endl;
            if (lossPos != 0 && i == lossPos && !lostHandled) {
                cout << "Frame " << i << " lost in transit!" << endl;
                failFrame = i;
                lostHandled = true;
            } else if (failFrame != -1) {
                cout << "Receiver: Frame " << i << " discarded (out of order, expecting Frame " << failFrame << ")" << endl;
            } else {
                cout << "Receiver: Frame " << i << " received correctly. Sent ACK " << i << endl;
            }
        }

        if (failFrame != -1) {
            cout << "Timeout! No ACK received for Frame " << failFrame << "." << endl;
            cout << "Go-Back-N: Retransmitting window starting from Frame " << failFrame << "..." << endl;
            base = failFrame;
        } else {
            base = end;
        }
    }

    cout << "\nAll frames sent and acknowledged successfully." << endl;
    return 0;
}

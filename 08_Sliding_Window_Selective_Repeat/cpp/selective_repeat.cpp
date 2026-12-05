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

    int W = 1 << (m - 1);
    cout << "Calculated Window Size (W = 2^(m-1)): " << W << endl;

    bool acked[100] = {false};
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

        int lostFrame = -1;
        for (int i = base; i < end; i++) {
            if (!acked[i]) {
                cout << "Sending Frame " << i << "..." << endl;
                if (lossPos != 0 && i == lossPos && !lostHandled) {
                    cout << "Frame " << i << " lost in transit!" << endl;
                    lostFrame = i;
                    lostHandled = true;
                } else {
                    acked[i] = true;
                    if (lostFrame != -1) {
                        cout << "Receiver: Frame " << i << " received and buffered. Sent ACK " << i << endl;
                    } else {
                        cout << "Receiver: Frame " << i << " received correctly. Sent ACK " << i << endl;
                    }
                }
            }
        }

        if (lostFrame != -1) {
            cout << "Timeout! No ACK received for Frame " << lostFrame << "." << endl;
            cout << "Selective Repeat: Retransmitting ONLY Frame " << lostFrame << "..." << endl;
            acked[lostFrame] = true;
            cout << "Receiver: Frame " << lostFrame << " received correctly." << endl;
            cout << "Receiver: Delivering buffered frames [";
            bool first = true;
            for (int i = lostFrame; i < end; i++) {
                if (acked[i]) {
                    if (!first) cout << ", ";
                    cout << i;
                    first = false;
                }
            }
            cout << "] to upper layer." << endl;
        }

        while (base < totalFrames && acked[base]) {
            base++;
        }
    }

    cout << "\nAll frames sent and acknowledged successfully." << endl;
    return 0;
}

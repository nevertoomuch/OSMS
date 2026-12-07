#include <iostream>
#include <string>

using namespace std;

string crcgen(string bits, string g) {
    int length = bits.size();
    int gLength = g.size();

    for (int i = 0; i <= length - gLength; i++) {
        if (bits[i] == '1') {
            for (int j = 0; j < gLength; j++) {
                if (bits[i + j] == g[j]) {
                    bits[i + j] = '0';
                } else {
                    bits[i + j] = '1';
                }
            }
        }
    }

    return bits.substr(length - gLength + 1);
}

int main() {
    const string g = "10011111";
    const string zeros(g.size() - 1, '0');
    const int longLength = 250;
    const int lengths[] = {41, longLength};

    string data(longLength, '0');
    for (int i = 0; i < longLength; i += 2) {
        data[i] = '1';
    }

    cout << "Вариант 21, G = " << g << '\n';

    for (int test = 0; test < 2; test++) {
        int n = lengths[test];
        string payload = data.substr(0, n);
        string crc = crcgen(payload + zeros, g);
        string packet = payload + crc;

        cout << "\nN = " << n << "\nCRC = " << crc << '\n';

        if (crcgen(packet, g) == zeros) {
            cout << "Исходный пакет: ошибка не обнаружена\n";
        } else {
            cout << "Исходный пакет: ошибка обнаружена\n";
        }

        int checks = 1;
        if (n == longLength) {
            checks = packet.size();
        }

        int detected = 0;
        for (int i = 0; i < checks; i++) {
            string received = packet;
            if (received[i] == '0') {
                received[i] = '1';
            } else {
                received[i] = '0';
            }

            if (crcgen(received, g) != zeros) {
                detected++;
            }
        }

        cout << "Обнаружено: " << detected << '\n';
        cout << "Пропущено: " << checks - detected << '\n';
    }
}
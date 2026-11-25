#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

const int N = 255;

vector<int> gold(int x, int y) {
    int X[8], Y[8];
    for (int i = 0; i < 8; i++) {
        X[i] = (x >> (7 - i)) & 1;
        Y[i] = (y >> (7 - i)) & 1;
    }
    cout << "| Такт | x1-----------x8 | y1-----------y8 | fbx | fby | Выход |\n";
    vector<int> out;
    for (int t = 1; t <= N; t++) {
        int bit = X[7] ^ Y[7];
        int fx = X[3] ^ X[4];
        int fy = Y[1] ^ Y[4];
        out.push_back(bit);
        cout << "| " << setw(4) << t << " | ";
        for (int i = 0; i < 8; i++) cout << X[i] << ' ';
        cout << "| ";
        for (int i = 0; i < 8; i++) cout << Y[i] << ' ';
        cout << "| " << setw(3) << fx << " | " << setw(3) << fy
             << " | " << setw(5) << bit << " |\n";
        for (int i = 0; i < 7; i++) {
            X[7 - i] = X[6 - i];
            Y[7 - i] = Y[6 - i];
        }
        X[0] = fx;
        Y[0] = fy;
    }
    return out;
}

double corr(const vector<int>& a, const vector<int>& b, int shift) {
    int match = 0, miss = 0;
    for (int i = 0; i < N; i++) {
        if (a[i] == b[(i + shift) % N]) 
        match++;
        else miss++;
    }
    return double(match - miss) / N;
}

bool checkBalance(const vector<int>& s) {
    int ones = 0;
    for (int i = 0; i < s.size(); i++) {
        int b = s[i];
        ones += b;
    }
    int zeros = (int)s.size() - ones;
    int diff = abs(ones - zeros);
    cout << "Сбалансированность:" << endl;
    cout << "Единиц: " << ones << endl;
    cout << "Нулей: " << zeros << endl;
    cout << "Разница: " << diff << endl;
    if (diff <= 1) {
        cout << "Выполняется" << endl;
    } else {
        cout << "Не выполняется" << endl;
    }
    return diff <= 1;
}

bool checkRuns(const vector<int>& s) {
    int cnt[N + 1] = {0};   
    int total = 0;          
    int len = 1;            

    for (int i = 1; i < N; i++) {
        if (s[i] == s[i - 1]) {
            len++;              
        } else {
            cnt[len]++;         
            total++;
            len = 1;            
        }
    }
    cnt[len]++;                 
    total++;
    cout << "Всего циклов: " << total << endl;
    cout << "Длина | Кол-во | Доля  | Идеал" << endl;
    bool ok = true;
    for (int L = 1; L <= N; L++) {
        double f = double(cnt[L]) / total;
        double ideal = pow(0.5, L);
        double exp = total * ideal;                 
        if (fabs(cnt[L] - exp) > 1.5 * sqrt(exp)) ok = false;
        if (cnt[L] == 0) continue;                       
        cout << setw(5) << L << " | " << setw(6) << cnt[L] << " | "
             << fixed << setprecision(3) << f << " | " << ideal << endl;
    }
    cout << (ok ? "Выполняется" : "Не выполняется") << endl;
    return ok;
}

bool checkCorrelation(const vector<int>& s) {
    double maxSide = 0;
    for (int k = 1; k < N; k++) {
        double val = fabs(corr(s, s, k));
        if (val > maxSide) maxSide = val;
    }
    cout << "Корреляция:" << endl;
    cout << "R(0) = " << fixed << setprecision(3) << corr(s, s, 0) << endl;
    cout << "Максимальный боковой лепесток |R(k!=0)| = " << maxSide << endl;
    if (maxSide < 0.5) {
        cout << "Выполняется (пик резко выделяется)" << endl;
    } else {
        cout << "Не выполняется" << endl;
    }
    return maxSide < 0.5;
}

int main() {
    int x1 = 0b10010010, y1 = 0b10101010;
    int x2 = 0b10011110, y2 = 0b11010001;
    //cout << "Последовательность 1: x = 21, y = 28\n";
    vector<int> s1 = gold(x1, y1);
    //cout << "Результат: ";
    //for (int i = 0; i < N; i++) cout << s1[i];
    //cout << "\n\n";
    //cout << "Последовательность 2: x = 22, y = 23\n";
    vector<int> s2 = gold(x2, y2);
    //cout << "Результат: ";
    //for (int i = 0; i < N; i++) cout << s2[i];
    //cout << "\n\n";
    cout << "Свойства последовательности 1:" << endl;
    checkBalance(s1);
    checkRuns(s1);
    checkCorrelation(s1);

    bool balance1 = checkBalance(s1);
    bool runs1 = checkRuns(s1);
    bool corr1 = checkCorrelation(s1);
    if (balance1 && runs1 && corr1)
        cout << "Последовательность 1 является ПСП" << endl;
    else
        cout << "Последовательность 1 не является ПСП" << endl;


    cout << "\n";
    cout << "Свойства последовательности 2:" << endl;
    checkBalance(s2);
    checkRuns(s2);
    checkCorrelation(s2);
    cout << "\n";


    bool balance2 = checkBalance(s2);
    bool runs2 = checkRuns(s2);
    bool corr2 = checkCorrelation(s2);
    if (balance2 && runs2 && corr2)
        cout << "Последовательность 2 является ПСП" << endl;
    else
        cout << "Последовательность 2 не является ПСП" << endl;


    //cout << "Автокорреляция последовательности 1\n";
    //cout << "Сдвиг |";
    //for (int i = 0; i < N; i++) cout << setw(3) << ("b" + to_string(i + 1)) << " |";
    //cout << " R(k)\n";
    //for (int k = 0; k < N; k++) {
    //    cout << setw(5) << k << " |";
    //    for (int i = 0; i < N; i++) cout << setw(3) << s1[(i + k) % N] << " |";
    //    cout << fixed << setprecision(4) << setw(8) << corr(s1, s1, k) << '\n';
    //}

    //cout << "\nВзаимная корреляция последовательностей 1 и 2\n";
    //cout << "Сдвиг | R\n";
    //for (int k = 0; k < N; k++)
        //cout << setw(5) << k << " | " << fixed << setprecision(4) << corr(s1, s2, k) << '\n';

    //cout << "\nВзаимная корреляция при нулевом сдвиге: "
         //<< fixed << setprecision(4) << corr(s1, s2, 0) << '\n';
         
    return 0;
}
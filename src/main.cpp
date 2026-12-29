#include <iostream>
#include <cmath>
#include <vector>
#include <complex>
using namespace std;

// Generate a sine wave
vector<double> generateSine(double A, double f, double fs, int N){
    constexpr double PI = 3.14159265358979323846;
    vector <double> signal(N);

    for(int n = 0;n < N;n++){
        double t = n / fs;
        signal[n] = A * sin(2 * PI * f * t);
    }
    return signal;
}

//Generate a Cosine wave
vector<double> generatecosine(double A, double f, double fs, int N){
    constexpr double PI = 3.14159265358979323846;
    vector <double> signal(N);

    for(int n = 0;n < N;n++){
        double t = n / fs;
        signal[n] = A * cos(2 * PI * f * t);
    }
    return signal;
}

//Generate IQ signal
vector<complex<double>> generateComplexsignal(const vector<double> &cosinesignal,const vector<double> &sineSignal){
    vector<complex<double>> Complexsignal (sineSignal.size());
    for(int n = 0;n < sineSignal.size();n++){
        Complexsignal[n] = complex<double>(cosinesignal[n],sineSignal[n]);
    }
    return Complexsignal;
}

int main(){
    // Parameters List
    double A,f,fs;
    int N;

    cout << "Enter Signal Paramaters" << endl;
    while(true){
        cout << "Amplitude(A): ";
        cin >> A;
        if(cin.fail() || A == 0){
            cout << "Invalid Amplitude value!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
        }
        else{
            break;
        }
    }
    while(true){
        cout << "Frequency(f): ";
        cin >> f;
        if(cin.fail() || f <= 0){
            cout << "Invalid Frequency value!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
        }
        else{
            break;
        }
    }
    while(true){
        cout << "Sampling rate(fs): ";
        cin >> fs;
        if(cin.fail() || fs <= 0){
            cout << "Invalid Sample rate value!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
        }
        else{
            break;
        }
    }
    while(true){
        cout << "Number of Samples(N): ";
        cin >> N;
        if(cin.fail() || N <= 0){
            cout << "Invalid Amplitude value!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
        }
        else{
            break;
        }
    }
    vector<double> sineSignal = generateSine(A,f,fs,N);
    vector<double> cosinesignal = generatecosine(A,f,fs,N);

    vector<complex<double>> IQsignal = generateComplexsignal(cosinesignal,sineSignal);

    for(int n = 0;n<N;n++){
        cout << IQsignal[n] << endl;
    }

    return 0;
}

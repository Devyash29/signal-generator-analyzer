#include <iostream>
#include <cmath>
#include <vector>
#include <complex>
#include <limits>
using namespace std;

constexpr double PI = 3.14159265358979323846;

// Generate a sine wave
vector<double> generateSine(double A, double f, double fs, int N){
    if(N <= 0 || fs <= 0.0){
        return{};
    }
    vector <double> signal(N);

    for(int n = 0;n < N;n++){
        double t = n / fs;
        signal[n] = A * sin(2 * PI * f * t);
    }
    return signal;
}

//Generate a Cosine wave
vector<double> generateCosine(double A, double f, double fs, int N){
    if(N <= 0 || fs <= 0.0){
        return{};
    }
    vector <double> signal(N);
    for(int n = 0;n < N;n++){
        double t = n / fs;
        signal[n] = A * cos(2 * PI * f * t);
    }
    return signal;
}

//Generate IQ signal
vector<complex<double>> generatecomplexSignal(const vector<double> &cosineSignal,const vector<double> &sineSignal){
    if(cosineSignal.size() != sineSignal.size()){
        return{};
    }
    vector<complex<double>> complexSignal (sineSignal.size());
    for(size_t n = 0;n < sineSignal.size();n++){
        complexSignal[n] = complex<double>(cosineSignal[n],sineSignal[n]);
    }
    return complexSignal;
}

//Calculate magnitude
vector<double> magnitude(const vector<complex<double>> &iqSignal){
    vector<double> iqMagnitude;
    iqMagnitude.reserve(iqSignal.size());
    for(const complex<double> &v:iqSignal){
        iqMagnitude.push_back(abs(v));
    }
    return iqMagnitude;
}

//Calculate phase 
vector<double> phase(const vector<complex<double>> &iqSignal){
    vector<double> iqphase;
    iqphase.reserve(iqSignal.size());
    constexpr double rad_to_deg = 180.0/PI;

    for(const complex<double> &v:iqSignal){
        iqphase.push_back(arg(v) * rad_to_deg);
    }
    return iqphase;
}

int main(){
    // Parameters List
    double A,f,fs;
    int N;

    cout << "Enter Signal Parameters" << endl;
    while(true){
        cout << "Amplitude(A): ";
        cin >> A;
        if(cin.fail() || A <= 0){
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
        if(cin.fail() || fs <= 2 * f){    //Nquist Check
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
            cout << "Invalid Number of Samples value!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
        }
        else{
            break;
        }
    }
    vector<double> sineSignal = generateSine(A,f,fs,N);
    vector<double> cosineSignal = generateCosine(A,f,fs,N);
    vector<complex<double>> iqSignal = generatecomplexSignal(cosineSignal,sineSignal);
    vector<double> iqMagnitude = magnitude(iqSignal);
    vector<double> iqphase = phase(iqSignal);

    for(int n = 0;n < 10 && n < N;n++){
        cout << "n=" << n << " | sin=" << sineSignal[n] << " | cos=" << cosineSignal[n]<< " | mag=" << iqMagnitude[n] << " | phase=" << iqphase[n] << " deg\n";
    }
    return 0;
}

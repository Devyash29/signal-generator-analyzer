#include <iostream>
#include <cmath>
#include <vector>
#include <complex>
#include <limits>
#include <fstream>
#include <string>
#include <iomanip>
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
vector<complex<double>> generateComplexSignal(const vector<double> &cosineSignal,const vector<double> &sineSignal){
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

//Calculate Mean
double mean(const vector <double> &signal){
    if(signal.empty()){
        return 0.0;
    }
    double sum = 0.0;
    for(double sample:signal){
        sum += sample;
    }
    return sum / signal.size();
}

// Calculate Peak
double peak(const vector <double> &signal){
    if(signal.empty()){
        return 0.0;
    }
    double maxPeak = 0.0;
    for(double val:signal){
        if(abs(val) > maxPeak){
            maxPeak = abs(val);
        }
    }
    return maxPeak;
}

//Calculate RMS
double rms(const vector <double> &signal){
    if(signal.empty()){
        return 0.0;
    }
    double sumSquares = 0.0;
    for(double val:signal){
        sumSquares += val * val;
    }
    double meanSquare = sumSquares / signal.size();
    return sqrt(meanSquare);
}

//Calculate Average Power
double power(const vector<complex<double>>& iqSignal) {
    if (iqSignal.empty()) {
        return 0.0;
    }
    double sumPower = 0.0;
    for (const complex<double>& v : iqSignal) {
        sumPower += norm(v); 
    }
    return sumPower / iqSignal.size();
}

//Frequency Estimation
double estimateFrequencyZeroCrossing(const vector <double> &signal,double fs){
    if(signal.size() < 2 || fs <= 0.0){
        return 0.0;
    }
    int crossings = 0;
    size_t firstcrossing = 0;
    size_t lastcrossing = 0;
    for(size_t n = 1;n<signal.size();n++){
        if(signal[n-1] < 0.0 && signal[n] >= 0.0){
            if(crossings == 0){
                firstcrossing = n;
            }
            lastcrossing = n;
            crossings++;
        }
    }
    if(crossings < 2){
        return 0.0;
    }

    double frequency = static_cast<double>(crossings - 1) * fs / (lastcrossing - firstcrossing);
    return frequency;
}

//CSV Export
bool exportToCSV(const string& filename, const vector<complex<double>> &iqSignal, double fs){
    if(iqSignal.empty() || fs <= 0.0){
        return false;
    }

    ofstream file(filename);
    if(!file.is_open()){
        return false;
    }
    file << setprecision(12);
    file << "n,t,I,Q\n";
    for(size_t n = 0; n < iqSignal.size();n++){
        double t = static_cast<double>(n)/fs;
        file << n << "," << t << "," << iqSignal[n].real() << "," << iqSignal[n].imag() << "\n";
    }
    return true;
}

int main(){
    // Parameters List
    double A,f,fs;
    int N;

    cout << "Enter Signal Parameters" << endl;
    while(true){
        cout << "Amplitude(A): ";
        cin >> A;
        if (cin.eof()) {
            return 0;
        }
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
        if (cin.eof()) {
            return 0;
        }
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
        if (cin.eof()) {
            return 0;
        }
        if(cin.fail() || fs <= 2 * f){    //Nyquist Check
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
        if (cin.eof()) {
            return 0;
        }
        if(cin.fail() || N <= 0){
            cout << "Invalid Number of Samples value!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
        }
        else{
            break;
        }
    }
    vector<double> sineSignal = generateSine(A, f, fs, N);
    vector<double> cosineSignal = generateCosine(A, f, fs, N);
    vector<complex<double>> iqSignal = generateComplexSignal(cosineSignal, sineSignal);
    cout << "\n--- Sine Signal Analysis ---\n";
    cout << "Mean:               " << mean(sineSignal) << "\n";
    cout << "Peak:               " << peak(sineSignal) << "\n";
    cout << "RMS:                " << rms(sineSignal) << "\n";
    cout << "IQ Power:           " << power(iqSignal) << "\n";
    double estFreq = estimateFrequencyZeroCrossing(sineSignal, fs);
    if(estFreq == 0){
        cout << "Estimated Freq: Not enough samples\n";
    }
    else{
        cout << "Estimated Freq: " << estFreq << " Hz\n";
    }

    if(exportToCSV("Complex_Signal_Data.csv",iqSignal,fs)){
        cout << "Data is exported to CSV file successfully!\n";
    }
    else{
        cout << "Failed to export CSV\n";
    }

    return 0;
}

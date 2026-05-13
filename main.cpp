#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

struct Sensor {
    int sensor_id;
    float sicaklik;
};

int main() {
    long long studentID;

    cout << "Enter your student ID: ";
    cin >> studentID;

    int N = studentID % 50;
    int E = studentID % 100;

    fstream file("sensors.bin", ios::in | ios::out | ios::binary);

    if (!file) {
        cerr << "Error: The sensors.bin file not foun!" << endl;
        return 1;
    }

    Sensor tempSensor;

    file.seekg(N * sizeof(Sensor), ios::beg);

    file.read(reinterpret_cast<char*>(&tempSensor), sizeof(Sensor));
    float eskiSicaklik = tempSensor.sicaklik;

    tempSensor.sicaklik += E;

    file.seekp(N * sizeof(Sensor), ios::beg);

    file.write(reinterpret_cast<char*>(&tempSensor), sizeof(Sensor));
    file.close();

    string raporAdi = to_string(studentID) + "_Quiz5.txt";
    ofstream rapor(raporAdi);

    if (rapor.is_open()) {
        rapor << "Number: [" << studentID << "]" << endl;
        rapor << "Sensor Index Used in the Process: [" << N << "]" << endl;
        rapor << "First Temperature: [" << fixed << setprecision(2) << eskiSicaklik
               << "] -> New Temperature: [" << tempSensor.sicaklik << "]" << endl;

        rapor.close();
        cout << "The process is complete. The report file has been created: " << raporAdi << endl;
    }

    return 0;
}

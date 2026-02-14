#include <iostream>
#include <random>
#include <iomanip>
#include <fstream>
using namespace std;

int main() {
    random_device rd;// device setup(for seed purposes, as i think)
    mt19937 engine(rd()); // engine initialization with seed from the random device upper
    uniform_real_distribution<double> dist(-1, 1);// here we simply defined the distribution range
    int N = 10000;
    int Nins = 0;
    double x, y;
    int i = 0;
    const double real_pi = 3.14159;

    ofstream my_file("Results.txt");

    my_file << "Pi          " << "N            " << "Accuracy      " << "Time per point (seconds)      " << "Execution time (seconds)" << endl;


    for (int j = 0; j<6; j++) {
        cout << "Enter N number or -1 to exit: ";
        cin >> N;
        if (N!=-1) {
            auto start = chrono::high_resolution_clock::now();
            while (i < N) {
                x = dist(engine);
                y = dist(engine);
                if (x*x + y*y <= 1) {
                    Nins++;
                }
                i++;
            }
            double pi = (4.0 * Nins)/N;
            auto stop  = chrono::high_resolution_clock::now();
            auto ms_int = chrono::duration_cast<chrono::seconds>(stop - start);
            double accuracy = abs(real_pi - pi);
            int exe_time = ms_int.count();
            double time_per_point = (double)exe_time/N;
            cout << "Real value of Pi is: " << real_pi << endl;
            cout << "Estimated value of Pi FOR N=" << N << " equals to: "<< pi << endl;
            my_file << fixed << setprecision(5) << pi << "     ";
            my_file << N << "        ";
            cout << "Accuracy: " << fixed << setprecision(5) << accuracy << endl;
            my_file << accuracy << fixed << setprecision(5) << "       ";
            cout << "Time per point: " << fixed << setprecision(10) << time_per_point << " seconds" << endl;
            my_file << fixed << setprecision(10) << time_per_point << "                    ";
            cout << "Execution time in seconds: " << exe_time;
            my_file << exe_time << endl;


            cout << "\n" << endl;
            i = 0;
            Nins = 0;
        } else {
            cout << "Exiting..." << endl;
            break;
        }
    }
    my_file.close();

    return 0;
}
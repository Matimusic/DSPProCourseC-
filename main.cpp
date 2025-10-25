#include <iostream>
#include<vector>
using namespace std;

class IIRFilter {
private:
    vector<double> b;
    vector<double> a;
    vector<double> x_history;
    vector<double> y_history;

public:
    IIRFilter(vector<double> b_coeffs, vector<double> a_coeffs) {
        b = b_coeffs;
        a = a_coeffs;

        x_history.resize(b.size(), 0.0);
        y_history.resize(a.size(), 0.0);
    }

    double process(double x) {
        x_history.insert(x_history.begin(), x);
        x_history.pop_back();

        double y = 0.0;

        for (size_t i = 0; i < b.size(); i++) {
            y += b[i] * x_history[i];
        }

        for (size_t i = 1; i < a.size(); i++) {
            y -= a[i] * y_history[i];
        }

        y = y / a[0];

        y_history.insert(y_history.begin(), y);
        y_history.pop_back();

        return y;
    }
};

int main() {
    vector<double> b = {0.25, 0.25, 0.25, 0.25};
    vector<double> a = {1.0};

    IIRFilter filter(b, a);

    vector<double> input_signal = {1, 0, 0, 0, 0, 0, 0, 0, 0};

    cout << "Test filtra IIR" << endl;

    for (double sample: input_signal) {
        double y = filter.process(sample);
        cout<< "Input:" << sample << "-> Output: " << y << endl;
    }

    return 0;
}

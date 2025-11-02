#include <iostream>
#include <iostream>
#include <iomanip>
using namespace std;
int main() {
    //Q1 part (a)
    double w = 0.0;
    double b = 0.0;
    double LearningRate = 0.01;
    double x = 3;
    double target = 14;
    double prediction;
    double error; 
    for (int i = 0; i <= 1000; i++) {
        prediction = (w * x) + b;
        error = target - prediction;
        if ((i == 0) || (i % 100 == 0)) {
            cout << fixed << setprecision(6);
            cout << "Step " << i << " : " << "prediction = " << prediction << ", error = " << error << endl;
        }
        w = w + (LearningRate * error * x);
        b = b + (LearningRate * error);
    }
    prediction = (w * x) + b;
    cout << "Final prediction at x = 3 : " << fixed << setprecision(6) << prediction << endl;
    cout << "Target value : " << target << endl;
    cout << "Final w : " << w << ", b : " << b;
	cout << endl;

    //Q1 part (b)
	int correctcount = 0;
	double numbersarray[10];
	cout << "enter 10 integers to test perceptron : " << endl;
	for (int i = 0; i < 10; i++) {
		cout << "digit " << i + 1 << " : ";
		cin >> numbersarray[i];
	}
	for (int i = 0; i < 10; i++) {
		x = numbersarray[i];
		target = (2 * pow(x, 2)) - 4;
		prediction = (w * x) + b;
		if (abs(prediction - target) <= 1.0) {
			correctcount++;
			cout << "integer : " << x << " | " << "prediction : " << fixed << setprecision(6) << prediction << " | " << "target : " << target << endl;
			cout << "it is correct!" << endl;
		}
		else {
			cout << "integer : " << x << " | " << "prediction : " << fixed << setprecision(6) << prediction << " | " << "target : " << target << endl;
			cout << "it is incorrect!" << endl;
		}
	}
}
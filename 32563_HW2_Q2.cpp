#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;
int main() {
	int d, n;
	string frequencyarray[601];
	int min = 1;
	int max = 6;
	int side;
	int sum;
	srand(time(0));

	cout << "enter the number of dice to roll (0-100) : ";
	cin >> d;
	while (d > 100 || d < 0) {
		cout << "invalid. re-enter the number of dice to roll (0-100) : ";
		cin >> d;
	}

	cout << "enter the number of times you want to roll the dice :";
	cin >> n;
	while (n < 0) {
		cout << "invalid. re-enter the number of times you want to roll the dice :";
		cin >> n;
	}

	for (int i = 0; i < 601; i++) {
		frequencyarray[i] = "";
	}

	for (int i = 0; i < n; i++) {
		sum = 0;
		for (int j = 0; j < d; j++) {
			side = rand() % (max - min + 1) + min;
			sum += side;
		}
		frequencyarray[sum] += '*';
	}

	for (int i = d; i <= d * 6; i++) {
		cout << i << ":" << frequencyarray[i] << endl;
	}
}
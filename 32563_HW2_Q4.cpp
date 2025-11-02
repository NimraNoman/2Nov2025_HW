#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

int main() {
    int W, H, I;
    double infect_prob, worsening_prob;
    char grid_array[100][100];
    char new_grid[100][100];
    int days_infected[100][100];
    srand(time(0));

    int indexW, indexH;
    cout << "enter grid width : ";
    cin >> W;
    cout << "enter grid height : ";
    cin >> H;
    cout << "enter initial number of infected individuals : ";
    cin >> I;
    cout << "enter infection probability (between 0 & 1) : ";
    cin >> infect_prob;
    cout << "enter worsening probability (between 0 & 1) : ";
    cin >> worsening_prob;

    int rand_infect;
    double rand_infect_probability, rand_worsening_probability;
    int highest_infectivity;
    int healthy, infected, recovered, dead;

    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            grid_array[i][j] = '.';
            days_infected[i][j] = 0;
        }
    }

    for (int i = 0; i < I; i++) {
        rand_infect = rand() % 9 + 1;
        indexW = rand() % W;
        indexH = rand() % H;
        grid_array[indexH][indexW] = '0' + rand_infect;
    }

    cout << "Initial grid state: " << endl;
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            cout << grid_array[i][j];
        }
        cout << endl;
    }
    cout << endl;

    for (int day = 1; day <= 30; day++) {
        healthy = 0;
        infected = 0;
        recovered = 0;
        dead = 0;
        for (int i = 0; i < H; i++) {
            for (int j = 0; j < W; j++) {
                new_grid[i][j] = grid_array[i][j];
            }
        }
        for (int i = 0; i < H; i++) {
            for (int j = 0; j < W; j++) {
                if (grid_array[i][j] >= '1' && grid_array[i][j] <= '9') {
                    days_infected[i][j] += 1;
                    if (days_infected[i][j] >= 5) {
                        new_grid[i][j] = 'R';
                        continue;
                    }
                    rand_worsening_probability = (double)rand() / RAND_MAX;
                    if (rand_worsening_probability < worsening_prob) {
                        new_grid[i][j] = grid_array[i][j] + 1;
                        if (new_grid[i][j] > '9') {
                            new_grid[i][j] = 'X';
                        }
                    }
                }

                else if (grid_array[i][j] == '.') {
                    highest_infectivity = 0;
                    if (i > 0 && grid_array[i - 1][j] >= '1' && grid_array[i - 1][j] <= '9') {
                        highest_infectivity = max(highest_infectivity, grid_array[i - 1][j] - '0');
                    }
                    if (i < H - 1 && grid_array[i + 1][j] >= '1' && grid_array[i + 1][j] <= '9') {
                        highest_infectivity = max(highest_infectivity, grid_array[i + 1][j] - '0');
                    }
                    if (j > 0 && grid_array[i][j - 1] >= '1' && grid_array[i][j - 1] <= '9') {
                        highest_infectivity = max(highest_infectivity, grid_array[i][j - 1] - '0');
                    }
                    if (j < W - 1 && grid_array[i][j + 1] >= '1' && grid_array[i][j + 1] <= '9') {
                        highest_infectivity = max(highest_infectivity, grid_array[i][j + 1] - '0');
                    }
                    if (highest_infectivity > 0) {
                        rand_infect_probability = (double)rand() / RAND_MAX;
                        if (rand_infect_probability < infect_prob) {
                            int new_infectivity = rand() % highest_infectivity + 1;
                            new_grid[i][j] = '0' + new_infectivity;
                        }
                    }
                }
            }
        }

        for (int i = 0; i < H; i++) {
            for (int j = 0; j < W; j++) {
                grid_array[i][j] = new_grid[i][j];
            }
        }

        for (int i = 0; i < H; i++) {
            for (int j = 0; j < W; j++) {
                if (grid_array[i][j] == '.')
                    healthy++;
                else if ((grid_array[i][j] >= '1') && (grid_array[i][j] <= '9'))
                    infected++;
                else if (grid_array[i][j] == 'R')
                    recovered++;
                else if (grid_array[i][j] == 'X')
                    dead++;
            }
        }
        cout << "Day: " << day << " Healthy: " << healthy << ", Infected: " << infected << ", Recovered : " << recovered << ", Dead : " << dead << endl;
    }
    cout << "Final grid state: " << endl;
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            cout << grid_array[i][j];
        }
        cout << endl;
    }
}

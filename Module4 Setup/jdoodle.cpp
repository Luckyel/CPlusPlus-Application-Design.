#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {
    string names[9];
    int prepTimes[9];
    int cookTimes[9];
    int count = 0;

    ifstream file("foods.txt");
    if (!file) {
        cout << "Could not open foods.txt" << endl;
        return 1;
    }

    while (count < 9 && getline(file, names[count], ',')) {
        file >> prepTimes[count];
        file.ignore();
        file >> cookTimes[count];
        file.ignore();
        count++;
    }
    file.close();

    cout << "Read " << count << " foods from file." << endl;

    int *prepPtr = &prepTimes[0];

    for (int i = 0; i < count; i++) {
        cout << names[i] << ":  Prep " << prepTimes[i]
             << ",  Cook " << cookTimes[i] << endl;
    }

    cout << "First prep time through pointer:  " << *prepPtr << endl;
    return 0;
}





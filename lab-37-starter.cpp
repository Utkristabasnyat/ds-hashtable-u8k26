
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int sum_ascii(string code) {
    int total = 0;

    for (char c : code) {
        total += (int)c;
    }

    return total;
}

int main() {
    ifstream inputFile("lab-37-data.txt");
    string code;
    int count = 0;
    int grandTotal = 0;

    if (!inputFile) {
        cout << "Error opening file." << endl;
        return 1;
    }

    while (inputFile >> code) {
        count++;
        grandTotal += sum_ascii(code);
    }

    inputFile.close();

    cout << "Total codes read: " << count << endl;
    cout << "Grand total of ASCII values: " << grandTotal << endl;

    return 0;
}

/*
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/

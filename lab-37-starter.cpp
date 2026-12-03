
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int gen_hash_index(string code) {
    int total = 0;

    for (char c : code) {
        total += (int)c;
    }

    return total % 97;
}

int main() {
    ifstream inputFile("lab-37-data.txt");
    string code;
    int count = 0;

    if (!inputFile) {
        cout << "Error opening file." << endl;
        return 1;
    }

    while (inputFile >> code) {
        count++;
    }

    inputFile.close();

    cout << "Total codes read: " << count << endl;

    string test = "536B9DFC93AF";
    cout << "Hash index of " << test << ": "
         << gen_hash_index(test) << endl;

    return 0;
}

/*
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/

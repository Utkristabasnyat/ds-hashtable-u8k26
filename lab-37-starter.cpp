
#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <list>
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

    map<int, list<string>> hash_table;

    if (!inputFile) {
        cout << "Error opening file." << endl;
        return 1;
    }

    while (inputFile >> code) {
        int index = gen_hash_index(code);
        hash_table[index].push_back(code);
        count++;
    }

    inputFile.close();

    cout << "Total codes read: " << count << endl;
    cout << "Total hash indices: " << hash_table.size() << endl;

    int displayed = 0;

    for (auto entry : hash_table) {
        if (displayed >= 100) {
            break;
        }

        cout << "Hash index " << entry.first << ":" << endl;

        for (string value : entry.second) {
            cout << value << endl;
        }

        displayed++;
    }

    return 0;
}

/*
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/

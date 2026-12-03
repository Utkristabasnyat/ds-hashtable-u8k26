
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
    int choice = 0;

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

    do {
        cout << "\n===== Hash Table Menu =====" << endl;
        cout << "1. Print first 100 entries" << endl;
        cout << "2. Search for a key" << endl;
        cout << "3. Add a key" << endl;
        cout << "4. Remove a key" << endl;
        cout << "5. Modify a key" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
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

                break;
            }

            case 2: {
                string searchCode;
                bool found = false;

                cout << "Enter code to search: ";
                cin >> searchCode;

                int index = gen_hash_index(searchCode);

                for (string value : hash_table[index]) {
                    if (value == searchCode) {
                        found = true;
                        break;
                    }
                }

                if (found) {
                    cout << "Record found." << endl;
                } else {
                    cout << "Record not found." << endl;
                }

                break;
            }

            case 3: {
                string newCode;
                bool exists = false;

                cout << "Enter code to add: ";
                cin >> newCode;

                int index = gen_hash_index(newCode);

                for (string value : hash_table[index]) {
                    if (value == newCode) {
                        exists = true;
                        break;
                    }
                }

                if (exists) {
                    cout << "Record already exists." << endl;
                } else {
                    hash_table[index].push_back(newCode);
                    cout << "Record added successfully." << endl;
                }

                break;
            }

            case 4: {
                string removeCode;
                bool found = false;

                cout << "Enter code to remove: ";
                cin >> removeCode;

                int index = gen_hash_index(removeCode);

                for (string value : hash_table[index]) {
                    if (value == removeCode) {
                        found = true;
                        break;
                    }
                }

                if (found) {
                    hash_table[index].remove(removeCode);
                    cout << "Record removed successfully." << endl;
                } else {
                    cout << "Record not found." << endl;
                }

                break;
            }

            case 5: {
                string oldCode;
                string newCode;
                bool found = false;
                bool exists = false;

                cout << "Enter code to modify: ";
                cin >> oldCode;

                int oldIndex = gen_hash_index(oldCode);

                for (string value : hash_table[oldIndex]) {
                    if (value == oldCode) {
                        found = true;
                        break;
                    }
                }

                if (!found) {
                    cout << "Record not found." << endl;
                } else {
                    cout << "Enter new code: ";
                    cin >> newCode;

                    int newIndex = gen_hash_index(newCode);

                    for (string value : hash_table[newIndex]) {
                        if (value == newCode) {
                            exists = true;
                            break;
                        }
                    }

                    if (exists) {
                        cout << "New code already exists." << endl;
                    } else {
                        hash_table[oldIndex].remove(oldCode);
                        hash_table[newIndex].push_back(newCode);
                        cout << "Record modified successfully." << endl;
                    }
                }

                break;
            }

            case 6:
                cout << "Exiting program." << endl;
                break;

            default:
                cout << "Option not available yet." << endl;
                break;
        }

    } while (choice != 6);

    return 0;
}

/*
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/

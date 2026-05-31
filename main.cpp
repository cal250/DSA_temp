/*
 * Rwanda Infrastructure Road Network Manager
 * Ministry of Infrastructure - Single file console application
 * Uses graph adjacency matrices for roads and budgets
 */

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

const int MAX_CITIES = 100;

// --- Global data ---
int cityCount = 0;
string cityNames[MAX_CITIES + 1];       // cities indexed from 1
int roadMatrix[MAX_CITIES + 1][MAX_CITIES + 1];
double budgetMatrix[MAX_CITIES + 1][MAX_CITIES + 1];

struct RoadRecord {
    string cityA;
    string cityB;
    double budget;
};
vector<RoadRecord> roadRecords;

// --- Helper functions ---

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool cityExists(const string& name) {
    for (int i = 1; i <= cityCount; i++) {
        if (cityNames[i] == name) return true;
    }
    return false;
}

int findCityIndex(const string& name) {
    for (int i = 1; i <= cityCount; i++) {
        if (cityNames[i] == name) return i;
    }
    return -1;
}

void printTableLine(int width) {
    cout << "+" << string(width, '-') << "+\n";
}

// Display cities in a table (Menu 6)
void displayCitiesTable() {
    if (cityCount == 0) {
        cout << "No cities recorded yet.\n";
        return;
    }

    cout << "\nCities:\n";
    printTableLine(30);
    cout << "| " << left << setw(6) << "Index" << "| " << setw(20) << "City Name" << "|\n";
    printTableLine(30);

    for (int i = 1; i <= cityCount; i++) {
        cout << "| " << left << setw(6) << i << "| " << setw(20) << cityNames[i] << "|\n";
    }
    printTableLine(30);
}

// Display roads list in a table
void displayRoadsListTable() {
    if (roadRecords.empty()) {
        cout << "No roads with budget recorded yet.\n";
        return;
    }

    cout << "\nRoads List:\n";
    printTableLine(44);
    cout << "| " << left << setw(4) << "Nbr" << "| " << setw(22) << "Road"
         << "| " << setw(12) << "Budget (B RWF)" << "|\n";
    printTableLine(44);

    int n = 1;
    for (const auto& r : roadRecords) {
        string roadName = r.cityA + "-" + r.cityB;
        cout << "| " << left << setw(4) << n << "| " << setw(22) << roadName
             << "| " << setw(12) << fixed << setprecision(2) << r.budget << "|\n";
        n++;
    }
    printTableLine(44);
}

// Display road adjacency matrix in a table (Menu 7)
void displayRoadMatrixTable() {
    if (cityCount == 0) {
        cout << "No cities recorded yet.\n";
        return;
    }

    displayCitiesTable();

    cout << "\nRoad Adjacency Matrix (1 = road exists, 0 = no road):\n";
    printTableLine(8 + cityCount * 5);
    cout << "| " << left << setw(6) << "City";

    for (int j = 1; j <= cityCount; j++) {
        cout << "| " << setw(3) << j;
    }
    cout << "|\n";
    printTableLine(8 + cityCount * 5);

    for (int i = 1; i <= cityCount; i++) {
        cout << "| " << left << setw(6) << i;
        for (int j = 1; j <= cityCount; j++) {
            cout << "| " << setw(3) << roadMatrix[i][j];
        }
        cout << "|\n";
    }
    printTableLine(8 + cityCount * 5);
}

// Display budget adjacency matrix in a table (Menu 8)
void displayBudgetMatrixTable() {
    if (cityCount == 0) return;

    cout << "\nBudget Adjacency Matrix (Billion RWF):\n";
    printTableLine(8 + cityCount * 8);
    cout << "| " << left << setw(6) << "City";

    for (int j = 1; j <= cityCount; j++) {
        cout << "| " << setw(6) << j;
    }
    cout << "|\n";
    printTableLine(8 + cityCount * 8);

    cout << fixed << setprecision(1);
    for (int i = 1; i <= cityCount; i++) {
        cout << "| " << left << setw(6) << i;
        for (int j = 1; j <= cityCount; j++) {
            cout << "| " << setw(6) << budgetMatrix[i][j];
        }
        cout << "|\n";
    }
    printTableLine(8 + cityCount * 8);
}

// Display all recorded data (Menu 8)
void displayAllData() {
    displayRoadMatrixTable();
    displayBudgetMatrixTable();
    displayRoadsListTable();
}

// --- Core operations ---

void addCities(int count) {
    if (count <= 0) {
        cout << "Number of cities must be positive.\n";
        return;
    }
    if (cityCount + count > MAX_CITIES) {
        cout << "Cannot add that many cities. Maximum is " << MAX_CITIES << ".\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < count; i++) {
        int nextIndex = cityCount + 1;
        string name;

        cout << "Enter the name for city " << nextIndex << ": ";
        getline(cin, name);

        // City must be recorded only once
        if (cityExists(name)) {
            cout << "City \"" << name << "\" already exists. Skipped.\n";
            continue;
        }

        cityCount++;
        cityNames[cityCount] = name;
    }
}

bool addRoad(const string& cityA, const string& cityB) {
    int a = findCityIndex(cityA);
    int b = findCityIndex(cityB);

    if (a == -1) { cout << "City \"" << cityA << "\" not found.\n"; return false; }
    if (b == -1) { cout << "City \"" << cityB << "\" not found.\n"; return false; }
    if (a == b)  { cout << "A city cannot have a road to itself.\n"; return false; }

    roadMatrix[a][b] = 1;
    roadMatrix[b][a] = 1;

    cout << "Road added successfully between " << cityA << " and " << cityB << "\n";
    return true;
}

void updateRoadRecord(int indexA, int indexB, double budget) {
    int lower = min(indexA, indexB);
    int upper = max(indexA, indexB);

    for (auto& r : roadRecords) {
        int ra = findCityIndex(r.cityA);
        int rb = findCityIndex(r.cityB);
        if (min(ra, rb) == lower && max(ra, rb) == upper) {
            r.cityA = cityNames[lower];
            r.cityB = cityNames[upper];
            r.budget = budget;
            return;
        }
    }
    roadRecords.push_back({cityNames[lower], cityNames[upper], budget});
}

bool addBudget(const string& cityA, const string& cityB, double budget) {
    int a = findCityIndex(cityA);
    int b = findCityIndex(cityB);

    if (a == -1) { cout << "City \"" << cityA << "\" not found.\n"; return false; }
    if (b == -1) { cout << "City \"" << cityB << "\" not found.\n"; return false; }

    // No budget if no road exists
    if (roadMatrix[a][b] == 0) {
        cout << "No road exists between " << cityA << " and " << cityB
             << ". Add the road first.\n";
        return false;
    }
    if (budget < 0) {
        cout << "Budget cannot be negative.\n";
        return false;
    }

    budgetMatrix[a][b] = budget;
    budgetMatrix[b][a] = budget;
    updateRoadRecord(a, b, budget);

    cout << "Budget added successfully for the road between " << cityA
         << " and " << cityB << "\n";
    return true;
}

bool editCity(int index, const string& newName) {
    if (index < 1 || index > cityCount) {
        cout << "Invalid city index.\n";
        return false;
    }
    for (int i = 1; i <= cityCount; i++) {
        if (i != index && cityNames[i] == newName) {
            cout << "City name \"" << newName << "\" is already in use.\n";
            return false;
        }
    }

    string oldName = cityNames[index];
    cityNames[index] = newName;

    for (auto& r : roadRecords) {
        if (r.cityA == oldName) r.cityA = newName;
        if (r.cityB == oldName) r.cityB = newName;
    }

    cout << "City updated successfully\n";
    return true;
}

void searchCityByIndex(int index) {
    if (index < 1 || index > cityCount) {
        cout << "City not found at index " << index << ".\n";
        return;
    }

    cout << "\nSearch Result:\n";
    printTableLine(30);
    cout << "| " << left << setw(6) << "Index" << "| " << setw(20) << "City Name" << "|\n";
    printTableLine(30);
    cout << "| " << left << setw(6) << index << "| " << setw(20) << cityNames[index] << "|\n";
    printTableLine(30);
}

void saveToFiles() {
    ofstream cityFile("cities.txt");
    if (cityFile.is_open()) {
        cityFile << "Index  City_Name\n";
        for (int i = 1; i <= cityCount; i++) {
            cityFile << i << "   " << cityNames[i] << "\n";
        }
        cityFile.close();
    }

    ofstream roadFile("roads.txt");
    if (roadFile.is_open()) {
        roadFile << "Nbr Road            Budget\n";
        int n = 1;
        for (const auto& r : roadRecords) {
            roadFile << n << ".  " << r.cityA << "-" << r.cityB
                     << "      " << r.budget << "\n";
            n++;
        }
        roadFile.close();
    }
}

void showMenu() {
    cout << "\n1. Add new city(ies)\n"
         << "2. Add roads between cities\n"
         << "3. Add the budget for roads\n"
         << "4. Edit city\n"
         << "5. Search for a city using its index\n"
         << "6. Display cities\n"
         << "7. Display roads\n"
         << "8. Display recorded data on console\n"
         << "9. Exit\n"
         << "Enter your choice: ";
}

int main() {
    // Initialize matrices to zero
    for (int i = 0; i <= MAX_CITIES; i++) {
        for (int j = 0; j <= MAX_CITIES; j++) {
            roadMatrix[i][j] = 0;
            budgetMatrix[i][j] = 0.0;
        }
    }

    cout << "=== Ministry of Infrastructure - Road Network Manager ===\n";
    cout << "Republic of Rwanda\n";

    int choice = 0;
    while (true) {
        showMenu();

        if (!(cin >> choice)) {
            clearInput();
            cout << "Invalid input. Enter a number from 1 to 9.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                int count;
                cout << "Enter the number of cities to add: ";
                if (!(cin >> count)) { clearInput(); cout << "Invalid number.\n"; break; }
                addCities(count);
                saveToFiles();
                break;
            }
            case 2: {
                string a, b;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter the name of the first city: ";
                getline(cin, a);
                cout << "Enter the name of the second city: ";
                getline(cin, b);
                if (addRoad(a, b)) saveToFiles();
                break;
            }
            case 3: {
                string a, b;
                double budget;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter the name of the first city: ";
                getline(cin, a);
                cout << "Enter the name of the second city: ";
                getline(cin, b);
                cout << "Enter the budget for the road: ";
                if (!(cin >> budget)) { clearInput(); cout << "Invalid budget.\n"; break; }
                if (addBudget(a, b, budget)) saveToFiles();
                break;
            }
            case 4: {
                int index;
                string newName;
                cout << "Enter the index of the city to edit: ";
                if (!(cin >> index)) { clearInput(); cout << "Invalid index.\n"; break; }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter the new name for city: ";
                getline(cin, newName);
                if (editCity(index, newName)) saveToFiles();
                break;
            }
            case 5: {
                int index;
                cout << "Enter the index of the city to search: ";
                if (!(cin >> index)) { clearInput(); cout << "Invalid index.\n"; break; }
                searchCityByIndex(index);
                break;
            }
            case 6:
                displayCitiesTable();
                break;
            case 7:
                displayRoadMatrixTable();
                break;
            case 8:
                displayAllData();
                break;
            case 9:
                saveToFiles();
                cout << "Data saved. Exiting application. Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice. Enter a number from 1 to 9.\n";
        }
    }

    return 0;
}

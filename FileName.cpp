#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <limits>
#include <cctype>

using namespace std;

bool readInt(int& value) {
    cin >> value;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Integer required.\n";
        return false;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return true;
}

bool readDouble(double& value) {
    cin >> value;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Number required.\n";
        return false;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return true;
}

bool isValidText(const string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isalpha(c) && c != ' ') return false;
    }
    return true;
}

bool readText(string& value) {
    getline(cin, value);
    if (!isValidText(value)) {
        cout << "Invalid input. Only letters and spaces allowed.\n";
        return false;
    }
    return true;
}

class UniversityUnit {
public:
    virtual void input() = 0;
    virtual void print() const = 0;
    virtual ~UniversityUnit() {}
};

class University : public UniversityUnit {
    string name;
public:
    void input() override {
        cout << "Enter university name: ";
        while (!readText(name));
    }
    void print() const override {
        cout << "University: " << name << endl;
    }
};

class Faculty : public UniversityUnit {
    string name;
public:
    void input() override {
        cout << "Enter faculty name: ";
        while (!readText(name));
    }
    void print() const override {
        cout << "Faculty: " << name << endl;
    }
};

class Department : public UniversityUnit {
    string name;
public:
    void input() override {
        cout << "Enter department name: ";
        while (!readText(name));
    }
    void print() const override {
        cout << "Department: " << name << endl;
    }
};

class RotationFigure {
public:
    virtual void input() = 0;
    virtual void print() const = 0;
    virtual ~RotationFigure() {}
};

class Cone : public RotationFigure {
    double radius;
    double height;
public:
    void input() override {
        cout << "Enter radius: ";
        while (!readDouble(radius));
        cout << "Enter height: ";
        while (!readDouble(height));
    }
    void print() const override {
        cout << "Cone | Radius: " << radius << " Height: " << height << endl;
    }
};

template<typename T>
void findInRange(const vector<T>& arr, T minVal, T maxVal) {
    bool found = false;
    cout << "Elements in range: ";
    for (const auto& el : arr) {
        if (el >= minVal && el <= maxVal) {
            cout << el << " ";
            found = true;
        }
    }
    if (!found) cout << "none";
    cout << endl;
}

template<typename T1, typename T2>
class Pair {
    T1 first;
    T2 second;
public:
    Pair(T1 a, T2 b) : first(a), second(b) {}
    void print() const {
        cout << "Pair: " << first << " , " << second << endl;
    }
};

void universityMenu() {
    vector<unique_ptr<UniversityUnit>> units;
    int choice;
    do {
        cout << "\n1 - Add University\n2 - Add Faculty\n3 - Add Department\n4 - Show all\n0 - Back\nChoice: ";
        if (!readInt(choice)) continue;
        if (choice == 1) {
            auto obj = make_unique<University>();
            obj->input();
            units.push_back(move(obj));
        }
        else if (choice == 2) {
            auto obj = make_unique<Faculty>();
            obj->input();
            units.push_back(move(obj));
        }
        else if (choice == 3) {
            auto obj = make_unique<Department>();
            obj->input();
            units.push_back(move(obj));
        }
        else if (choice == 4) {
            for (const auto& u : units) u->print();
        }
    } while (choice != 0);
}

void figureMenu() {
    vector<unique_ptr<RotationFigure>> figures;
    int choice;
    do {
        cout << "\n1 - Add Cone\n2 - Show all\n0 - Back\nChoice: ";
        if (!readInt(choice)) continue;
        if (choice == 1) {
            auto fig = make_unique<Cone>();
            fig->input();
            figures.push_back(move(fig));
        }
        else if (choice == 2) {
            for (const auto& f : figures) f->print();
        }
    } while (choice != 0);
}

void templateFunctionMenu() {
    int n;
    cout << "Enter array size: ";
    while (!readInt(n) || n <= 0);

    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cout << "Enter element: ";
        while (!readInt(arr[i]));
    }

    int minVal, maxVal;
    cout << "Enter min value: ";
    while (!readInt(minVal));
    cout << "Enter max value: ";
    while (!readInt(maxVal));

    findInRange(arr, minVal, maxVal);
}

void pairMenu() {
    int a;
    double b;
    cout << "Enter int value: ";
    while (!readInt(a));
    cout << "Enter double value: ";
    while (!readDouble(b));
    Pair<int, double> p(a, b);
    p.print();
}

int main() {
    int choice;
    do {
        cout << "\nMain Menu\n1 - University hierarchy\n2 - Rotation figures\n3 - Template function\n4 - Template pair class\n0 - Exit\nChoice: ";
        if (!readInt(choice)) continue;
        if (choice == 1) universityMenu();
        else if (choice == 2) figureMenu();
        else if (choice == 3) templateFunctionMenu();
        else if (choice == 4) pairMenu();
    } while (choice != 0);
    return 0;
}
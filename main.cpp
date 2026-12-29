// Hariasa Blood Bank - student console project (built with AI assistance)
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Donor { string name, group, area, phone; };
vector<Donor> donors;
const string FILE_NAME = "donors.txt";
const string GROUPS[8] = {"O-","O+","A-","A+","B-","B+","AB-","AB+"};

string ask(const string& label) {
    string s;
    cout << label;
    if (!getline(cin, s)) exit(0);
    replace(s.begin(), s.end(), ',', ' ');   // commas separate fields in the file
    size_t a = s.find_first_not_of(" \t\r"), b = s.find_last_not_of(" \t\r");
    return a == string::npos ? "" : s.substr(a, b - a + 1);
}

string upper(string s) {
    for (char& c : s) c = toupper((unsigned char)c);
    return s;
}

string askGroup(const string& label) {
    while (true) {
        string g = upper(ask(label));
        for (const string& x : GROUPS) if (g == x) return g;
        cout << "Enter O-, O+, A-, A+, B-, B+, AB- or AB+.\n";
    }
}

bool validPhone(const string& p) {
    return p.size() == 11 && p.find_first_not_of("0123456789") == string::npos && p.substr(0, 2) == "01";
}

int findByPhone(const string& p) {
    for (size_t i = 0; i < donors.size(); i++)
        if (donors[i].phone == p) return (int)i;
    return -1;
}

void load() {
    ifstream in(FILE_NAME);
    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        Donor d;
        if (getline(ss, d.name, ',') && getline(ss, d.group, ',') &&
            getline(ss, d.area, ',') && getline(ss, d.phone))
            donors.push_back(d);
    }
}

void saveAll() {
    ofstream out(FILE_NAME);
    for (const Donor& d : donors)
        out << d.name << ',' << d.group << ',' << d.area << ',' << d.phone << '\n';
    if (!out) cout << "Warning: could not save.\n";
}

void printTable(const vector<Donor>& list) {
    if (list.empty()) { cout << "No donors found.\n"; return; }
    cout << left << setw(20) << "Name" << setw(7) << "Group" << setw(16) << "Area" << "Phone\n";
    cout << string(55, '-') << '\n';
    for (const Donor& d : list)
        cout << setw(20) << d.name << setw(7) << d.group << setw(16) << d.area << d.phone << '\n';
}

void addDonor() {
    Donor d;
    d.name = ask("Name: ");
    d.group = askGroup("Blood group: ");
    d.area = ask("Area: ");
    d.phone = ask("Phone (11 digits): ");
    if (d.name.empty() || d.area.empty()) cout << "Name and area are required.\n";
    else if (!validPhone(d.phone)) cout << "Invalid phone number.\n";
    else if (findByPhone(d.phone) >= 0) cout << "This phone number is already registered.\n";
    else { donors.push_back(d); saveAll(); cout << "Donor saved.\n"; }
}

// Red cell rule: ABO must be safe, and Rh+ cannot give to Rh-
bool canDonate(const string& donor, const string& patient) {
    string a = donor.substr(0, donor.size() - 1), b = patient.substr(0, patient.size() - 1);
    bool abo = a == "O" || a == b || b == "AB";
    bool rh = donor.back() == '-' || patient.back() == '+';
    return abo && rh;
}

void search(bool compatible) {
    string g = askGroup(compatible ? "Patient's blood group: " : "Blood group needed: ");
    string area = upper(ask("Area (press Enter for all): "));
    vector<Donor> found;
    for (const Donor& d : donors) {
        bool match = compatible ? canDonate(d.group, g) : d.group == g;
        if (match && upper(d.area).find(area) != string::npos) found.push_back(d);
    }
    printTable(found);
    if (compatible) cout << "Always confirm with a hospital blood test.\n";
}

void editDonor() {
    int i = findByPhone(ask("Phone of donor to edit: "));
    if (i < 0) { cout << "Not found.\n"; return; }
    string name = ask("New name (Enter to keep): ");
    string area = ask("New area (Enter to keep): ");
    if (!name.empty()) donors[i].name = name;
    if (!area.empty()) donors[i].area = area;
    saveAll();
    cout << "Updated.\n";
}

void deleteDonor() {
    int i = findByPhone(ask("Phone of donor to delete: "));
    if (i < 0) { cout << "Not found.\n"; return; }
    if (upper(ask("Delete " + donors[i].name + "? (y/n): ")) != "Y") return;
    donors.erase(donors.begin() + i);
    saveAll();
    cout << "Deleted.\n";
}

void statistics() {
    cout << "Total donors: " << donors.size() << '\n';
    for (const string& g : GROUPS) {
        int n = 0;
        for (const Donor& d : donors) if (d.group == g) n++;
        cout << setw(4) << left << g << n << '\n';
    }
}

int main() {
    load();
    while (true) {
        cout << "\n===== HARIASA BLOOD BANK =====\n"
             << "1. Add donor          5. Edit donor\n"
             << "2. Search donor       6. Delete donor\n"
             << "3. Show all           7. Statistics\n"
             << "4. Compatible donors  8. Exit\n";
        string c = ask("Choose: ");
        if (c == "1") addDonor();
        else if (c == "2") search(false);
        else if (c == "3") printTable(donors);
        else if (c == "4") search(true);
        else if (c == "5") editDonor();
        else if (c == "6") deleteDonor();
        else if (c == "7") statistics();
        else if (c == "8") break;
        else cout << "Choose 1 to 8.\n";
    }
}

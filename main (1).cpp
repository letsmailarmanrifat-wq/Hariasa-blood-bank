// Hariasa Blood Bank
// A console application for managing blood donor records.
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
using namespace std;

struct Donor {
    string name, group, area, phone;
};

const string FILE_NAME = "donors.txt";

// Read one full line typed by the user
string ask(const string &question) {
    cout << question;
    string answer;
    if (!getline(cin, answer)) exit(0);
    return answer;
}

// Make text uppercase, so "dhaka" matches "Dhaka"
string upper(string s) {
    for (char &c : s) c = toupper((unsigned char)c);
    return s;
}

bool validGroup(const string &g) {
    const string groups[] = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};
    for (const string &x : groups)
        if (g == x) return true;
    return false;
}

// Load saved donors. Each line: name,group,area,phone
vector<Donor> load() {
    vector<Donor> list;
    ifstream in(FILE_NAME);
    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        Donor d;
        if (getline(ss, d.name, ',') && getline(ss, d.group, ',') &&
            getline(ss, d.area, ',') && getline(ss, d.phone))
            list.push_back(d);
    }
    return list;
}

const string LINE(62, '-');

// Print the column titles of the donor table
void printHeader() {
    cout << LINE << "\n" << left << setw(20) << "NAME" << setw(8) << "GROUP"
         << setw(18) << "AREA" << "PHONE\n" << LINE << "\n";
}

// Print one donor as a table row
void print(const Donor &d) {
    cout << left << setw(19) << d.name.substr(0, 18) << ' ' << setw(8) << d.group
         << setw(17) << d.area.substr(0, 16) << ' ' << d.phone << "\n";
}

// True only if the phone number has digits and nothing else
bool validPhone(const string &p) {
    if (p.empty()) return false;
    for (char c : p)
        if (!isdigit((unsigned char)c)) return false;
    return true;
}

// Find a donor by phone number. Returns -1 if not found
int findByPhone(const vector<Donor> &list, const string &phone) {
    for (size_t i = 0; i < list.size(); i++)
        if (list[i].phone == phone) return i;
    return -1;
}

// Write the whole list back to the file (used after edit or delete)
bool saveAll(const vector<Donor> &list) {
    ofstream out(FILE_NAME);
    for (const Donor &d : list)
        out << d.name << ',' << d.group << ',' << d.area << ',' << d.phone << '\n';
    out.flush();
    return out.good();
}

// Can a patient with blood group "patient" receive red cells from "donor"?
bool canDonate(const string &donor, const string &patient) {
    string dType = donor.substr(0, donor.size() - 1);       // A, B, AB or O
    string pType = patient.substr(0, patient.size() - 1);
    bool typeOk = dType == "O" || dType == pType || pType == "AB";
    bool rhOk = donor.back() == '-' || patient.back() == '+';
    return typeOk && rhOk;
}

void addDonor(vector<Donor> &list) {
    Donor d;
    d.name = ask("Name: ");
    d.group = upper(ask("Blood group (e.g. O+): "));
    d.area = ask("Area: ");
    d.phone = ask("Phone: ");

    if (!validGroup(d.group)) {
        cout << "Invalid blood group. Donor not saved.\n";
        return;
    }
    // Commas would break the file format
    if ((d.name + d.area + d.phone).find(',') != string::npos) {
        cout << "Please do not use commas. Donor not saved.\n";
        return;
    }

    if (d.name.empty() || d.area.empty() || !validPhone(d.phone)) {
        cout << "Name and area are required, and phone must be digits. Donor not saved.\n";
        return;
    }
    if (findByPhone(list, d.phone) != -1) {
        cout << "This phone number is already saved.\n";
        return;
    }

    ofstream out(FILE_NAME, ios::app);
    out << d.name << ',' << d.group << ',' << d.area << ',' << d.phone << '\n';
    if (!out) {
        cout << "Could not save the file.\n";
        return;
    }
    list.push_back(d);
    cout << "Donor saved.\n";
}

void searchDonors(const vector<Donor> &list) {
    string group = upper(ask("Blood group needed: "));
    string area = upper(ask("Area (press Enter for all areas): "));
    int found = 0;
    for (const Donor &d : list) {
        if (d.group == group && (area.empty() || upper(d.area) == area)) {
            if (found == 0) printHeader();
            print(d);
            found++;
        }
    }
    if (found == 0) cout << "No donor found.\n";
}

void compatibleSearch(const vector<Donor> &list) {
    string patient = upper(ask("Patient's blood group: "));
    if (!validGroup(patient)) {
        cout << "Invalid blood group.\n";
        return;
    }
    int found = 0;
    for (const Donor &d : list) {
        if (validGroup(d.group) && canDonate(d.group, patient)) {
            if (found == 0) printHeader();
            print(d);
            found++;
        }
    }
    if (found == 0) cout << "No compatible donor found.\n";
    else cout << "Always confirm with a hospital blood test before donation.\n";
}

void editDonor(vector<Donor> &list) {
    int i = findByPhone(list, ask("Phone of donor to edit: "));
    if (i == -1) {
        cout << "Donor not found.\n";
        return;
    }
    string area = ask("New area (Enter to keep): ");
    string phone = ask("New phone (Enter to keep): ");
    if (area.find(',') != string::npos) {
        cout << "Please do not use commas.\n";
        return;
    }
    if (!phone.empty() && (!validPhone(phone) || findByPhone(list, phone) != -1)) {
        cout << "Phone is invalid or already used.\n";
        return;
    }
    if (!area.empty()) list[i].area = area;
    if (!phone.empty()) list[i].phone = phone;
    cout << (saveAll(list) ? "Donor updated.\n" : "Could not save the file.\n");
}

void deleteDonor(vector<Donor> &list) {
    int i = findByPhone(list, ask("Phone of donor to delete: "));
    if (i == -1) {
        cout << "Donor not found.\n";
        return;
    }
    printHeader();
    print(list[i]);
    if (upper(ask("Delete this donor? (y/n): ")) != "Y") return;
    list.erase(list.begin() + i);
    cout << (saveAll(list) ? "Donor deleted.\n" : "Could not save the file.\n");
}

// Show how many donors there are in each blood group
void showStats(const vector<Donor> &list) {
    const string groups[] = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};
    cout << "Total donors: " << list.size() << "\n";
    for (const string &g : groups) {
        int count = 0;
        for (const Donor &d : list)
            if (d.group == g) count++;
        cout << g << ": " << count << "\n";
    }
}

int main() {
    vector<Donor> donors = load();
    while (true) {
        cout << "\n" << LINE << "\n"
             << "                     HARIASA BLOOD BANK\n"
             << LINE << "\n"
             << "  1. Add donor            5. Edit donor\n"
             << "  2. Search donor         6. Delete donor\n"
             << "  3. Show all donors      7. Statistics\n"
             << "  4. Compatible donors    8. Exit\n"
             << LINE << "\n";
        string choice = ask("Choose: ");
        if (choice == "1") addDonor(donors);
        else if (choice == "2") searchDonors(donors);
        else if (choice == "3") {
            if (donors.empty()) {
                cout << "No donors yet.\n";
            } else {
                printHeader();
                for (const Donor &d : donors) print(d);
            }
        }
        else if (choice == "4") compatibleSearch(donors);
        else if (choice == "5") editDonor(donors);
        else if (choice == "6") deleteDonor(donors);
        else if (choice == "7") showStats(donors);
        else if (choice == "8") break;
        else cout << "Please enter 1-8.\n";
    }
}

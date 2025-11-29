#include <iostream>
#include <string>
#include <queue>
#include <list>
#include <set>
#include <algorithm>
#include <iomanip>
#include <vector>
#include <limits>
using namespace std;
enum class PatientType { NORMAL, EMERGENCY };
enum class WardType { GENERAL, SEMI_PRIVATE, PRIVATE, NONE };
enum class WardChoice { YES, NO };
struct Doctor {
    string name;
    string specialization;
};
vector<Doctor> childDoctors = {
    {"Dr. Ali Khan", "Child Specialist"},
    {"Dr. Hira Fatima", "Child Specialist"}
};
vector<Doctor> maleDoctors = {
    {"Dr. Hamza Qureshi", "MBBS - Male Expert"},
    {"Dr. Saad Khan", "MBBS - Male Expert"}
};
vector<Doctor> femaleDoctors = {
    {"Dr. Maria Fatima", "MBBS - Female Expert"},
    {"Dr. Ayesha Bano", "MBBS - Female Expert"}
};
struct Ward {
    WardType type;
    string name;
    int capacity;
    vector<bool> occupiedRooms;
    Ward(WardType t, string n, int cap) : type(t), name(n), capacity(cap) {
        occupiedRooms.resize(capacity + 1, false);
        occupiedRooms[0] = true;
    }
    int assignRoom() {
        for (int i = 1; i <= capacity; i++) {
            if (!occupiedRooms[i]) {
                occupiedRooms[i] = true;
                return i;
            }
        }
        return -1;
    }
    void vacateRoom(int room) {
        if (room >= 1 && room <= capacity) {
            occupiedRooms[room] = false;
        }
    }
    int getOccupiedCount() const {
        int count = 0;
        for (int i = 1; i <= capacity; i++) {
            if (occupiedRooms[i]) count++;
        }
        return count;
    }
    bool isAvailable() const {
        return getOccupiedCount() < capacity;
    }
};
struct Patient {
    int id;
    string name;
    int age;
    string gender;
    string disease;
    PatientType type;
    WardChoice wantsWard;
    WardType assignedWard;
    int roomNumber;
    string assignedDoctor;
    Patient() = default;
    Patient(int id, string name, int age, string gender, string disease, PatientType type,
            WardChoice wantsWard, WardType ward, int room, string doctor)
        : id(id), name(name), age(age), gender(gender), disease(disease), type(type),
          wantsWard(wantsWard), assignedWard(ward), roomNumber(room), assignedDoctor(doctor) {}
    bool operator<(const Patient& other) const {
        if (type != other.type) {
            return type == PatientType::NORMAL;
        }
        return id > other.id;
    }
};
class HospitalSystem {
private:
    list<Patient> patientRecords;
    priority_queue<Patient> patientQueue;
    set<int> patientIdTree;
    vector<Ward> wards;
    int nextPatientId;
    void initializeWards() {
        wards.push_back(Ward(WardType::GENERAL, "General Ward", 20));
        wards.push_back(Ward(WardType::SEMI_PRIVATE, "Semi-Private Ward", 15));
        wards.push_back(Ward(WardType::PRIVATE, "Private Ward", 5));
    }
    PatientType getPatientTypeFromInput() {
        int typeChoice;
        do {
            cout << "\nSelect patient type:\n";
            cout << "1. Normal Patient\n";
            cout << "2. Emergency Patient\n";
            cout << "Enter choice (1-2): ";
            if (!(cin >> typeChoice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); continue; }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (typeChoice == 1) return PatientType::NORMAL;
            if (typeChoice == 2) return PatientType::EMERGENCY;
            cout << "Invalid choice! Please enter 1 or 2.\n";
        } while (true);
    }
    WardChoice getWardChoiceFromInput() {
        int choice;
        do {
            cout << "\n=== WARD/ROOM ADMISSION ===\n";
            cout << "Do you want a ward or room for the patient?\n";
            cout << "1. Yes, patient needs a ward/room (Hospitalization)\n";
            cout << "2. No, patient is here for OPD/consultation only\n";
            cout << "Enter choice (1-2): ";
            if (!(cin >> choice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); continue; }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (choice == 1) return WardChoice::YES;
            if (choice == 2) return WardChoice::NO;
            cout << "Invalid choice! Please enter 1 or 2.\n";
        } while (true);
    }
    string getDoctorChoiceBasedOnAgeGender(int age, const string& gender) {
        int choice = -1;
        if (age < 18) {
            cout << "\nSelect Child Specialist:\n";
            for (int i = 0; i < (int)childDoctors.size(); ++i)
                cout << i + 1 << ". " << childDoctors[i].name << " (" << childDoctors[i].specialization << ")\n";
            do {
                cout << "Enter choice (1-" << childDoctors.size() << "): ";
                if (!(cin >> choice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); choice = -1; continue; }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (choice >= 1 && choice <= (int)childDoctors.size()) break;
                cout << "Invalid selection.\n";
            } while (true);
            return childDoctors[choice - 1].name;
        }
        string g = gender;
        transform(g.begin(), g.end(), g.begin(), ::tolower);
        if (g == "male" || g == "m") {
            cout << "\nSelect Male Doctor:\n";
            for (int i = 0; i < (int)maleDoctors.size(); ++i)
                cout << i + 1 << ". " << maleDoctors[i].name << " (" << maleDoctors[i].specialization << ")\n";
            do {
                cout << "Enter choice (1-" << maleDoctors.size() << "): ";
                if (!(cin >> choice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); choice = -1; continue; }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (choice >= 1 && choice <= (int)maleDoctors.size()) break;
                cout << "Invalid selection.\n";
            } while (true);
            return maleDoctors[choice - 1].name;
        } else {
            cout << "\nSelect Female Doctor:\n";
            for (int i = 0; i < (int)femaleDoctors.size(); ++i)
                cout << i + 1 << ". " << femaleDoctors[i].name << " (" << femaleDoctors[i].specialization << ")\n";
            do {
                cout << "Enter choice (1-" << femaleDoctors.size() << "): ";
                if (!(cin >> choice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); choice = -1; continue; }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (choice >= 1 && choice <= (int)femaleDoctors.size()) break;
                cout << "Invalid selection.\n";
            } while (true);
            return femaleDoctors[choice - 1].name;
        }
    }
    void displayPatient(const Patient& patient) {
        string typeStr = (patient.type == PatientType::EMERGENCY) ? "EMERGENCY" : "Normal";
        string wardStr;
        if (patient.wantsWard == WardChoice::YES) {
            switch (patient.assignedWard) {
                case WardType::GENERAL: wardStr = "General Ward"; break;
                case WardType::SEMI_PRIVATE: wardStr = "Semi-Private Ward"; break;
                case WardType::PRIVATE: wardStr = "Private Ward"; break;
                default: wardStr = "No Ward";
            }
        } else {
            wardStr = "OPD/Consultation Only";
        }
        cout << string(40, '-') << "\n";
        cout << "Patient ID: " << patient.id << "\n";
        cout << "Name: " << patient.name << "\n";
        cout << "Age: " << patient.age << "\n";
        cout << "Gender: " << patient.gender << "\n";
        cout << "Disease/Injury: " << patient.disease << "\n";
        cout << "Type: " << typeStr << "\n";
        cout << "Ward Required: " << (patient.wantsWard == WardChoice::YES ? "Yes" : "No") << "\n";
        cout << "Ward: " << wardStr << "\n";
        if (patient.wantsWard == WardChoice::YES && patient.roomNumber != -1) {
            cout << "Room Number: " << patient.roomNumber << "\n";
        }
        cout << "Assigned Doctor: " << patient.assignedDoctor << "\n";
        cout << string(40, '-') << "\n";
    }
    void displayWardOccupancy() {
        cout << "\n=== WARD OCCUPANCY STATUS ===\n";
        for (const auto& ward : wards) {
            int occupied = ward.getOccupiedCount();
            double occupancyRate = (occupied * 100.0) / ward.capacity;
            cout << "\n" << ward.name << ":\n";
            cout << "  Capacity: " << ward.capacity << " beds\n";
            cout << "  Occupied: " << occupied << " beds\n";
            cout << "  Available: " << (ward.capacity - occupied) << " beds\n";
            cout << "  Occupancy Rate: " << fixed << setprecision(1) << occupancyRate << "%\n";
        }
        cout << "\n=== QUEUE STATUS ===\n";
        cout << "Patients waiting: " << patientQueue.size() << "\n";
        cout << "Total patients in system: " << patientRecords.size() << "\n";
        int emergencyCount = count_if(patientRecords.begin(), patientRecords.end(),
                                     [](const Patient& p) { return p.type == PatientType::EMERGENCY; });
        int normalCount = patientRecords.size() - emergencyCount;
        cout << "Emergency patients: " << emergencyCount << "\n";
        cout << "Normal patients: " << normalCount << "\n";
    }
    void displayAllDoctors() {
        cout << "\n=== ALL DOCTORS IN HOSPITAL ===\n";
        cout << "\n--- Child Specialists ---\n";
        for (int i = 0; i < (int)childDoctors.size(); ++i) {
            cout << i + 1 << ". " << childDoctors[i].name << "\n";
            cout << "   Specialization: " << childDoctors[i].specialization << "\n";
            cout << "   Available for: Patients below 18 years\n\n";
        }
        cout << "\n--- Male Specialists ---\n";
        for (int i = 0; i < (int)maleDoctors.size(); ++i) {
            cout << i + 1 << ". " << maleDoctors[i].name << "\n";
            cout << "   Specialization: " << maleDoctors[i].specialization << "\n";
            cout << "   Available for: Male patients 18 years and above\n\n";
        }
        cout << "\n--- Female Specialists ---\n";
        for (int i = 0; i < (int)femaleDoctors.size(); ++i) {
            cout << i + 1 << ". " << femaleDoctors[i].name << "\n";
            cout << "   Specialization: " << femaleDoctors[i].specialization << "\n";
            cout << "   Available for: Female patients 18 years and above\n\n";
        }
        cout << "Total Doctors: " << (childDoctors.size() + maleDoctors.size() + femaleDoctors.size()) << "\n";
    }
public:
    HospitalSystem() : nextPatientId(1) {
        initializeWards();
    }
    void displayMenu() {
        #ifdef _WIN32
        system("cls");
        #else
        system("clear");
        #endif
        cout << "========================================\n";
        cout << "    HOSPITAL PATIENT MANAGEMENT SYSTEM\n";
        cout << "========================================\n";
        cout << "1. Add New Patient\n";
        cout << "2. Serve Next Patient\n";
        cout << "3. Search Patient by ID\n";
        cout << "4. Display All Patients\n";
        cout << "5. Show Ward Occupancy\n";
        cout << "6. Display All Doctors\n";
        cout << "7. Exit\n";
        cout << "========================================\n";
    }
    void addPatient() {
        cout << "\n=== ADD NEW PATIENT ===\n";
        string name, disease, gender;
        int age;
        cout << "Enter patient name: ";
        getline(cin, name);
        cout << "Enter patient age: ";
        if (!(cin >> age)) {
            cout << "Invalid age input.\n";
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (age <= 0 || age > 120) {
            cout << "Invalid age! Please enter a valid age between 1 and 120.\n";
            return;
        }
        cout << "Enter gender (male/female): ";
        getline(cin, gender);
        string genderLower = gender;
        transform(genderLower.begin(), genderLower.end(), genderLower.begin(), ::tolower);
        if (!(genderLower == "male" || genderLower == "female" || genderLower == "m" || genderLower == "f")) {
            cout << "Invalid gender input. Use 'male' or 'female'.\n";
            return;
        }
        if (genderLower == "m") genderLower = "male";
        if (genderLower == "f") genderLower = "female";
        cout << "Enter disease/injury: ";
        getline(cin, disease);
        PatientType pType = getPatientTypeFromInput();
        WardChoice wantsWard = getWardChoiceFromInput();
        WardType wType = WardType::NONE;
        int roomNumber = -1;
        string wardName = "No Ward (OPD)";
        if (wantsWard == WardChoice::YES) {
            cout << "\n=== AVAILABLE WARDS ===\n";
            for (int i = 0; i < (int)wards.size(); i++) {
                Ward& ward = wards[i];
                int occupied = ward.getOccupiedCount();
                cout << i + 1 << ". " << ward.name << " (" << occupied << "/" << ward.capacity << " beds) - ";
                if (ward.isAvailable()) {
                    cout << "AVAILABLE\n";
                } else {
                    cout << "FULL\n";
                }
            }
            int wardChoice;
            cout << "\nSelect ward (1-3): ";
            if (!(cin >> wardChoice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Invalid input.\n"; return; }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (wardChoice < 1 || wardChoice > (int)wards.size()) {
                cout << "Invalid ward selection!\n";
                return;
            }
            switch (wardChoice) {
                case 1: wType = WardType::GENERAL; break;
                case 2: wType = WardType::SEMI_PRIVATE; break;
                case 3: wType = WardType::PRIVATE; break;
            }
            Ward& selectedWard = wards[wardChoice - 1];
            wardName = selectedWard.name;
            if (!selectedWard.isAvailable()) {
                cout << "Selected ward is full! Please choose another ward.\n";
                return;
            }
            roomNumber = selectedWard.assignRoom();
            if (roomNumber == -1) {
                cout << "Error: No rooms available in selected ward!\n";
                return;
            }
        }
        string assignedDoctor = getDoctorChoiceBasedOnAgeGender(age, genderLower);
        Patient newPatient(nextPatientId++, name, age, genderLower, disease, pType, wantsWard, wType, roomNumber, assignedDoctor);
        patientRecords.push_back(newPatient);
        patientQueue.push(newPatient);
        patientIdTree.insert(newPatient.id);
        cout << "\nPatient added successfully!\n";
        cout << "Patient ID: " << newPatient.id << "\n";
        cout << "Ward Required: " << (wantsWard == WardChoice::YES ? "Yes" : "No") << "\n";
        if (wantsWard == WardChoice::YES) {
            cout << "Assigned Ward: " << wardName << "\n";
            cout << "Room Number: " << roomNumber << "\n";
        }
        cout << "Priority: " << (pType == PatientType::EMERGENCY ? "EMERGENCY" : "NORMAL") << "\n";
        cout << "Assigned Doctor: " << assignedDoctor << "\n";
    }
    void servePatient() {
        cout << "\n=== SERVE NEXT PATIENT ===\n";
        if (patientQueue.empty()) {
            cout << "No patients in queue!\n";
            return;
        }
        Patient nextPatient = patientQueue.top();
        patientQueue.pop();
        auto it = find_if(patientRecords.begin(), patientRecords.end(),
                         [&](const Patient& p) { return p.id == nextPatient.id; });
        if (it != patientRecords.end()) {
            if (it->wantsWard == WardChoice::YES) {
                for (Ward& ward : wards) {
                    if (ward.type == it->assignedWard) {
                        ward.vacateRoom(it->roomNumber);
                        break;
                    }
                }
            }
            patientIdTree.erase(it->id);
            patientRecords.erase(it);
            cout << "Now serving patient:\n";
            displayPatient(nextPatient);
            if (nextPatient.wantsWard == WardChoice::NO) {
                cout << "This was an OPD patient - no room to vacate.\n";
            }
        } else {
            cout << "Error: Patient not found in records!\n";
        }
    }
    void searchPatient() {
        cout << "\n=== SEARCH PATIENT ===\n";
        if (patientIdTree.empty()) {
            cout << "No patients in the system!\n";
            return;
        }
        int searchId;
        cout << "Enter patient ID to search: ";
        if (!(cin >> searchId)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Invalid input.\n"; return; }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (patientIdTree.find(searchId) != patientIdTree.end()) {
            auto it = find_if(patientRecords.begin(), patientRecords.end(),
                             [searchId](const Patient& p) { return p.id == searchId; });
            if (it != patientRecords.end()) {
                cout << "\nPatient found:\n";
                displayPatient(*it);
                return;
            }
        }
        cout << "Patient with ID " << searchId << " not found!\n";
    }
    void displayAllPatients() {
        cout << "\n=== ALL PATIENTS ===\n";
        if (patientRecords.empty()) {
            cout << "No patients in the system.\n";
            return;
        }
        vector<Patient> sortedPatients(patientRecords.begin(), patientRecords.end());
        sort(sortedPatients.begin(), sortedPatients.end(),
            [](const Patient& a, const Patient& b) {
                return a.id < b.id;
            });
        cout << string(100, '-') << "\n";
        cout << left << setw(8) << "ID" << setw(20) << "Name" << setw(6) << "Age"
             << setw(8) << "Gender" << setw(12) << "Type" << setw(10) << "WardReq" << setw(20) << "Disease" << setw(20) << "Doctor"
             << setw(10) << "Room" << "\n";
        cout << string(100, '-') << "\n";
        for (const auto& patient : sortedPatients) {
            string typeStr = (patient.type == PatientType::EMERGENCY) ? "EMERGENCY" : "Normal";
            string wardReqStr = (patient.wantsWard == WardChoice::YES) ? "Yes" : "No";
            string wardStr;
            if (patient.wantsWard == WardChoice::YES) {
                switch (patient.assignedWard) {
                    case WardType::GENERAL: wardStr = "General"; break;
                    case WardType::SEMI_PRIVATE: wardStr = "Semi-Private"; break;
                    case WardType::PRIVATE: wardStr = "Private"; break;
                    default: wardStr = "No Ward";
                }
            } else {
                wardStr = "OPD";
            }
            string roomStr = (patient.roomNumber != -1) ? to_string(patient.roomNumber) : "N/A";
            cout << left << setw(8) << patient.id << setw(20) << patient.name
                 << setw(6) << patient.age << setw(8) << patient.gender << setw(12) << typeStr << setw(10) << wardReqStr
                 << setw(20) << patient.disease << setw(20) << patient.assignedDoctor
                 << setw(10) << roomStr << "\n";
        }
        cout << string(100, '-') << "\n";
        cout << "Total patients: " << patientRecords.size() << "\n";
    }
    void run() {
        int choice;
        do {
            displayMenu();
            cout << "Enter your choice (1-7): ";
            if (!(cin >> choice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); choice = -1; }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            switch (choice) {
                case 1: addPatient(); break;
                case 2: servePatient(); break;
                case 3: searchPatient(); break;
                case 4: displayAllPatients(); break;
                case 5: displayWardOccupancy(); break;
                case 6: displayAllDoctors(); break;
                case 7: cout << "\nThank you for using Hospital Management System!\n"; break;
                default: cout << "\nInvalid choice! Please try again.\n";
            }
            if (choice != 7) {
                cout << "\nPress Enter to continue...";
                cin.get();
            }
        } while (choice != 7);
    }
};
int main() {
    cout << "Initializing Hospital Management System...\n";
    cout << "System ready!\n\n";
    HospitalSystem hospital;
    hospital.run();
    return 0;
}
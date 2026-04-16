#include <iostream>
#include <string>
using namespace std;

// Custom exception
class MyException : public exception {
public:
    const char* what() const throw() {
        return "Invalid Input! Please check your entry.";
    }
};

// Interface for multiple inheritance
class Recordable {
public:
    virtual void printRecord() const = 0;
    virtual ~Recordable() {}
};

// Base person class
class Person {
protected:
    string name;
    int age;
public:
    Person(string n = "", int a = 0) : name(n), age(a) {}
    Person(const Person& p) : name(p.name), age(p.age) {}  // Copy constructor
    virtual void display() const {
        cout << "Name: " << name << endl;
        cout << "Age : " << age << endl;
    }
    inline string getName() const { return name; }
    virtual ~Person() {}
};

// Patient - Multiple Inheritance from Person and Recordable
class Patient : public Person, public Recordable {
private:
    static int totalPatients;
    int pulse;  // Vital sign - inspired by Paper 2 (Risk Scoring Systems)
public:
    Patient(string n, int a, int p = 0) : Person(n, a), pulse(p) {
        if (a <= 0) throw MyException();
        totalPatients++;
    }
    Patient(const Patient& p) : Person(p), pulse(p.pulse) {}  // Copy constructor
    void display() const override {
        Person::display();
        cout << "Pulse Rate: " << pulse << " bpm\n";
        cout << "Patient successfully registered.\n";
    }
    void printRecord() const override {
        cout << "[Copy Record] Name: " << name << ", Age: " << age << ", Pulse: " << pulse << "\n";
    }
    int getPulse() const { return pulse; }
    int getAge() const { return age; }
    static void showTotal() {
        cout << "Total Patients Registered: " << totalPatients << endl;
    }
    ~Patient() { cout << "\nPatient Record Closed.\n"; }
};
int Patient::totalPatients = 0;

// Severity levels
enum SeverityLevel { LOW, MODERATE, HIGH, CRITICAL };

// Abstract emergency class
class Emergency {
protected:
    string conditionName;
    SeverityLevel severity;
    int riskScore;
    string firstAid;
    string medicine;
public:
    Emergency(string name, SeverityLevel sev, int score, string aid, string med)
        : conditionName(name), severity(sev), riskScore(score), firstAid(aid), medicine(med) {}

    virtual void showFirstAid() = 0;     // Pure virtual
    virtual void suggestMedicine() = 0;  // Pure virtual

    // Inspired by Paper 3 (OOP for Healthcare) - category classification via polymorphism
    virtual string getCategory() const {
        if (severity == CRITICAL) return "Critical Care";
        if (severity == HIGH)     return "Urgent Care";
        if (severity == MODERATE) return "Moderate Care";
        return "Routine Care";
    }

    void showInfo() {
        cout << "\n--- " << conditionName << " ---\n";
        cout << "Category  : " << getCategory() << "\n";
        cout << "Severity  : " << (severity==LOW?"LOW":severity==MODERATE?"MODERATE":severity==HIGH?"HIGH":"CRITICAL") << endl;
        cout << "Risk Score: " << riskScore << endl;
    }
    string getConditionName() { return conditionName; }
    SeverityLevel getSeverity() { return severity; }
    int getRiskScore() { return riskScore; }
    virtual ~Emergency() {}
};

// Derived Emergency classes
class HeartAttack : public Emergency {
public:
    HeartAttack() : Emergency("Heart Attack", CRITICAL, 10,
        " 1. Call ambulance (108) RIGHT NOW.\n"
        " 2. Make patient sit or lie down comfortably.\n"
        " 3. Loosen tight clothing around chest and neck.\n"
        " 4. If unconscious, start CPR (30 compressions + 2 breaths).\n"
        " 5. Give Aspirin 325mg to chew (if not allergic).\n"
        " 6. Do NOT give food or water.\n",
        "Aspirin 325mg (chew if not allergic). Rush to hospital for ECG.") {}
    void showFirstAid() override { cout << "First Aid (CRITICAL - Act immediately):\n" << firstAid; }
    void suggestMedicine() override { cout << "Suggested: " << medicine << "\n"; }
};

class Stroke : public Emergency {
public:
    Stroke() : Emergency("Stroke", CRITICAL, 10,
        " F - Face drooping? Ask to smile.\n"
        " A - Arm weakness? Ask to raise both arms.\n"
        " S - Speech slurred? Ask to repeat a sentence.\n"
        " T - Time to call 108 immediately!\n"
        " 5. Lay patient on side if vomiting.\n"
        " 6. Do NOT give any food, water or medicine.\n",
        "No self-medication. Must reach hospital within 4.5 hours.") {}
    void showFirstAid() override { cout << "First Aid (FAST Method):\n" << firstAid; }
    void suggestMedicine() override { cout << "Suggested: " << medicine << "\n"; }
};

class SnakeBite : public Emergency {
public:
    SnakeBite() : Emergency("Snake Bite", CRITICAL, 10,
        " 1. Keep patient calm and still (panic spreads venom faster).\n"
        " 2. Immobilize bitten limb below heart level.\n"
        " 3. Remove rings/watches near bite area.\n"
        " 4. Do NOT cut, suck or apply tourniquet.\n"
        " 5. Rush to hospital for anti-venom immediately.\n",
        "Anti-venom only at hospital. No home remedies work.") {}
    void showFirstAid() override { cout << "First Aid (CRITICAL - Do not panic):\n" << firstAid; }
    void suggestMedicine() override { cout << "Suggested: " << medicine << "\n"; }
};

class AsthmaAttack : public Emergency {
public:
    AsthmaAttack() : Emergency("Asthma Attack", HIGH, 8,
        " 1. Help patient sit upright and stay calm.\n"
        " 2. Give prescribed inhaler (2-4 puffs).\n"
        " 3. Wait 5 minutes. If no relief, repeat inhaler.\n"
        " 4. If no improvement after 3 times, call 108.\n"
        " 5. Loosen tight clothing.\n",
        "Salbutamol inhaler (Ventolin). Hospital for nebulizer if severe.") {}
    void showFirstAid() override { cout << "First Aid:\n" << firstAid; }
    void suggestMedicine() override { cout << "Suggested: " << medicine << "\n"; }
};

class Seizure : public Emergency {
public:
    Seizure() : Emergency("Seizure", HIGH, 8,
        " 1. Clear area of sharp objects.\n"
        " 2. Cushion head with pillow or folded cloth.\n"
        " 3. Turn patient gently on their side.\n"
        " 4. Do NOT restrain or put anything in mouth.\n"
        " 5. Time the seizure. If >5 minutes, call 108.\n"
        " 6. Stay with patient until fully awake.\n",
        "Diazepam (only if prescribed). Consult doctor after seizure.") {}
    void showFirstAid() override { cout << "First Aid:\n" << firstAid; }
    void suggestMedicine() override { cout << "Suggested: " << medicine << "\n"; }
};

class SevereBleeding : public Emergency {
public:
    SevereBleeding() : Emergency("Severe Bleeding", HIGH, 9,
        " 1. Apply firm pressure with clean cloth.\n"
        " 2. Do NOT remove first cloth if soaked - add more layers.\n"
        " 3. Elevate injured area above heart level.\n"
        " 4. Apply tourniquet 2 inches above wound if needed.\n"
        " 5. Call 108 immediately.\n",
        "No oral medicine. Tranexamic acid given only in hospital.") {}
    void showFirstAid() override { cout << "First Aid:\n" << firstAid; }
    void suggestMedicine() override { cout << "Suggested: " << medicine << "\n"; }
};

class MinorBurn : public Emergency {
public:
    MinorBurn() : Emergency("Minor Burn", MODERATE, 4,
        " 1. Cool burn under running cold water for 10-20 minutes.\n"
        " 2. Do NOT use ice, butter or toothpaste.\n"
        " 3. Cover loosely with sterile bandage.\n"
        " 4. Do NOT pop blisters.\n",
        "Burnol or Silver sulfadiazine cream. Paracetamol for pain.") {}
    void showFirstAid() override { cout << "First Aid:\n" << firstAid; }
    void suggestMedicine() override { cout << "Suggested: " << medicine << "\n"; }
};

class Sprain : public Emergency {
public:
    Sprain() : Emergency("Sprain", MODERATE, 4,
        " R - Rest the injured area.\n"
        " I - Ice for 20 min every 2-3 hours.\n"
        " C - Compress with elastic bandage.\n"
        " E - Elevate above heart level.\n"
        " 5. Avoid weight on area for 48 hours.\n",
        "Ibuprofen or Volini gel. Consult doctor if no improvement.") {}
    void showFirstAid() override { cout << "First Aid (RICE Method):\n" << firstAid; }
    void suggestMedicine() override { cout << "Suggested: " << medicine << "\n"; }
};

class Fever : public Emergency {
public:
    Fever() : Emergency("Fever", LOW, 3,
        " 1. Rest in a cool room.\n"
        " 2. Drink plenty of fluids (water/ORS).\n"
        " 3. Apply cool damp cloth on forehead.\n"
        " 4. Wear light clothes.\n"
        " 5. If fever >103F or lasts >3 days, see doctor.\n",
        "Paracetamol 500mg. ORS for hydration.") {}
    void showFirstAid() override { cout << "First Aid:\n" << firstAid; }
    void suggestMedicine() override { cout << "Suggested: " << medicine << "\n"; }
};

class MinorCut : public Emergency {
public:
    MinorCut() : Emergency("Minor Cut", LOW, 2,
        " 1. Rinse under clean running water.\n"
        " 2. Apply gentle pressure to stop bleeding.\n"
        " 3. Clean with antiseptic.\n"
        " 4. Cover with sterile bandage.\n"
        " 5. Change dressing daily.\n",
        "Betadine/Dettol + Neosporin ointment. Tetanus shot if deep.") {}
    void showFirstAid() override { cout << "First Aid:\n" << firstAid; }
    void suggestMedicine() override { cout << "Suggested: " << medicine << "\n"; }
};

// Risk calculator
class Risk {
private:
    int score;
public:
    Risk(int s = 0) : score(s) {}
    Risk operator+(const Risk& r) const { return Risk(score + r.score); }
    Risk& operator+=(const Risk& r) { score += r.score; return *this; }
    friend void displayRisk(const Risk& r);  // Friend function
    void show() const {
        cout << "\n===========================\n";
        cout << "Total Risk Score: " << score;
        if (score >= 25) cout << " [EXTREME - Call 108 NOW]";
        else if (score >= 15) cout << " [HIGH - Urgent Doctor]";
        else cout << " [LOW - Home Care]";
        cout << "\n===========================\n";
    }
};

// Friend function definition
void displayRisk(const Risk& r) {
    cout << "[Running Risk Score: " << r.score << "]\n";
}

// Template class for displaying
template <class T>
class GenericDisplay {
public:
    static void show(const T& obj) { obj.display(); }
};

// Record system 
class RecordSystem {
private:
    string records[100];
    int count;
public:
    RecordSystem() : count(0) {}

    template <typename T>
    void saveRecord(const string& name, const string& issue, T severity, int risk) {
        if (count >= 100) { cout << "[Record limit reached]\n"; return; }
        string sev = (severity==0?"LOW":severity==1?"MODERATE":severity==2?"HIGH":"CRITICAL");
        records[count++] = "Patient: " + name + " | Issue: " + issue +
                           " | Severity: " + sev + " | Risk: " + to_string(risk);
        cout << "[Record Saved]\n";
    }

    void viewCurrent(const string& currentPatient) {
        if (count == 0) { cout << "No records yet.\n"; return; }
        cout << "\n===== " << currentPatient << "'s RECORDS =====\n";
        bool found = false;
        for (int i = 0; i < count; i++) {
            if (records[i].find("Patient: " + currentPatient) != string::npos) {
                cout << records[i] << endl; found = true;
            }
        }
        if (!found) cout << "No records for this patient.\n";
    }

    void viewAll() {
        if (count == 0) { cout << "No records found.\n"; return; }
        cout << "\n===== ALL PATIENTS RECORDS (HISTORY) =====\n";
        for (int i = 0; i < count; i++) cout << records[i] << endl;
    }

    void clearAll() {
        count = 0;
        cout << "\nAll records cleared successfully!\n";
    }
};

// Factory function
Emergency* createEmergency(int choice) {
    switch(choice) {
        case 1: return new HeartAttack();
        case 2: return new Stroke();
        case 3: return new SnakeBite();
        case 4: return new AsthmaAttack();
        case 5: return new Seizure();
        case 6: return new SevereBleeding();
        case 7: return new MinorBurn();
        case 8: return new Sprain();
        case 9: return new Fever();
        case 10: return new MinorCut();
        default: return nullptr;
    }
}

// Inspired by Paper 1 (CDSS for Triage) - patient prioritization based on age + severity
string triagePriority(int age, SeverityLevel sev) {
    if (sev == CRITICAL)                    return "P1 - IMMEDIATE";
    if (sev == HIGH && age >= 60)            return "P1 - IMMEDIATE (Elderly High Risk)";
    if (sev == HIGH)                         return "P2 - URGENT";
    if (sev == MODERATE && age >= 60)        return "P2 - URGENT (Elderly)";
    if (sev == MODERATE)                     return "P3 - LESS URGENT";
    return                                          "P4 - ROUTINE";
}

// Inspired by Paper 4 (Mutual-Aid App) - standalone CPR guide for bystanders
void showCPRGuide() {
    cout << "\n===== QUICK CPR GUIDE =====\n";
    cout << " 1. Check response - Tap shoulder, shout 'Are you okay?'\n";
    cout << " 2. Call 108 immediately.\n";
    cout << " 3. 30 chest compressions - Hard & fast, centre of chest.\n";
    cout << " 4. 2 rescue breaths - Tilt head, lift chin, give 2 breaths.\n";
    cout << " 5. Repeat 30:2 cycle until help arrives.\n";
    cout << "===========================\n";
}

void showMenu(const string& currentName) {
    cout << "\n======== FIRST AID MENU ========\n";
    cout << "Current Patient: " << currentName << "\n";
    cout << "--------------------------------\n";
    cout << "1. Heart Attack\n2. Stroke\n3. Snake Bite\n";
    cout << "4. Asthma Attack\n5. Seizure\n6. Severe Bleeding\n";
    cout << "7. Minor Burn\n8. Sprain\n9. Fever\n10. Minor Cut\n";
    cout << "--------------------------------\n";
    cout << "11. View Current Patient Records\n";
    cout << "12. View All Patients Records\n";
    cout << "13. Clear All Records\n";
    cout << "14. Add New Patient\n";
    cout << "15. Switch Patient\n";
    cout << "16. Quick CPR Guide\n";
    cout << "0. Exit\nChoice: ";
}

int main() {
    cout << "====================================\n";
    cout << "   EMERGENCY FIRST AID SYSTEM v2.0\n";
    cout << "====================================\n\n";

    try {
        Patient* patients[10] = {nullptr};
        int patientCount = 0, currentIdx = 0;

        // Register first patient
        string name; int age, pulse;
        cin.ignore();
        cout << "Enter Patient Name : "; getline(cin, name);
        cout << "Enter Age         : "; cin >> age;
        cout << "Enter Pulse Rate  : "; cin >> pulse; cin.ignore();
        patients[patientCount++] = new Patient(name, age, pulse);

        // Paper 2: adjust risk if abnormal pulse
        Risk vitalRisk(0);
        if (pulse > 100 || pulse < 50) {
            vitalRisk += Risk(3);
            cout << "[!] Abnormal pulse detected. Risk score +3.\n";
        }

        Patient pCopy(*patients[0]);   // Copy constructor demo
        GenericDisplay<Patient>::show(*patients[0]);
        Patient::showTotal();
        pCopy.printRecord();           // Recordable interface demo

        RecordSystem rs;
        Risk risks[10];            // Per-patient risk scores
        risks[0] = vitalRisk;      // First patient starts with their vital sign risk
        Emergency* sessions[10] = {nullptr};
        int count = 0, choice;

        do {
            showMenu(patients[currentIdx]->getName());
            cin >> choice;

            if (choice == 0) break;

            if (choice == 11) {
                rs.viewCurrent(patients[currentIdx]->getName());
                risks[currentIdx].show();  // Show that patient's own risk score
                continue;
            }
            if (choice == 12) { rs.viewAll(); continue; }
            if (choice == 13) { rs.clearAll(); continue; }

            // Add new patient
            if (choice == 14) {
                if (patientCount >= 10) { cout << "Max patients reached.\n"; continue; }
                string n; int a, pl;
                cin.ignore();
                cout << "Enter Patient Name : "; getline(cin, n);
                cout << "Enter Age         : "; cin >> a;
                cout << "Enter Pulse Rate  : "; cin >> pl; cin.ignore();
                patients[patientCount] = new Patient(n, a, pl);
                GenericDisplay<Patient>::show(*patients[patientCount]);
                // Init this patient's risk with their pulse-based vital risk
                risks[patientCount] = Risk(0);
                if (pl > 100 || pl < 50) {
                    risks[patientCount] += Risk(3);
                    cout << "[!] Abnormal pulse detected. Risk score +3.\n";
                }
                Patient::showTotal();
                currentIdx = patientCount++;
                cout << "Switched to new patient: " << patients[currentIdx]->getName() << "\n";
                continue;
            }

            // Switch patient
            if (choice == 15) {
                if (patientCount == 1) { cout << "Only one patient registered.\n"; continue; }
                cout << "\nSelect patient:\n";
                for (int i = 0; i < patientCount; i++)
                    cout << i + 1 << ". " << patients[i]->getName() << "\n";
                int sel; cin >> sel;
                if (sel < 1 || sel > patientCount) { cout << "Invalid selection.\n"; continue; }
                currentIdx = sel - 1;
                cout << "Switched to: " << patients[currentIdx]->getName() << "\n";
                continue;
            }

            if (choice == 16) { showCPRGuide(); continue; }  // Paper 4

            Emergency* e = createEmergency(choice);
            if (!e) throw MyException();

            e->showInfo();
            e->showFirstAid();
            e->suggestMedicine();

            // Paper 1: Show triage priority based on patient age + condition severity
            cout << "Triage Priority: " << triagePriority(patients[currentIdx]->getAge(), e->getSeverity()) << "\n";

            risks[currentIdx] += Risk(e->getRiskScore());
            displayRisk(risks[currentIdx]);  // Friend function call
            rs.saveRecord(patients[currentIdx]->getName(), e->getConditionName(), e->getSeverity(), e->getRiskScore());

            if (e->getSeverity() == CRITICAL || e->getSeverity() == HIGH)
                cout << "\nCRITICAL CASE: Call 108 immediately!\n";

            sessions[count++] = e;
        } while (count < 10);

        cout << "\n===== RISK SUMMARY =====\n";
        for (int i = 0; i < patientCount; i++) {
            cout << "Patient: " << patients[i]->getName() << " -> ";
            risks[i].show();
        }

        for (int i = 0; i < count; i++) delete sessions[i];
        for (int i = 0; i < patientCount; i++) delete patients[i];
        cout << "\nSystem Closed Safely. Stay Safe!\n";

    } catch (MyException& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}

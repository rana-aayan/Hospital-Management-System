#include <iostream>
#include <cstring>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <windows.h>
#include <conio.h>

using namespace std;

class Patient {
	private:
		int patientId;
		string name;
		int age;
		string gender;
		string contact;
		double balance;
	public:
		Patient() {
			patientId = 0;
			name = "patient";
			age = 0;
			gender = "NA";
			contact = "NA";
			balance = 0.0;
		}
		Patient (int PatID, string PatName, int patientAge, string g, string c, double b) {
			patientId = PatID;
			name = PatName;
			age = patientAge;
			gender = g;
			contact = c;
			balance = b;
		}
		void setpatientId(int PatID) {
			patientId = PatID;
		}
		void setpatientname(string PatName) {
			name = PatName;
		}
		void setpatientAge(int patientAge) {
			age = patientAge;
		}
		void setgender(string g) {
			gender = g;
		}
		void setcontact(string c) {
			contact = c;
		}
		void setbalance(double b) {
			balance = b;
		}
		int getpatientId() {
			return patientId;
		}
		string getpatientname() {
			return name;
		}
		int getpatientAge() {
			return age;
		}
		string getgender() {
			return gender;
		}
		string getcontact() {
			return contact;
		}
		double getbalance() {
			return balance;
		}
};

class Doctor {
	private:
		int doc_id;
		string name;
		string specialty;
		int experience;
	public:
		Doctor() {
			doc_id = 0;
			name = "doctor";
			specialty = "none";
			experience = 0;
		}
		Doctor(int doctorId, string doctorName, string DocSpec, int DocExp) {
			doc_id = doctorId;
			name = doctorName;
			specialty = DocSpec;
			experience = DocExp;
		}
		void setdoc_id (int doctorId) {
			doc_id = doctorId;
		}
		void setname (string doctorName) {
			name = doctorName;
		}
		void setspecialty (string DocSpec) {
			specialty = DocSpec;
		}
		void setexperience (int DocExp) {
			experience = DocExp;
		}
		int getdoc_id() {
			return doc_id;
		}
		string getname() {
			return name;
		}
		string getspecialty() {
			return specialty;
		}
		int getexperience() {
			return experience;
		}

};

class Appointment {
	private:
		int patientId;
		int doctorId;
		char date[11];
		char time[10];
	public:
		Appointment() {
			patientId = 0;
			doctorId = 0;
			strncpy(date, "0000-00-00", sizeof(date));
			strncpy(time, "00:00 AM", sizeof(time));
		}
		void setpatientId(int pId) {
			patientId = pId;
		}
		void  setdoctorId(int dId) {
			doctorId = dId;
		}
		void setdate(const char* newDate) {
			strncpy(date, newDate, sizeof(date) - 1);
			date[sizeof(date) - 1] = '\0';
		}
		void setTime(const char* newTime) {
			strncpy(time, newTime, sizeof(time)  - 1);
			time[sizeof(time) - 1] =  '\0';
		}
		int getpatientId() {
			return patientId;
		}
		int getdoctorId() {
			return doctorId;
		}
		const char* getdate() {
			return date;
		}
		const char* getTime() {
			return time;
		}
};

class Treatment {
	private:
		int patientId;
		string description;
		double cost;
		bool paid;
	public:
		Treatment() {
			patientId = 0;
			description = "None";
			cost = 0.0;
			paid = false;
		}
		void setpatId(int pId) {
			patientId = pId;
		}
		void setdescription (string d) {
			description = d;
		}
		void setcost (double c) {
			cost = c;
		}
		void setpaid(bool p) {
			paid = p;
		}
		int getpatId() {
			return patientId;
		}
		string getdescription() {
			return description;
		}
		double getcost() {
			return cost;
		}
		bool getpaid() {
			return paid;
		}
};

// ==========================================
// FUNCTION PROTOTYPES (The Blueprint)
// ==========================================

// --- Phase 1: Architect Tools ---
void cleanFile();
bool isValidRecord();

void setColor(int colorCode) {
    // Standard Codes: 
    // 7  = Default White
    // 10 = Light Green (Success)
    // 11 = Light Cyan (Headers/Borders)
    // 12 = Light Red (Errors/Cancellations)
    // 14 = Yellow (Prompts/Warnings)
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, colorCode);
}

string getHiddenPassword() {
    string password = "";
    char ch;
    while ((ch = _getch()) != 13) {
        if (ch == 8) { 
            if (password.length() > 0) {
                cout << "\b \b"; 
                password.pop_back(); 
            }
        } else {
            password += ch;
            cout << '*';  
        }
    }
    cout << "\n";
    return password;
}

int getLockoutChoice() {
    int choice = 1;
    int key = 0;
    string options[2] = {"Try Again", "Exit System"};
    
    while (true) {
        system("cls");
//        cout << "\n\n";
        setColor(12); 
        cout << "\n\n\n\n\n\n\n\t\t\t\t+=========================================+\n";
        cout << "\t\t\t\t|    SYSTEM LOCKED: MAX ATTEMPTS REACHED  |\n";
        cout << "\t\t\t\t+=========================================+\n\n";
        setColor(7);
        
        for (int i = 0; i < 2; i++) {
            if (i + 1 == choice) {
                setColor(10); 
                cout << "\t\t\t\t      ==> [ " << left << setw(13) << options[i] << " ] <== \n";
                setColor(7);
            } else {
                cout << "\t\t\t\t          " << left << setw(13) << options[i] << "\n";
            }
        }
        key = _getch();
        if (key == 224) { 
            key = _getch(); 
            if (key == 72 && choice > 1) { choice--; }
            if (key == 80 && choice < 2) { choice++; }
        } else if (key == 13) { 
            return choice; 
        }
    }
}
void displayExitScreen() {
    system("cls"); 
    
    setColor(11); 
    cout << "\n\n\n\n\n\n\n\t\t\t\t+=========================================+\n";
    cout << "\t\t\t\t|        SYSTEM SHUTDOWN INITIATED        |\n";
    cout << "\t\t\t\t+=========================================+\n\n";
    
    setColor(14); 
    cout << "\t\t\t\t           Saving files... \n";
    Sleep(700);
    
    cout << "\t\t\t\t           Freeing memory...   \n";
    Sleep(700); 
    setColor(10); 
    cout << "\n\t\t\t\t       System safely terminated. \n";
    cout << "\t\t\t\t               Goodbye!          \n\n\n\n";
    
    setColor(7); 
    Sleep(1200); 
}

bool systemLogin() {
    string correctUser = "admin";
    string correctPass = "admin123";
    
    string inputUser;
    string inputPass;
    int attempts = 0;
    const int MAX_ATTEMPTS = 3;
    
    while (true) { 
        while (attempts < MAX_ATTEMPTS) {
            system("cls");
//            cout << "\n\n";
            setColor(11); // Cyan Header
            cout << "\n\n\n\n\n\n\n\t\t\t\t+=========================================+\n";
            cout << "\t\t\t\t|          SECURE SYSTEM LOGIN            |\n";
            cout << "\t\t\t\t+=========================================+\n\n";
            setColor(7);
            if (attempts > 0) {
                setColor(14); // Yellow warning
                cout << "\t\t\t\tWarning: Invalid Credentials.\n";
                cout << "\t\t\t\tAttempts remaining: " << (MAX_ATTEMPTS - attempts) << "\n\n";
                setColor(7);
            }
            
            cout << "\t\t\t\tUsername: ";
            cin >> inputUser;
            
            cout << "\t\t\t\tPassword: ";
            inputPass = getHiddenPassword(); 
            if (inputUser == correctUser && inputPass == correctPass) {
                setColor(10);
                cout << "\n \t\t\t\tAccess Granted. Initializing System...\n";
                setColor(7);
                Sleep(1500); 
                return true; 
            } else {
                attempts++;
            }
        }
        int lockoutAction = getLockoutChoice();
        
        if (lockoutAction == 1) {
            attempts = 0; 
        } else {
            return false; 
        }
    }
}

int getMainMenuChoice() {
    int choice = 1; 
    int key = 0;
    
    string options[6] = {
        "Patient Management",
        "Doctor Management",
        "Appointments Management",
        "Treatments & Billing",
        "Search & Reports",
        "Exit System"
    };
    
    while (true) {
        system("cls"); 
        
        setColor(11); // Cyan for the header
        cout << "\n\n\n\n\n\n\n\t\t\t\t+=========================================+\n";
        cout << "\t\t\t\t|       HOSPITAL MANAGEMENT SYSTEM        |\n";
        cout << "\t\t\t\t+=========================================+\n\n";
        setColor(7); // Back to white
        
        for (int i = 0; i < 6; i++) {
            if (i + 1 == choice) {
                setColor(10); 
                cout << "\t\t\t\t      ==> [ " << options[i] << " ] <== \n";
                setColor(7);
            } else {
                cout << "\t\t\t\t          " << options[i] << "\n";
            }
        }
        cout << "\n\t\t\t    (Use UP/DOWN arrows to navigate and ENTER to select)\n";
        key = _getch();
        
        if (key == 224) { 
            key = _getch(); 
            if (key == 72 && choice > 1) { 
                choice--; 
            }
            if (key == 80 && choice < 6) { 
                choice++; 
            }
        } else if (key == 13) { 
            return choice; 
        }
    }
}

string validateGender(string gender) {
    string upperGender = "";
    for (char c : gender) {
        upperGender += toupper(c);
    }
    if (upperGender == "MALE" || upperGender == "M") {
        return "Male";
    }
    if (upperGender == "FEMALE" || upperGender == "F") {
        return "Female"; 
    }
    return "Invalid"; 
}

bool isValidPhoneNumber(string phone) {
		if (phone.empty()) return false;
	
	if (phone.length() < 10 || phone.length() > 13) return false;
	
	for (char c : phone) {
		if (!isdigit(c) && c != '+' && c != '-') {
			return false;  
		}
	}
	return true;
}

void loadPatientList(Patient*& PatArray, int& PatientCount) {
	ifstream LoadPat("patients.txt");
	string dummyline;
	PatientCount = 0;
	if (!LoadPat.is_open()) {
		setColor(12);
		cout << "Error: Could now open patients.txt for reading.\n";
		setColor(7);
		return;
	}
	while (getline(LoadPat, dummyline)) {
		if (dummyline != "") {
			PatientCount++;
		}
	}
	LoadPat.close();
	if (PatientCount == 0) {
		setColor(12);
		cout << "No Patients found in the file.\n";
		setColor(7);
		return;
	}
	PatArray = new Patient[PatientCount];
	LoadPat.open("patients.txt");
	string line;
	int index = 0;
	while (getline(LoadPat, line)) {
		if (line == "") continue;
		stringstream ss(line);
		string tempID, patName, tempAge, patGender, patcontact, tempBalance;
		getline(ss, tempID, '#');
		getline(ss, patName, '#');
		getline(ss, tempAge, '#');
		getline(ss, patGender, '#');
		getline(ss, patcontact, '#');
		getline(ss, tempBalance, '#');
		int finalID = stoi(tempID);
		int finalAge = stoi(tempAge);
		double finalBal = stod(tempBalance);
		PatArray[index].setpatientId(finalID);
		PatArray[index].setpatientname(patName);
		PatArray[index].setpatientAge(finalAge);
		PatArray[index].setgender(patGender);
		PatArray[index].setcontact(patcontact);
		PatArray[index].setbalance(finalBal);
		index++;
	}
	LoadPat.close();
}
void addPatient(Patient &P) {
    int PatID;
    string PatName, PatGen, contact;
    int age;
    double bal;

    do {
        cout << "Enter Patient ID: ";
        if (!(cin >> PatID)) { 
            cin.clear();
            cin.ignore(10000, '\n'); 
            PatID = 0;
        }
    } while (PatID <= 0);
    cin.ignore(); 

    do {
        cout << "Enter Patient Name (Required): ";
        getline(cin, PatName);
        
        if (PatName.empty() || PatName.find_first_not_of(' ') == string::npos) {
            setColor(14);
            cout << "Name cannot be blank. Please enter a valid name.\n";
            setColor(7);
        }
    } while (PatName.empty() || PatName.find_first_not_of(' ') == string::npos);
    do {
        cout << "Enter " << PatName << "'s Age: ";
        if (!(cin >> age)) {
            cin.clear();
            cin.ignore(10000, '\n');
            age = -1;
        }
    } while (age < 0);
    cin.ignore();
    do {
        cout << "Enter " << PatName << "'s gender (M/F): ";
        getline(cin, PatGen);
        PatGen = validateGender(PatGen); 
        
        if (PatGen == "Invalid") {
            setColor(14); 
            cout << "Invalid input. Please type 'M' or 'F'.\n";
            setColor(7);
        }
    } while (PatGen == "Invalid");
    do {
        cout << "Enter " << PatName << "'s contact No (Required): ";
        getline(cin, contact);
        
        if (!isValidPhoneNumber(contact)) {
            setColor(14);
            cout << "Invalid or missing format. Use 10-13 digits.\n";
            setColor(7);
        }
    } while (!isValidPhoneNumber(contact));
    cout << "Enter " << PatName << "'s starting balance: Rs. ";
    if (!(cin >> bal)) {
        cin.clear();
        cin.ignore(10000, '\n');
        bal = 0.0;
    }
    P.setpatientId(PatID);
    P.setpatientname(PatName);
    P.setpatientAge(age);
    P.setgender(PatGen);
    P.setcontact(contact);
    P.setbalance(bal);
}

void updatePatient(Patient P[], int PatCount) {
	int tempID;
	cout << "Enter Patient ID: ";
	cin >> tempID;
	bool found = false;
	for (int i = 0; i < PatCount; i++) {
		if (P[i].getpatientId() == tempID) {
			found = true;
			cout << "\nPatient Found!\n";
			cout << "Name: " << P[i].getpatientname() << "\n";
			cout << "Age: " << P[i].getpatientAge() << "\n";
			cout << "Gender: " << P[i].getgender() << "\n";
			cout << "Contact: " << P[i].getcontact() << "\n";
			cout << "Balance: Rs. " << P[i].getbalance() << "\n";
			int choice;
			do {
				cout << "\n1. Update ID\n"
				     << "2. Update Name\n"
				     << "3. Update Age\n"
				     << "4. Update Gender\n"
				     << "5. Update Contact\n"
				     << "6. Update Balance\n"
				     << "7. Go Back\n";
				cout << "What do you want to update?: ";
				cin >> choice;

				switch (choice) {
					case 1: {
						int newID;
						cout << "\nEnter new ID: ";
						cin >> newID;
						P[i].setpatientId(newID);
						break;
					}
					case 2: {
						string newName;
						cin.ignore();
						cout << "\nEnter new name: ";
						getline(cin, newName);
						P[i].setpatientname(newName);
						break;
					}
					case 3: {
						int newAge;
						cout << "\nEnter new age: ";
						cin >> newAge;
						P[i].setpatientAge(newAge);
						break;
					}
					case 4: {
						string newGender;
						cin.ignore();
						cout << "\nEnter new gender: ";
						getline(cin, newGender);
						P[i].setgender(newGender);
						break;
					}
					case 5: {
						string newContact;
						cin.ignore();
						cout << "\nEnter new contact: ";
						getline(cin, newContact);
						P[i].setcontact(newContact);
						break;
					}
					case 6: {
						double newBal;
						cout << "\nEnter new balance: ";
						cin >> newBal;
						P[i].setbalance(newBal);
						break;
					}
				}
			} while (choice != 7);
			break;
		}
	}

	if (found) {
		ofstream updatePats("patients.txt");
		for (int i = 0; i < PatCount; i++) {
			updatePats << P[i].getpatientId() << "#"
			           << P[i].getpatientname() << "#"
			           << P[i].getpatientAge() << "#"
			           << P[i].getgender() << "#"
			           << P[i].getcontact() << "#"
			           << P[i].getbalance() << "\n";
		}
		cout << "Updated Patient and file successfully! Returning to Patient Menu.\n";
		updatePats.close();
	} else {
		cout << "No Patient with such ID found, returning to Patient Menu!\n";
	}
}

void deletePatient(Patient P[], int& PatCount) {
	int tempID;
	cout << "Enter Patient ID to delete: ";
	cin >> tempID;
	bool found = false;
	for (int i = 0; i < PatCount; i++) {
		if (P[i].getpatientId() == tempID) {
			found = true;
			cout << "\nPatient Found: " << P[i].getpatientname() << "\n";
			break;
		}
	}
	if (found) {
		ofstream deletePat("patients.txt");
		for (int i = 0; i < PatCount; i++) {
			if (P[i].getpatientId() != tempID) {
				deletePat << P[i].getpatientId() << "#"
				          << P[i].getpatientname() << "#"
				          << P[i].getpatientAge() << "#"
				          << P[i].getgender() << "#"
				          << P[i].getcontact() << "#"
				          << P[i].getbalance() << "\n";
			}
		}
		cout << "Deleted Patient Successfully!\n";
		deletePat.close();
	} else {
		setColor(12);
		cout << "No such patient ID found, returning to menu.\n";
		setColor(7);
		Sleep(1500);
	}
}

void viewPatients(Patient P[], int PatCount) {
	setColor(11);
	cout << "\n-------------------------------------------------------------------------------\n";
	cout << left << setw(8) << "ID" << setw(2) << "|" << setw(18) << "Name" << setw(2) << "|" << setw(6) << "Age"
	     << setw(2) << "|" << setw(10) << "Gender" << setw(2) << "|" << setw(15) << "Contact" << setw(2) << "|" << setw(11) << "Balance" << "|";
	cout << "\n-------------------------------------------------------------------------------\n";
	setColor(7);
	for (int i = 0; i < PatCount; i++) {
		cout << left << setw(8) << P[i].getpatientId() << setw(2) << "|"
		     << setw(18) << P[i].getpatientname() << setw(2) << "|"
		     << setw(6) << P[i].getpatientAge() << setw(2) << "|"
		     << setw(10) << P[i].getgender() << setw(2) << "|"
		     << setw(15) << P[i].getcontact() << setw(2) << "|"
		     << "Rs. " << setw(7) << P[i].getbalance() << "|" << "\n";
	}
	cout << "---------------------------------------------------------------------------------\n";
}

//--------------------------------------
void loadDoctorList(Doctor*& docArray, int& docCount) {
	ifstream LoadDoc("doctors.txt");
	string dummyLine;
	docCount = 0;
	if (!LoadDoc.is_open()) {
		setColor(11);
		cout << "Error: Could not open doctors.txt for reading.\n";
		setColor(7);
		return;
	}
	while (getline(LoadDoc, dummyLine)) {
		if (dummyLine != "") {
			docCount++;
		}
	}
	LoadDoc.close();
	if (docCount == 0) {
		cout << "No doctors found in the file.\n";
		return;
	}
	docArray = new Doctor[docCount];
	LoadDoc.open("doctors.txt");
	string line;
	int index = 0;

	while (getline(LoadDoc, line)) {
		if (line == "") continue;
		stringstream ss(line);
		string tempID, docName, docSpec, tempExp;
		getline(ss, tempID, '#');
		getline(ss, docName, '#');
		getline(ss, docSpec, '#');
		getline(ss, tempExp, '#');
		int finalID = stoi(tempID);
		int finalExp = stoi(tempExp);
		docArray[index].setdoc_id(finalID);
		docArray[index].setname(docName);
		docArray[index].setspecialty(docSpec);
		docArray[index].setexperience(finalExp);

		index++;
	}
	LoadDoc.close();

}

void addDoctor(Doctor &D) {
	int DocID;
	string DocName;
	string DocSpec;
	int DocExp;
	cout << "Enter Doctor ID: ";
	cin >> DocID;
	cin.ignore();
	cout << "Enter Doctor Name: ";
	getline(cin, DocName);
	cout << "Enter Doctor Speciality: ";
	getline(cin, DocSpec);
	cout << "Enter Experience (in years): ";
	cin >> DocExp;
	D.setdoc_id(DocID);
	D.setname(DocName);
	D.setspecialty(DocSpec);
	D.setexperience(DocExp);
}

void updateDoctor(Doctor D[], int DocCount) {
	int tempID;
	cout << "Enter Doctor ID: ";
	cin >> tempID;
	bool found = false;
	for (int i = 0; i < DocCount; i++) {
		if (D[i].getdoc_id() == tempID) {
			found = true;
			cout << "Doctor Found!" << endl;
			cout << "Name: " << D[i].getname() << endl;
			cout << "Specialty: " << D[i].getspecialty() << endl;
			cout << "Experience: " << D[i].getexperience() << " years\n";
			int choice;
			do {
				cout << "\n1. Update ID"
				     "\n2. Update Name"
				     "\n3. Update Specialty"
				     "\n4. Update Experience"
				     "\n5. Go Back\n";
				cout << "What do you want to update?: ";
				cin >> choice;
				switch (choice) {
					case 1: {
						int tempIDchange;
						cout << "\nEnter new ID: ";
						cin >> tempIDchange;
						D[i].setdoc_id(tempIDchange);
						break;
					}
					case 2: {
						string tempNameChange;
						cin.ignore();
						cout << "\nEnter new name: ";
						getline(cin, tempNameChange);
						D[i].setname(tempNameChange);
						break;
					}
					case 3: {
						string tempSpecialtyChange;
						cin.ignore();
						cout << "\nEnter new specialty: ";
						getline(cin, tempSpecialtyChange);
						D[i].setspecialty(tempSpecialtyChange);
						break;
					}
					case 4: {
						int tempExpChange;
						cout << "\nEnter new experience: ";
						cin >> tempExpChange;
						D[i].setexperience(tempExpChange);
						break;
					}
				}
			} while (choice != 5);
		}
	}
	if (found) {
		ofstream updateDocs("doctors.txt");
		for (int i = 0; i < DocCount; i++) {
			updateDocs << D[i].getdoc_id() << "#" << D[i].getname() << "#" << D[i].getspecialty() << "#" << D[i].getexperience() << endl;
		}
		cout << "Updated Doctor and file successfully! Returning to Doctor Menu." << endl;
		updateDocs.close();
	} else if (!found) {
		setColor(12);
		cout << "No Doctor with such ID found, returning to Doctors Menu...\n";
		Sleep(1500);
		system("cls");
		setColor(7);
	}
}

void deleteDoctor(Doctor D[], int& DocCount) {
	int tempID;
	cout << "Enter Doctor ID: ";
	cin >> tempID;
	bool found = false;
	for (int i = 0; i < DocCount; i++) {
		if (D[i].getdoc_id() == tempID) {
			found = true;
			cout << "Doctor Found!" << endl;
			cout << "Name: " << D[i].getname() << endl;
			cout << "Specialty: " << D[i].getspecialty() << endl;
			cout << "Experience: " << D[i].getexperience() << " years\n";
		}
	}
	if (found) {
		ofstream deleteDoc("doctors.txt");
		for (int i = 0; i < DocCount; i++) {
			if (D[i].getdoc_id() != tempID) {
				deleteDoc << D[i].getdoc_id() << "#" << D[i].getname() << "#" << D[i].getspecialty() << "#" << D[i].getexperience() << endl;
			}
		}
		cout << "Deleted Doctor Successfully!" << endl;
		deleteDoc.close();
	} else if (!found) {
		cout << "No such doctor ID found, returning to main menu." << endl;
	}
}

void viewDoctors(Doctor D[], int DocCount) {
	cout << "\n--------------------------------------------------------------\n";
	cout << left << setw(5) << "ID" << setw(24) << "Name" << setw(20) << "Speciality" << "Experience";
	cout << "\n--------------------------------------------------------------\n";
	for (int i = 0; i < DocCount; i++) {
		cout << left << setw(5) << D[i].getdoc_id()
		     << setw(24) << D[i].getname()
		     << setw(20) << D[i].getspecialty()
		     << D[i].getexperience() << " years" << endl;
	}
	cout << "--------------------------------------------------------------\n";
}

// --- Phase 3: Intersections ---
void loadAppointmentFile(Appointment*& appointmentArray, int& count) {
	ifstream loadAppointments("appointments.txt");
	string dummyline;
	count =  0;
	if (!loadAppointments.is_open()) {
		cout << "Could not open appointments.txt for reading" << endl;
		return;
	}

	while (getline(loadAppointments, dummyline)) {
		if (dummyline != "") {
			count++;
		}
	}
	loadAppointments.close();

	if (count == 0) {
		cout << "No appointments added in file" << endl;
		return;
	}
	appointmentArray = new Appointment[count];
	loadAppointments.open("appointments.txt");
	string line;
	int index = 0;

	while (getline(loadAppointments, line)) {
		if (line == "") continue;
		stringstream ss(line);
		string tempPatID, tempDocID, tempDate, tempTime;
		getline(ss, tempPatID, '#');
		getline(ss, tempDocID, '#');
		getline(ss, tempDate, '#');
		getline(ss, tempTime, '#');
		int finalPatID = stoi(tempPatID);
		int finalDocID = stoi(tempDocID);
		appointmentArray[index].setpatientId(finalPatID);
		appointmentArray[index].setdoctorId(finalDocID);
		appointmentArray[index].setdate(tempDate.c_str());
		appointmentArray[index].setTime(tempTime.c_str());
		index++;
	}
	loadAppointments.close();
}
void scheduleAppointment(Patient*& P, int patCount, Doctor* D, int docCount) {
	int PatIDcheck;
	int PatIndex;
	cout << "Enter Patient ID: ";
	cin >> PatIDcheck;
	bool Patfound = false;
	for (int i = 0; i < patCount; i++) {
		if (P[i].getpatientId() == PatIDcheck) {
			Patfound = true;
			PatIndex = i;
			break;
		}
	}
	if (!Patfound) {
		cout << "No Patient with this ID found! Cancelling appointment." << endl;
		return;
	}

	int DocIDcheck;
	int DocIndex;
	cout << "Enter Doctor ID: ";
	cin >> DocIDcheck;
	bool Docfound = false;
	for (int i = 0; i < docCount; i++) {
		if(D[i].getdoc_id() == DocIDcheck) {
			Docfound = true;
			DocIndex = i;
			break;
		}
	}
	if (!Docfound) {
		cout << "No Doctor with this ID found! Cancelling appointment." << endl;
		return;
	}
	int AppointmentFee;
	cout << "Booking Appointment for Patient " << P[PatIndex].getpatientname() << " with "
	     << D[DocIndex].getname() << " (" << D[DocIndex].getspecialty() << ")" << endl;
	cout << "Enter consultation fee: ";
	cin >> AppointmentFee;
	if (P[PatIndex].getbalance() < AppointmentFee) {
		cout << "Patient does not have enough balance\n";
		cout << "Available Balance: " << P[PatIndex].getbalance() << endl;
		cout << "Consultation Fee: " << AppointmentFee << endl;
		cout << "Booking Cancelled, Update patient balance\n";
		return;
	}
	double newBalance;
	newBalance = P[PatIndex].getbalance() - AppointmentFee;
	P[PatIndex].setbalance(newBalance);
	cout << "Payment successful, Remaining Balance: Rs. " << newBalance << "\n";
	char newDate[11];
	char newTime[10];
	cin.ignore();
	cout << "Enter time for appointment (DD-MM-YYYY): ";
	cin.getline(newDate, 11);
	cout << "Enter Time (HH:MM AM/PM): ";
	cin.getline(newTime, 10);

	Appointment A;
	A.setpatientId(PatIDcheck);
	A.setdoctorId(DocIDcheck);
	A.setdate(newDate);
	A.setTime(newTime);
	ofstream addAppointment("appointments.txt", ios::app);
	addAppointment << A.getpatientId() << "#" << A.getdoctorId() << "#" << A.getdate() << "#" << A.getTime() << endl;
	addAppointment.close();
	ofstream updatePats("patients.txt");
	for (int i = 0; i < patCount; i++) {
		updatePats << P[i].getpatientId() << "#"
		           << P[i].getpatientname() << "#"
		           << P[i].getpatientAge() << "#"
		           << P[i].getgender() << "#"
		           << P[i].getcontact() << "#"
		           << P[i].getbalance() << "\n";
	}
	updatePats.close();
	cout << "\nAppointment scheduled successfully!\n";
}

void viewAppointments(Appointment A[], int totalCount) {
	int choice;
	do {
		cout << "\n=========================================\n";
		cout << "           View Appointments             \n";
		cout << "=========================================\n";
		cout << "1. View appointments for a Patient\n";
		cout << "2. View appointments for a Doctor\n";
		cout << "3. View all appointments\n";
		cout << "4. Go back\n";
		cout << "Enter your choice: ";
		cin >> choice;
		switch (choice) {
			case 1: {
				int tempID;
				cout << "Enter Patient ID: ";
				cin >> tempID;
				int patIndex;
				bool found = false;
				for (int i = 0; i < totalCount; i++) {
					if (A[i].getpatientId() == tempID) {
						found = true;
						patIndex = i;
						break;
					}
				}
				if(found) {
					cout << "\nDetails of appointment: \n";
					cout << "Patient ID: " << A[patIndex].getpatientId() << endl;
					cout << "Doctor ID: " << A[patIndex].getdoctorId() << endl;
					cout << "Date: " << A[patIndex].getdate() << endl;
					cout << "Time: " << A[patIndex].getTime() << endl;
					return;
				} else if (!found) {
					setColor(12);
					cout << "No appointments for patient with this ID found!" << endl;
					cout << "Returning to appointments menu\n";
					Sleep(1000);
					setColor(7);
					return;
				}
				break;
			}
			case 2: {
				int tempDocID;
				cout << "Enter Doctor ID: ";
				cin >> tempDocID;
				bool found = false;
				setColor(11);
				cout << "\n--------------------------------------------------\n";
				cout << left << setw(10) << "Pat ID" << setw(15) << "Date" << "Time" << "\n";
				cout << "--------------------------------------------------\n";
				setColor(7);
				for (int i = 0; i < totalCount; i++) {
					if (A[i].getdoctorId() == tempDocID) {
						found = true;
						cout << left << setw(10) << A[i].getpatientId()
						     << setw(15) << A[i].getdate()
						     << A[i].getTime() << "\n";
					}
				}
				cout << "--------------------------------------------------\n";
				if (!found) {
					setColor(12);
					cout << "No appointments found for Doctor ID: " << tempDocID << ".\n";
					cout << "Returning to menu\n";
					Sleep(1000);
					setColor(7);
					return;
				}
				return;
				break;
			}
			case 3: {
				setColor(11);
				cout << "\n------------------------------------------" << endl;
				cout << left << setw(6) << "PatID" << setw(2) << "|" << setw(6) << "DocID" << setw(2) << "|"
				     << setw(13)  << "Date" << setw(2) << "|" << setw(10) << "Time" << "|" << endl;
				cout << "------------------------------------------" << endl;
				setColor(7);
				for (int i = 0; i < totalCount; i++) {
					cout << left << setw(6) << A[i].getpatientId() << setw(2) << "|" << setw(6) << A[i].getdoctorId() << setw(2)
					     << "|" << setw(13) << A[i].getdate() << setw(2) << "|" << setw(10) << A[i].getTime() << "|" << endl;
				}
				cout << "------------------------------------------" << endl;
				return;
				break;
			}
		}
	} while (choice != 4);

}
void cancelAppointment(Appointment A[], int totalCount) {
	int choice;
	do {
		setColor(11);
		cout << "\n=========================================\n";
		cout << "             Cancel Appointments         \n";
		cout << "=========================================\n";
		setColor(7);
		cout << "1. Cancel Appointment for patient\n";
		cout << "2. Cancel Appointment for doctor\n";
		cout << "3. Return to appointments menu\n";
		cout << "Enter your choice: ";
		cin >> choice;
		switch (choice) {
			case 1: {
				int tempID;
				cout << "Enter Patient ID: ";
				cin >> tempID;
				int patIndex;
				bool found = false;
				for (int i = 0; i < totalCount; i++) {
					if (A[i].getpatientId() == tempID) {
						found = true;
						patIndex = i;
						break;
					}
				}
				if (found) {
					ofstream DelApp("appointments.txt");
					for (int i = 0; i < totalCount; i++) {
						if (A[i].getpatientId() !=  tempID) {
							DelApp << A[i].getpatientId() << "#" << A[i].getdoctorId() << "#" << A[i].getdate() << "#" << A[i].getTime() << endl;
						}
					}
					setColor(10);
					cout << "Appointment cancelled successfully!" << endl;
					Sleep(500);
					cout << "Returning to menu\n";
					Sleep(1000);
					setColor(7);
					DelApp.close();
					return;
				} else if (!found) {
					setColor(12);
					cout << "\nNo appointments for patient with this ID found!" << endl;
					Sleep(300);
					cout << "Returning to menu\n";
					Sleep(1000);
					setColor(7);
					return;
				}
				break;
			}
			case 2: {
				int tempID;
				cout << "Enter doctor ID: ";
				cin >> tempID;
				bool found = false;
				for (int i = 0; i < totalCount; i++) {
					if (A[i].getdoctorId() == tempID) {
						found  = true;
						break;
					}
				}
				if(found) {
					ofstream DelApp("appointments.txt");
					for (int i = 0; i < totalCount; i++) {
						if (A[i].getdoctorId() != tempID) {
							DelApp << A[i].getpatientId() << "#" << A[i].getdoctorId() << "#" << A[i].getdate() << "#" << A[i].getTime() << endl;
						}
					}
					setColor(10);
					cout << "Appointment cancelled successfully!" << endl;
					Sleep(500);
					cout << "Returning to menu\n";
					Sleep(1000);
					setColor(7);
					DelApp.close();
					return;
				} else if (!found) {
					setColor(12);
					cout << "No appointments for Doctor with this ID found!" << endl;
					Sleep(500);
					cout << "Returning to menu\n";
					Sleep(1000);
					setColor(7);
					return;
				}
				break;
			}
		}
	} while (choice != 3);
}

// ------------------------------
void loadTreatmentFile(Treatment*& TreatmentArray, int& totalCount) {
	ifstream loadTreatment("treatments.txt");
	string dummyline;
	totalCount = 0;
	if (!loadTreatment.is_open()) {
		cout << "Could not open treatments.txt for reading.\n";
		return;
	}
	while (getline(loadTreatment, dummyline)) {
		if (dummyline != "") {
			totalCount++;
		}
	}
	loadTreatment.close();
	if (totalCount == 0) {
		cout << "No treatments found in the file.\n";
		return;
	}
	TreatmentArray = new Treatment[totalCount];
	loadTreatment.open("treatments.txt");
	string line;
	int index = 0;

	while (getline(loadTreatment, line)) {
		if (line == "") continue;
		stringstream ss(line);
		string tempID, tempDesc, tempCost, tempPaid;
		getline(ss, tempID, '#');
		getline(ss, tempDesc, '#');
		getline(ss, tempCost, '#');
		getline(ss, tempPaid, '#');
		int finalID = stoi(tempID);
		double finalCost = stod(tempCost);
		bool finalPaid = false;
		if (tempPaid == "true") {
			finalPaid = true;
		}
		TreatmentArray[index].setpatId(finalID);
		TreatmentArray[index].setdescription(tempDesc);
		TreatmentArray[index].setcost(finalCost);
		TreatmentArray[index].setpaid(finalPaid);
		index++;
	}
	loadTreatment.close();
}

void addTreatment(Patient P[], int PatCount,  Treatment& T) {
	int tempID;
	cout << "Enter patient ID: ";
	cin >> tempID;
	bool found = false;
	int patIndex;
	for (int i = 0; i < PatCount; i++) {
		if (P[i].getpatientId() == tempID) {
			found = true;
			patIndex = i;
			break;
		}
	}
	if (found) {
		string description;
		double cost;
		bool paid = false;
		cin.ignore();
		cout << "Enter description for " << P[patIndex].getpatientname() << ": ";
		getline(cin, description);
		cout << "Enter the cost: ";
		cin >> cost;
		T.setpatId(tempID);
		T.setdescription(description);
		T.setcost(cost);
		T.setpaid(paid);
		if (P[patIndex].getbalance() < cost) {
			cout << "Treatment added successfully for " << P[patIndex].getpatientname() << endl;
			cout << "Patient has insufficient balance, status marked as unpaid" << endl;
		} else {
			cout << "Treatment added successfully for " << P[patIndex].getpatientname() << endl;
			cout << "To complete payment, visit update payment" << endl;
		}
	} else if (!found) {
		cout << "No Patient with this ID found, add patient first" << endl;
		return;
	}

}

string checkStatus(Treatment T) {
	if (T.getpaid() == 1) {
		return "Paid";
	} else {
		return "Unpaid";
	}
}

void viewTreatments(Treatment T[], int TreatCount) {
	int choice;
	do {
		cout << "\n=========================================\n";
		cout << "              View Treatments            \n";
		cout << "=========================================\n";
		cout << "1. View treatments for a patient\n";
		cout << "2. View all treatments\n";
		cout << "3. Exit to Treatments Menu\n";
		cout << "Enter your choice: ";
		cin >> choice;
		switch (choice) {
			case 1: {
				int tempID;
				cout << "Enter patient ID: ";
				cin >> tempID;
				bool found = false;
				cout << "\n----------------------------------------------------------------\n";
				cout << left << "| " << setw(8) << "Pat ID"
				     << "| " << setw(28) << "Description"
				     << "| " << setw(10) << "Cost"
				     << "| " << setw(8) << "Status" << " |\n";
				cout << "----------------------------------------------------------------\n";
				for (int i = 0; i < TreatCount; i++) {
					if (T[i].getpatId() == tempID) {
						found = true;
						cout << left << "| " << setw(8) << T[i].getpatId()
						     << "| " << setw(28) << T[i].getdescription()
						     << "| Rs." << setw(7) << T[i].getcost()
						     << "| " << setw(8) << checkStatus(T[i]) << " |\n";
					}
				}
				cout << "----------------------------------------------------------------\n";
				if (!found) {
					cout << "No treatments found for Patient ID: " << tempID << "\n";
				}
				break;
			}
			case 2: {
				if (TreatCount == 0) {
					cout << "No treatments in the database.\n";
					break;
				}
				cout << "\n----------------------------------------------------------------\n";
				cout << left << "| " << setw(8) << "Pat ID"
				     << "| " << setw(28) << "Description"
				     << "| " << setw(10) << "Cost"
				     << "| " << setw(8) << "Status" << " |\n";
				cout << "----------------------------------------------------------------\n";
				for (int i = 0; i < TreatCount; i++) {
					cout << left << "| " << setw(8) << T[i].getpatId()
					     << "| " << setw(28) << T[i].getdescription()
					     << "| Rs." << setw(7) << T[i].getcost()
					     << "| " << setw(8) << checkStatus(T[i]) << " |\n";
				}
				cout << "----------------------------------------------------------------\n";
				break;
			}
			case 3:
				cout << "Returning to Treatments Menu...\n";
				break;
			default:
				cout << "Invalid choice. Please try again.\n";
				break;
		}
	} while (choice != 3);
}

void updatePayment(Treatment T[], int TreatCount, Patient P[], int PatCount) {
	int choice;
	do {
		cout << "\n=========================================\n";
		cout << "            Update Payment Manager        \n";
		cout << "==========================================\n";
		cout << "1. View all unpaid Treatments\n";
		cout << "2. Enter payment for patients\n";
		cout << "3. Exit\n";
		cout << "Enter your choice: ";
		cin >> choice;
		switch (choice) {
			case 1: {
				cout << "\n-------------------------------------------------------\n";
				cout << left << setw(5) << "ID" << setw(2) << "|" << setw(28) << "Description"
				     << setw(2) << "|" << setw(7) << "Cost" << setw(2) <<  "|" << setw(8) << "Status"
				     << setw(2) << "|" << endl;
				cout << "-------------------------------------------------------\n";
				for (int i = 0; i < TreatCount; i++) {
					if (T[i].getpaid() == 0) {
						cout << left << setw(5) << T[i].getpatId() << setw(2) << "|" << setw(28) << T[i].getdescription()
						     << setw(2) << "|" << setw(7) << T[i].getcost() << setw(2) << "|" << setw(8) << "Unpaid"
						     << setw(2) << "|" << endl;
					}
				}
				cout << "-------------------------------------------------------\n";
				break;
			}
			case 2: {
				int tempID;
				cout << "Enter patient ID: ";
				cin >> tempID;
				bool foundUnpaid = false;
				int index = -1;
				for (int i = 0; i < TreatCount; i++) {
					if (T[i].getpatId() == tempID && T[i].getpaid() == 0) {
						foundUnpaid = true;
						index = i;
						break;
					}
				}

				if (foundUnpaid) {
					int patIndex = -1;
					bool patFound = false;
					for (int i = 0; i < PatCount; i++) {
						if (T[index].getpatId() == P[i].getpatientId()) {
							patIndex = i;
							patFound = true;
							break;
						}
					}
					if (patFound) {
						if (P[patIndex].getbalance() < T[index].getcost()) {
							cout << "\nUnable to complete payment, patient has insufficient balance.\n";
							cout << "Treatment Cost: Rs. " << T[index].getcost() << "\n";
							cout << "Available Balance: Rs. " << P[patIndex].getbalance() << "\n";
							cout << "Returning to menu. Please update patient balance first.\n";
						} else {
							double newBal = P[patIndex].getbalance() - T[index].getcost(); // Semicolon fixed
							P[patIndex].setbalance(newBal);
							T[index].setpaid(1);
							cout << "\nPayment successful for: " << T[index].getdescription() << "\n";
							cout << "Remaining patient balance: Rs. " << P[patIndex].getbalance() << "\n";
							ofstream updatePats("patients.txt");
							for (int i = 0; i < PatCount; i++) {
								updatePats << P[i].getpatientId() << "#"
								           << P[i].getpatientname() << "#"
								           << P[i].getpatientAge() << "#"
								           << P[i].getgender() << "#"
								           << P[i].getcontact() << "#"
								           << P[i].getbalance() << "\n";
							}
							updatePats.close();
							ofstream updateTreats("treatments.txt");
							for (int i = 0; i < TreatCount; i++) {
								string statusStr;
								if (T[i].getpaid() == 1) {
									statusStr = "true";
								} else {
									statusStr = "false";
								}
								updateTreats << T[i].getpatId() << "#"
								             << T[i].getdescription() << "#"
								             << T[i].getcost() << "#"
								             << statusStr << "\n";
							}
							updateTreats.close();
							cout << "files successfully updated. Returning to menu...\n";
						}
					} else {
						cout << "Critical Error: Patient record missing from files!\n";
					}
				} else {
					cout << "\nNo unpaid treatments found for Patient ID: " << tempID << ".\n";
				}
				break;
			}
		}
	} while (choice != 3);
}
void generateBill(Treatment T[], int TreatCount, Patient P[], int PatCount) {
	int tempID;
	cout << "\n=========================================\n";
	cout << "             Generate Invoice            \n";
	cout << "=========================================\n";
	cout << "Enter Patient ID: ";
	cin >> tempID;
	int patIndex = -1;
	bool patFound = false;
	for (int i = 0; i < PatCount; i++) {
		if (P[i].getpatientId() == tempID) {
			patIndex = i;
			patFound = true;
			break;
		}
	}
	if (!patFound) {
		cout << "Error: Patient ID not found in the system.\n";
		return;
	}
	double totalBilled = 0.0;
	double totalOutstanding = 0.0;
	bool hasTreatments = false;
	cout << "\n\n**************************************************************\n";
	cout << "                     HOSPITAL INVOICE                         \n";
	cout << "**************************************************************\n";
	cout << "Patient Name: " << P[patIndex].getpatientname() << "\n";
	cout << "Patient ID:   " << P[patIndex].getpatientId() << "\n";
	cout << "Contact:      " << P[patIndex].getcontact() << "\n";
	cout << "--------------------------------------------------------------\n";
	cout << left << setw(30) << "Treatment Description" << setw(15) << "Amount" << "Status" << "\n";
	cout << "--------------------------------------------------------------\n";
	for (int i = 0; i < TreatCount; i++) {
		if (T[i].getpatId() == tempID) {
			hasTreatments = true;
			totalBilled += T[i].getcost();
			string statusStr;
			if (T[i].getpaid() == 1) {
				statusStr = "Paid";
			} else {
				statusStr = "Unpaid";
				totalOutstanding += T[i].getcost();
			}
			cout << left << setw(30) << T[i].getdescription()
			     << "Rs. " << setw(11) << T[i].getcost()
			     << statusStr << "\n";
		}
	}
	if (!hasTreatments) {
		cout << "No treatments on record for this patient.\n";
	}
	cout << "--------------------------------------------------------------\n";
	cout << right << setw(40) << "Total Billed: Rs. " << totalBilled << "\n";
	cout << right << setw(40) << "Total Outstanding (Due): Rs. " << totalOutstanding << "\n";
	cout << right << setw(40) << "Patient Wallet Balance: Rs. " << P[patIndex].getbalance() << "\n";
	cout << "**************************************************************\n\n";
	//------------------------ Test -----------------------------------//
	string filename = "Invoice_" + to_string(tempID) + ".txt";
	ofstream outBill(filename);
	outBill << "HOSPITAL INVOICE\n";
	outBill.close();
	cout << "A digital copy of this invoice has been saved as " << filename << ".\n";
	//---------------------------------------------------------------------------------//
}

void searchPatientsBydoc_ID(Appointment A[], int ApptCount, Patient P[], int PatCount) {
	int searchDocID;
	cout << "\nEnter Doctor ID to view their patients: ";
	cin >> searchDocID;
	bool found = false;
	int printedIDs[100];
	int printCount = 0;
	cout << "\n--------------------------------------------------------------\n";
	cout << left << setw(10) << "Pat ID" << setw(20) << "Patient Name" << setw(15) << "Contact\n";
	cout << "--------------------------------------------------------------\n";
	for (int i = 0; i < ApptCount; i++) {
		if (A[i].getdoctorId() == searchDocID) {
			int foundPatID = A[i].getpatientId();
			bool alreadyPrinted = false;
			for (int k = 0; k < printCount; k++) {
				if (printedIDs[k] == foundPatID) {
					alreadyPrinted = true;
					break;
				}
			}
			if (!alreadyPrinted) {
				printedIDs[printCount] = foundPatID;
				printCount++;

				for (int j = 0; j < PatCount; j++) {
					if (P[j].getpatientId() == foundPatID) {
						found = true;
						cout << left << setw(10) << P[j].getpatientId()
						     << setw(20) << P[j].getpatientname()
						     << setw(15) << P[j].getcontact() << "\n";
						break;
					}
				}
			}
		}
	}
	cout << "--------------------------------------------------------------\n";
	if (!found) {
		cout << "No patients found for Doctor ID: " << searchDocID << "\n";
	}
}

void searchDoctorBySpecialty(Doctor D[], int DocCount) {
	string searchSpec;
	cout << "\nEnter specialty to search for (e.g., Cardiologist): ";
	cin.ignore();
	getline(cin, searchSpec);
	bool found = false;

	cout << "\n--------------------------------------------------------------\n";
	cout << left << setw(5) << "ID" << setw(24) << "Name" << setw(20) << "Specialty" << "Experience";
	cout << "\n--------------------------------------------------------------\n";

	for (int i = 0; i < DocCount; i++) {
		if (D[i].getspecialty() == searchSpec) {
			found = true;
			cout << left << setw(5) << D[i].getdoc_id()
			     << setw(24) << D[i].getname()
			     << setw(20) << D[i].getspecialty()
			     << D[i].getexperience() << " years\n";
		}
	}
	cout << "--------------------------------------------------------------\n";
	if (!found) {
		cout << "No doctors found with the specialty: " << searchSpec << "\n";
	}
}

void viewTreatmentsByDoctor(Appointment A[], int ApptCount, Treatment T[], int TreatCount) {
	int searchDocID;
	cout << "\nEnter Doctor ID to view their patients' treatments: ";
	cin >> searchDocID;
	bool found = false;
	int checkedIDs[100];
	int checkCount = 0;

	cout << "\n------------------------------------------------------------------\n";
	cout << left << "| " << setw(8) << "Pat ID"
	     << "| " << setw(28) << "Description"
	     << "| " << setw(10) << "Cost"
	     << "| " << setw(8) << "Status" << " |\n";
	cout << "------------------------------------------------------------------\n";
	for (int i = 0; i < ApptCount; i++) {
		if (A[i].getdoctorId() == searchDocID) {
			int targetPatID = A[i].getpatientId();
			bool alreadyChecked = false;
			for (int k = 0; k < checkCount; k++) {
				if (checkedIDs[k] == targetPatID) alreadyChecked = true;
			}
			if (!alreadyChecked) {
				checkedIDs[checkCount] = targetPatID;
				checkCount++;
				for (int j = 0; j < TreatCount; j++) {
					if (T[j].getpatId() == targetPatID) {
						found = true;
						cout << left << "| " << setw(8) << T[j].getpatId()
						     << "| " << setw(28) << T[j].getdescription()
						     << "| Rs." << setw(7) << T[j].getcost()
						     << "| " << setw(8) << checkStatus(T[j]) << " |\n";
					}
				}
			}
		}
	}
	cout << "------------------------------------------------------------------\n";
	if (!found) {
		cout << "No treatments found linked to Doctor ID: " << searchDocID << "\n";
	}
}

void sortDoctorsByExperience(Doctor D[], int DocCount) {
	if (DocCount == 0) {
		cout << "No doctors to sort.\n";
		return;
	}
	for (int i = 0; i < DocCount - 1; i++) {
		for (int j = 0; j < DocCount - i - 1; j++) {
			if (D[j].getexperience() < D[j+1].getexperience()) {
				Doctor temp = D[j];
				D[j] = D[j+1];
				D[j+1] = temp;
			}
		}
	}
	cout << "\nDoctors successfully sorted by experience (Highest to Lowest)!\n";
	viewDoctors(D, DocCount);
}

void removeDuplicatePatients(Patient*& P, int& PatCount) {
	bool duplicatesFound = false;
	for (int i = 0; i < PatCount; i++) {
		for (int j = i + 1; j < PatCount; ) {

			if (P[i].getpatientId() == P[j].getpatientId()) {
				duplicatesFound = true;
				cout << "Removed duplicate record for Patient ID: " << P[i].getpatientId() << "\n";
				for (int k = j; k < PatCount - 1; k++) {
					P[k] = P[k + 1];
				}
				PatCount--;
			} else {
				j++;
			}
		}
	}

	if (duplicatesFound) {
		ofstream updatePats("patients.txt");
		for (int i = 0; i < PatCount; i++) {
			updatePats << P[i].getpatientId() << "#"
			           << P[i].getpatientname() << "#"
			           << P[i].getpatientAge() << "#"
			           << P[i].getgender() << "#"
			           << P[i].getcontact() << "#"
			           << P[i].getbalance() << "\n";
		}
		updatePats.close();
		cout << "\nDatabase successfully cleaned of duplicates!\n";
	} else {
		cout << "\nDatabase is clean. No duplicate Patient IDs found.\n";
	}
}




string convertTimeTo12Hour(string time24) {

	if (time24.length() < 5) return "Invalid";
	
	int hours = stoi(time24.substr(0, 2));
	int minutes = stoi(time24.substr(3, 2));
	if (hours < 0 || hours > 23 || minutes < 0 || minutes > 59) {
		return "Invalid";
	}
		string period = "AM";
			if (hours >= 12) {
		period = "PM";
		if (hours > 12) hours -= 12;
	} else if (hours == 0) {
		hours = 12;
	}
	
	stringstream ss;
	ss << setfill('0') << setw(2) << hours << ":" << setw(2) << minutes << " " << period;
	return ss.str();
}

void cleanPatientFile() {
    ifstream inFile("patients.txt");
    if (!inFile) return; 

    ofstream tempFile("temp_patients.txt"); 
    string line;
    int cleanedCount = 0;

    while (getline(inFile, line)) {
        if (line == "") continue;

        stringstream ss(line);
        string id, name, age, gender, contact, balance;

        getline(ss, id, '#');
        getline(ss, name, '#');
        getline(ss, age, '#');
        getline(ss, gender, '#');
        getline(ss, contact, '#');
        getline(ss, balance, '#');
        if (!isValidPhoneNumber(contact)) {
            cleanedCount++;
            continue; 
        }
        gender = validateGender(gender);
        tempFile << id << "#" << name << "#" << age << "#" 
                 << gender << "#" << contact << "#" << balance << "\n";
    }

    inFile.close();
    tempFile.close();
    remove("patients.txt");
    rename("temp_patients.txt", "patients.txt");
}

void cleanAppointmentFile() {
    ifstream inFile("appointments.txt");
    if (!inFile) return;

    ofstream tempFile("temp_appointments.txt");
    string line;

    while (getline(inFile, line)) {
        if (line == "") continue;

        stringstream ss(line);
        string patId, docId, date, time;
        getline(ss, patId, '#');
        getline(ss, docId, '#');
        getline(ss, date, '#');
        getline(ss, time, '#');
        if (time.find("AM") == string::npos && time.find("PM") == string::npos) {
            time = convertTimeTo12Hour(time);
        }
        tempFile << patId << "#" << docId << "#" << date << "#" << time << "\n";
    }
    inFile.close();
    tempFile.close();
    remove("appointments.txt");
    rename("temp_appointments.txt", "appointments.txt");
}

void cleanFile() {
    cleanPatientFile();
    cleanAppointmentFile();
}

// ==========================================
// MAIN FUNCTION (The App Loop)
// ==========================================

int main() {
	cleanFile();
	bool accessGranted = systemLogin();
    if (!accessGranted) {
        system("cls");
        cout << "\n\n          System Terminated. Goodbye.\n\n";
        return 0; 
    }
	Patient* thePatients = nullptr;
	int totalPatients = 0;
	loadPatientList(thePatients, totalPatients);

	Doctor* myDoctors = nullptr;
	int totalDoctors = 0;
	loadDoctorList(myDoctors, totalDoctors);

	Appointment* myAppointments = nullptr;
	int totalAppointments = 0;
	loadAppointmentFile(myAppointments, totalAppointments);

	Treatment* myTreatments = nullptr;
	int totalTreatments = 0;
	loadTreatmentFile(myTreatments, totalTreatments);

    bool isRunning = true;
    while (isRunning) {
        int choice = getMainMenuChoice();
        system("cls"); 
		switch(choice) {
			case 1: {
				Patient Pat;
				int choice;
				do {
					cout << "\n=========================================\n";
					cout << "             Patient Management            \n";
					cout << "=========================================\n";
					cout << "1. Add Patient\n";
					cout << "2. Update Patient\n";
					cout << "3. Delete Patient\n";
					cout << "4. View Patients\n";
					cout << "5. Back to Main Menu\n";
					cout << "Enter your choice: ";
					cin >> choice;
					switch (choice) {
						case 1: {
							addPatient(Pat);
							ofstream AddPat("patients.txt", ios::app);
							AddPat << Pat.getpatientId() << "#" << Pat.getpatientname() << "#"
							       << Pat.getpatientAge() << "#" << Pat.getgender() << "#"
							       << Pat.getcontact() << "#" << Pat.getbalance() << "\n";
							AddPat.close();
							delete[] thePatients;
							loadPatientList(thePatients, totalPatients);
							setColor(10);
							cout << "\nPatient added successfully!\n";
							setColor(7);
							break;
						}
						case 2: {
							updatePatient(thePatients, totalPatients);
							break;
						}
						case 3: {
							deletePatient(thePatients, totalPatients);
							delete[] thePatients;
							loadPatientList(thePatients, totalPatients);
							delete[] myTreatments;
							loadTreatmentFile(myTreatments, totalTreatments);
							break;
						}
						case 4: {
							viewPatients(thePatients, totalPatients);
							break;
						}
					}
				} while (choice != 5);
				break;
			}
			case 2: {
				Doctor Docs;
				int Docnum;
				int choice;
				do {
					cout << "\n=========================================\n";
					cout << "             Doctor Management           \n";
					cout << "=========================================\n";
					cout << "1. Add Doctor\n";
					cout << "2. Update Doctor\n";
					cout << "3. Delete Doctor\n";
					cout << "4. View Doctors\n";
					cout << "5. Back to Main Menu\n";
					cout << "Enter your choice: ";
					cin >> choice;
					switch (choice) {
						case 1: {
							addDoctor(Docs);
							ofstream AddDocs("doctors.txt", ios::app);
							AddDocs << Docs.getdoc_id() << "#" << Docs.getname() << "#" << Docs.getspecialty() << "#" << Docs.getexperience() << endl;
							AddDocs.close();
							delete[] myDoctors;
							loadDoctorList(myDoctors, totalDoctors);
							setColor(10);
							cout << "\nDoctor added successfully!\n";
							setColor(7);
							break;
						}
						case 2: {
							updateDoctor(myDoctors, totalDoctors);
							break;
						}
						case 3: {
							deleteDoctor(myDoctors, totalDoctors);
							delete[] myDoctors;
							loadDoctorList(myDoctors, totalDoctors);
							delete[] myTreatments;
							loadTreatmentFile(myTreatments, totalTreatments);
							break;
						}
						case 4: {
							viewDoctors(myDoctors, totalDoctors);
							break;
						}
					}
				} while (choice != 5);
				break;
			}
			case 3: {
				Appointment myAppointment;
				int AppointmentCount;
				int choice;
				do {
					cout << "\n=========================================\n";
					cout << "           Appointments Management       \n";
					cout << "=========================================\n";
					cout << "1. Schedule Appointments\n";
					cout << "2. View Appointments\n";
					cout << "3. Cancel Appointment\n";
					cout << "4. Back to Main Menu\n";
					cout << "Enter your choice: ";
					cin >> choice;
					switch (choice) {
						case 1: {
							scheduleAppointment(thePatients, totalPatients, myDoctors, totalDoctors);
							delete[] thePatients;
							loadPatientList(thePatients, totalPatients);
							delete[] myAppointments;
							loadAppointmentFile(myAppointments, totalAppointments);
							break;
						}
						case 2: {
							viewAppointments(myAppointments, totalAppointments);
							break;
						}
						case 3: {
							cancelAppointment(myAppointments, totalAppointments);
							delete[] myAppointments;
							loadAppointmentFile(myAppointments, totalAppointments);
							break;
						}
					}
				} while (choice != 4);
				break;
			}
			case 4: {
				int choice;
				Treatment T;
				do {
					cout << "\n=========================================\n";
					cout << "          Treatments and billings        \n";
					cout << "=========================================\n";
					cout << "1. Add treatment record\n";
					cout << "2. View Treatments\n";
					cout << "3. Update payment status\n";
					cout << "4. Generate bill\n";
					cout << "5. Exit\n";
					cout << "Enter your choice: ";
					cin >> choice;
					switch (choice) {
						case 1: {
							addTreatment(thePatients, totalPatients, T);
							if (T.getpatId() != 0) {
								ofstream AddTreatFile("treatments.txt", ios::app);
								AddTreatFile << T.getpatId() << "#"
								             << T.getdescription() << "#"
								             << T.getcost() << "#false\n";
								AddTreatFile.close();
								delete[] myTreatments;
								loadTreatmentFile(myTreatments, totalTreatments);
							}
							break;
						}
						case 2: {
							viewTreatments(myTreatments, totalTreatments);
							break;
						}
						case 3: {
							updatePayment(myTreatments, totalTreatments, thePatients, totalPatients);
							delete[] myTreatments;
							loadTreatmentFile(myTreatments, totalTreatments);
							delete[] thePatients;
							loadPatientList(thePatients, totalPatients);
							break;
						}
						case 4: {
							generateBill(myTreatments, totalTreatments, thePatients, totalPatients);
							break;
						}
					}
				} while (choice != 5);
				break;
			}
			case 5: {
				int reportChoice;
				do {
					cout << "\n=========================================\n";
					cout << "            Search & Reports             \n";
					cout << "=========================================\n";
					cout << "1. Search Doctors by Specialty\n";
					cout << "2. Sort Doctors by Experience\n";
					cout << "3. Search Patients by Doctor ID\n";
					cout << "4. View Treatments by Doctor ID\n";
					cout << "5. System Cleanup: Remove Duplicate Patients\n";
					cout << "6. Return to Main Menu\n";
					cout << "Enter your choice: ";
					cin >> reportChoice;

					switch (reportChoice) {
						case 1:
							searchDoctorBySpecialty(myDoctors, totalDoctors);
							break;
						case 2:
							sortDoctorsByExperience(myDoctors, totalDoctors);
							break;
						case 3:
							searchPatientsBydoc_ID(myAppointments, totalAppointments, thePatients, totalPatients);
							break;
						case 4:
							viewTreatmentsByDoctor(myAppointments, totalAppointments, myTreatments, totalTreatments);
							break;
						case 5:
							removeDuplicatePatients(thePatients, totalPatients);
							break;
						case 6:
							cout << "Returning to Main Menu...\n";
							break;
						default:
							setColor(12);
							cout << "Invalid choice. Please try again.\n";
							setColor(7);
					}
				} while (reportChoice != 6);
				break;
			}
			case 6:
				isRunning = false;
				break;
			default:
				cout << "Invalid choice. Try again.\n";
				break;
		}
	}
	delete[] thePatients;
	delete[] myDoctors;
	delete[] myAppointments;
	delete[] myTreatments;
	displayExitScreen();
	return 0;
}

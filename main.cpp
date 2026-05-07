#include <iostream>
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
        // Getters and setters go here
};

class Doctor {
    private:
        int doc_id;
        string name;
        string specialty;
        int experience;
    public:
        // Getters and setters go here
        void setdoc_id (int doctorId){
        	doc_id = doctorId;
		}
		void setname (string doctorName){
			name = doctorName;
		}
		void setspecialty (string DocSpec){
			specialty = DocSpec;
		}
		void setexperience (int DocExp){
			experience = DocExp;
		}
        int getdoc_id(){
        	return doc_id;
		}
		string getname(){
			return name;
		}
		string getspecialty(){
			return specialty;
		}
		int getexperience(){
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
        // Getters and setters go here
};

class Treatment {
    private:
        int patientId;
        string description;
        double cost;
        bool paid;
    public:
        // Getters and setters go here
};

// ==========================================
// FUNCTION PROTOTYPES (The Blueprint)
// ==========================================

// --- Phase 1: Architect Tools ---
void cleanFile();
bool isValidRecord();

// --- Phase 2: Core Data Operations ---
void addPatient();
void updatePatient();
void deletePatient();
void viewPatients();

void addDoctor(Doctor &D){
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

void updateDoctor();
void deleteDoctor();
void viewDoctors();	

// --- Phase 3: Intersections ---
void scheduleAppointment();
void viewAppointments();
void cancelAppointment();
void addTreatment();
void viewTreatments();
void updatePayment();
void generateBill();

// --- Phase 4: Search & Polish ---
void searchPatientsBydoc_ID();
void searchDoctorBySpecialty();
void viewTreatmentsByDoctor();
void sortDoctorsByExperience();
void removeDuplicatePatients();

// ==========================================
// MAIN FUNCTION (The App Loop)
// ==========================================

int main() {
    // 1. Run the Architect's Engine first (Requirement)
    // cleanFile(); 
    
    // 2. Dynamic Memory Allocation logic will go here
    
    // 3. Login System
    // ...

    // 4. Main Menu Loop
    bool isRunning = true;
    while (isRunning) {
        system("cls");
        
        cout << "=========================================\n";
        cout << "       HOSPITAL MANAGEMENT SYSTEM        \n";
        cout << "=========================================\n";
        cout << "1. Patient Management\n";
        cout << "2. Doctor Management\n";
        cout << "3. Appointments\n";
        cout << "4. Treatments & Billing\n";
        cout << "5. Search / Reports\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        
        int choice;
        cin >> choice;
        
        switch(choice) {
            case 1:{
            	// Call Patient Menu
				break;
			}
            case 2:{
            	ifstream InDocFile("doctors.txt");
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
            			case 1:{
            				addDoctor(Docs);
            				ofstream AddDocs("doctors.txt", ios::app);
							AddDocs << Docs.getdoc_id() << "#" << Docs.getname() << "#" << Docs.getspecialty() << "#" << Docs.getexperience() << endl;	 
							break;
						}
						case 2:{
							// call update doctor function;
							break;
						}
						case 3:{
							// call Delete doctor function;
							break;
						}
						case 4:{
							// call view doctor function;
							break;
						}
					}
				} while (choice != 5);
				break;
			}
            case 3:{
            	// Call Apointment Menu
				break;
			}
			case 4:{
				//  Call Treatments & Billing Menu
				break;
			}
			case 5:{
				// Call Search /  Reports Menu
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

    // 5. Memory Cleanup (delete[]) will go here before exit
    
    return 0;
}

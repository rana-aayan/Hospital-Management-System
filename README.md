# Hospital Management System (C++)

A console-based **Hospital Management System** built in C++ using Object-Oriented Programming (OOP) and `#`-delimited flat-file persistence (`Programming for Engineers` final project). It manages hospital operations across patients, doctors, appointments, treatments, billing, and invoice generation through a color-coded Windows terminal interface.

---

## Key Features

### Authentication & Terminal UI
- **Secure System Login (`systemLogin`)**: Masked password input (`*` via `_getch()`), up to 3 login attempts, and an interactive lockout menu (`Try Again` / `Exit System`).
  - Default credentials: Username `admin`, Password `admin123`.
- **Arrow-Key Navigation (`getMainMenuChoice`)**: Interactive main menu controlled with `UP`/`DOWN` arrow keys and `ENTER`, styled with Windows console colors (`SetConsoleTextAttribute`).

### Patient Management (`Patient`)
- **Add, Update, Delete & View Patients**: Full CRUD support with formatted tabular output.
- **Input Validation**: Enforces non-blank names, normalizes gender (`Male`/`Female` via `validateGender`), and validates 10–13 digit contact numbers (`isValidPhoneNumber`).
- **Wallet Balance Tracking**: Tracks each patient's balance for appointment consultation fees and treatment payments.

### Doctor Management (`Doctor`)
- **Add, Update, Delete & View Doctors**: Manage doctor IDs, names, medical specialties, and years of experience.

### Appointments (`Appointment`)
- **Schedule Appointments (`scheduleAppointment`)**: Verifies both Patient ID and Doctor ID, checks patient wallet balance against the consultation fee, deducts the fee, and records the appointment date and time.
- **View & Cancel (`viewAppointments`, `cancelAppointment`)**: Filter appointments by Patient ID, Doctor ID, or view all scheduled records; cancel appointments by Patient ID or Doctor ID.

### Treatments, Billing & Invoice Generation (`Treatment`)
- **Record & View Treatments (`addTreatment`, `viewTreatments`)**: Assign treatment descriptions, costs, and payment status (`Paid` / `Unpaid`) to existing patients; view records per patient or system-wide.
- **Payment Processing (`updatePayment`)**: Lists unpaid treatments and settles payments by deducting the treatment cost from the patient's wallet balance, syncing updates to both `patients.txt` and `treatments.txt`.
- **Invoice Generation (`generateBill`)**: Prints an itemized console invoice showing patient details, all treatments, total billed amount, total outstanding due, and remaining wallet balance, and saves a digital copy (`Invoice_<PatientID>.txt`).

### Search, Reports & Data Maintenance
- **Search Doctors by Specialty** (`searchDoctorBySpecialty`)
- **Sort Doctors by Experience** (`sortDoctorsByExperience`, descending order)
- **Search Patients by Doctor ID** (`searchPatientsBydoc_ID`)
- **View Treatments by Doctor ID** (`viewTreatmentsByDoctor`)
- **Duplicate Cleanup & Startup Sanitization**: `cleanFile()` validates patient records and normalizes 24-hour appointment times to 12-hour format on startup; `removeDuplicatePatients()` removes duplicate Patient IDs.

---

## OOP Design & File-Handling Architecture

### Core Classes (`main.cpp`)
All domain entities use private member variables with constructors, setters, and getters:

| Class | Key Attributes |
| --- | --- |
| `Patient` | `patientId`, `name`, `age`, `gender`, `contact`, `balance` |
| `Doctor` | `doc_id`, `name`, `specialty`, `experience` |
| `Appointment` | `patientId`, `doctorId`, `date[11]`, `time[10]` |
| `Treatment` | `patientId`, `description`, `cost`, `paid` |

### Dynamic Memory & Persistence
- On startup (after `cleanFile()` and login), records are loaded from disk into dynamically allocated arrays (`Patient*`, `Doctor*`, `Appointment*`, `Treatment*`), reloaded whenever records are added or modified, and freed with `delete[]` on exit (`displayExitScreen()`).
- Records are serialized using `#` as the field delimiter and parsed with `std::ifstream`, `std::ofstream`, and `std::stringstream` (`getline(ss, field, '#')`).
- Startup cleanup functions (`cleanPatientFile`, `cleanAppointmentFile`) rewrite records through temporary files (`temp_patients.txt`, `temp_appointments.txt`) before replacing the originals via `remove()` and `rename()`.

### Data Files

| File | Format / Purpose |
| --- | --- |
| `patients.txt` | `PatientID#Name#Age#Gender#Contact#Balance` |
| `doctors.txt` | `DoctorID#Name#Specialty#Experience` |
| `appointments.txt` | `PatientID#DoctorID#Date#Time` |
| `treatments.txt` | `PatientID#Description#Cost#true\|false` |
| `bills.txt` | Supplementary billing reference (`ID#Amount#Paid\|Unpaid`) |
| `Invoice_<PatientID>.txt` | Runtime-generated invoice output (ignored by Git) |

---

## Compile & Run Instructions

### Prerequisites
- **OS**: Windows (source uses `<windows.h>` and `<conio.h>` for console colors, `Sleep()`, `system("cls")`, and `_getch()`).
- **Compiler**: `g++` (e.g., MinGW / MSYS2 GCC on Windows).

### Build
From the project root directory:
```bash
g++ main.cpp -o hospital
```

### Run
Run the compiled executable from the project root directory (so it can read and update the `.txt` data files in the working directory):
```bash
./hospital
```
*(Or `.\hospital.exe` in PowerShell / `hospital.exe` in Command Prompt.)*

Log in with the default credentials:
- **Username**: `admin`
- **Password**: `admin123`

---

## License
This project is licensed under the [MIT License](LICENSE).

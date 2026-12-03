#include <iostream>
#include <string>
using namespace std;

const int MAX_APPOINTMENTS = 20;
const int MAX_DOCTORS = 20;
const int MAX_BOOKINGS = 50;
const int MAX_EMERGENCY = 50;

class Appointment {
private:
    string day;
    string date;
    string time;
    bool isBookedFlag;

public:
    Appointment() {
        day = "";
        date = "";
        time = "";
        isBookedFlag = false;
    }

    Appointment(string d, string dt, string t, bool booked = false) {
        day = d;
        date = dt;
        time = t;
        isBookedFlag = booked;
    }

    string getDay() {
        return day;
    }

    string getDate() {
        return date;
    }

    string getDayAndDate() {
        return day + " (" + date + ")";
    }

    string getTime() {
        return time;
    }

    bool isBookedNow() {
        return isBookedFlag;
    }

    bool isFree() {
        return !isBookedFlag;
    }

    void markAsBooked() {
        isBookedFlag = true;
    }

    void printTimeRow(int itemNumber) {
        string statusText = "Available";
        if (isBookedFlag == true) {
            statusText = "Booked";
        }
        cout << "  " << itemNumber << ". " << time
             << " [" << statusText << "]\n";
    }
};

class Doctor {
private:
    string doctorName;
    string departmentName;
    double examPrice;
    Appointment appointments[MAX_APPOINTMENTS];
    int appointmentsCount;

    int collectUniqueDays(string uniqueDays[]) {
        int uniqueCount = 0;

        for (int i = 0; i < appointmentsCount; i++) {
            string currentDay = appointments[i].getDayAndDate();
            bool alreadyExists = false;

            for (int j = 0; j < uniqueCount; j++) {
                if (uniqueDays[j] == currentDay) {
                    alreadyExists = true;
                    break;
                }
            }

            if (!alreadyExists) {
                uniqueDays[uniqueCount] = currentDay;
                uniqueCount = uniqueCount + 1;
            }
        }

        return uniqueCount;
    }

public:
    Doctor() {
        doctorName = "";
        departmentName = "";
        examPrice = 0.0;
        appointmentsCount = 0;
    }

    Doctor(string name, string dept, double price = 0.0) {
        doctorName = name;
        departmentName = dept;
        examPrice = price;
        appointmentsCount = 0;
    }

    string getName() {
        return doctorName;
    }

    string getDepartment() {
        return departmentName;
    }

    double getExamPrice() {
        return examPrice;
    }

    int getAppointmentsCount() {
        return appointmentsCount;
    }

    int getAvailableSlotsCount() {
        int freeCount = 0;
        for (int i = 0; i < appointmentsCount; i++) {
            if (appointments[i].isFree()) {
                freeCount = freeCount + 1;
            }
        }
        return freeCount;
    }

    bool addAppointment(string day, string date, string time, bool booked = false) {
        if (appointmentsCount >= MAX_APPOINTMENTS) {
            return false;
        }
        appointments[appointmentsCount] = Appointment(day, date, time, booked);
        appointmentsCount = appointmentsCount + 1;
        return true;
    }

    Appointment& getAppointmentAt(int index) {
        return appointments[index];
    }

    void printSummaryRow(int indexNumber) {
        cout << indexNumber << ". Dr. " << doctorName
             << " (" << departmentName << ")"
             << " - Exam Price: " << examPrice << " EGP"
             << " - Available Slots: " << getAvailableSlotsCount()
             << " / All Slots: " << appointmentsCount << "\n";
    }

    void printUniqueDays() {
        string uniqueDays[MAX_APPOINTMENTS];
        int uniqueCount = collectUniqueDays(uniqueDays);

        for (int i = 0; i < uniqueCount; i++) {
            cout << "  " << (i + 1) << ". " << uniqueDays[i] << "\n";
        }
    }

    int getUniqueDaysCount() {
        string uniqueDays[MAX_APPOINTMENTS];
        return collectUniqueDays(uniqueDays);
    }

    string getDayByChoice(int choiceNumber) {
        string uniqueDays[MAX_APPOINTMENTS];
        int uniqueCount = collectUniqueDays(uniqueDays);

        if (choiceNumber < 1 || choiceNumber > uniqueCount) {
            return "";
        }

        return uniqueDays[choiceNumber - 1];
    }

    int printSlotsForDay(string targetDay) {
        int shownNumber = 0;
        for (int i = 0; i < appointmentsCount; i++) {
            if (appointments[i].getDayAndDate() == targetDay) {
                shownNumber = shownNumber + 1;
                appointments[i].printTimeRow(shownNumber);
            }
        }
        return shownNumber;
    }

    int findSlotIndexForDay(string targetDay, int choiceNumber) {
        int matchCounter = 0;
        for (int i = 0; i < appointmentsCount; i++) {
            if (appointments[i].getDayAndDate() == targetDay) {
                matchCounter = matchCounter + 1;
                if (matchCounter == choiceNumber) {
                    return i;
                }
            }
        }
        return -1;
    }
};

class Booking {
private:
    string patientName;
    string patientPhone;
    string doctorName;
    string departmentName;
    double examPrice;
    string day;
    string date;
    string time;

public:
    Booking() {
        patientName = "";
        patientPhone = "";
        doctorName = "";
        departmentName = "";
        examPrice = 0.0;
        day = "";
        date = "";
        time = "";
    }

    Booking(string pName, string pPhone, string dName, string dept, double price, string d, string dt, string t) {
        patientName = pName;
        patientPhone = pPhone;
        doctorName = dName;
        departmentName = dept;
        examPrice = price;
        day = d;
        date = dt;
        time = t;
    }

    void printBookingRow(int indexNumber) {
        cout << indexNumber << ". Patient: " << patientName
             << " | Phone: " << patientPhone
             << " | Dr. " << doctorName << " (" << departmentName << ")"
             << " | Exam Price: " << examPrice << " EGP"
             << " | " << day << " (" << date << ") at " << time << "\n";
    }
};

class EmergencyQueue {
private:
    string patientNames[MAX_EMERGENCY];
    string caseDescriptions[MAX_EMERGENCY];
    int frontIndex;
    int rearIndex;
    int count;

public:
    EmergencyQueue() {
        frontIndex = 0;
        rearIndex = -1;
        count = 0;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count >= MAX_EMERGENCY;
    }

    bool push(string patientName, string caseDesc) {
        if (isFull()) {
            return false;
        }
        rearIndex = (rearIndex + 1) % MAX_EMERGENCY;
        patientNames[rearIndex] = patientName;
        caseDescriptions[rearIndex] = caseDesc;
        count = count + 1;
        return true;
    }

    bool pop(string& servedPatient, string& servedCase) {
        if (isEmpty()) {
            return false;
        }
        servedPatient = patientNames[frontIndex];
        servedCase = caseDescriptions[frontIndex];
        frontIndex = (frontIndex + 1) % MAX_EMERGENCY;
        count = count - 1;
        return true;
    }

    void printQueue() {
        cout << "\n--- Emergency Queue (FIFO) ---\n";
        if (isEmpty()) {
            cout << "No emergency cases waiting.\n";
            return;
        }
        for (int i = 0; i < count; i++) {
            int idx = (frontIndex + i) % MAX_EMERGENCY;
            cout << (i + 1) << ". Patient: " << patientNames[idx]
                 << " | Case: " << caseDescriptions[idx] << "\n";
        }
    }
};

class HospitalSystem {
private:
    string hospitalName;
    Doctor doctors[MAX_DOCTORS];
    int doctorsCount;
    Booking bookings[MAX_BOOKINGS];
    int bookingsCount;
    EmergencyQueue emergencyQueue;

public:
    HospitalSystem() {
        hospitalName = "City General Hospital";
        doctorsCount = 0;
        bookingsCount = 0;
    }

    HospitalSystem(string name) {
        hospitalName = name;
        doctorsCount = 0;
        bookingsCount = 0;
    }

    bool addDoctor(Doctor doc) {
        if (doctorsCount >= MAX_DOCTORS) {
            return false;
        }
        doctors[doctorsCount] = doc;
        doctorsCount = doctorsCount + 1;
        return true;
    }

    bool addBooking(Booking b) {
        if (bookingsCount >= MAX_BOOKINGS) {
            return false;
        }
        bookings[bookingsCount] = b;
        bookingsCount = bookingsCount + 1;
        return true;
    }

    void seedSampleData() {
        Doctor d1("Tariq Mansour", "Cardiology", 350.0);
        d1.addAppointment("Sunday", "2026-11-29", "10:00 AM", false);
        d1.addAppointment("Sunday", "2026-11-29", "11:00 AM", false);
        d1.addAppointment("Monday", "2026-11-30", "01:00 PM", false);

        Doctor d2("Salma Hassan", "Orthopedics", 250.0);
        d2.addAppointment("Sunday", "2026-11-29", "12:00 PM", false);
        d2.addAppointment("Tuesday", "2026-12-01", "02:00 PM", false);

        Doctor d3("Karim Adel", "Dermatology", 300.0);
        d3.addAppointment("Monday", "2026-11-30", "09:30 AM", false);
        d3.addAppointment("Tuesday", "2026-12-01", "11:30 AM", false);

        addDoctor(d1);
        addDoctor(d2);
        addDoctor(d3);

        emergencyQueue.push("Omar Khaled", "Chest pain");
        emergencyQueue.push("Mona Samir", "High fever");
    }

    void showDoctorsList() {
        cout << "\n--- Doctors List ---\n";
        if (doctorsCount == 0) {
            cout << "No doctors registered.\n";
            return;
        }
        for (int i = 0; i < doctorsCount; i++) {
            doctors[i].printSummaryRow(i + 1);
        }
    }

    void bookAppointmentFlow() {
        if (doctorsCount == 0) {
            cout << "\nNo doctors available for booking.\n";
            return;
        }

        showDoctorsList();
        int docChoice;
        cout << "Select doctor number (0 to cancel): ";
        cin >> docChoice;

        if (docChoice == 0) {
            return;
        }
        if (docChoice < 1 || docChoice > doctorsCount) {
            cout << "Invalid doctor selection.\n";
            return;
        }

        Doctor& selectedDoc = doctors[docChoice - 1];
        int uniqueDaysCount = selectedDoc.getUniqueDaysCount();

        if (uniqueDaysCount == 0) {
            cout << "No days registered for Dr. " << selectedDoc.getName() << ".\n";
            return;
        }

        cout << "\nDays for Dr. " << selectedDoc.getName() << ":\n";
        selectedDoc.printUniqueDays();

        int dayChoice;
        cout << "Select day number (0 to cancel): ";
        cin >> dayChoice;

        if (dayChoice == 0) {
            return;
        }
        if (dayChoice < 1 || dayChoice > uniqueDaysCount) {
            cout << "Invalid day selection.\n";
            return;
        }

        string selectedDay = selectedDoc.getDayByChoice(dayChoice);
        int slotIndex = -1;

        while (true) {
            cout << "\nSlots for Dr. " << selectedDoc.getName() << " on " << selectedDay << ":\n";
            int shownSlots = selectedDoc.printSlotsForDay(selectedDay);

            if (shownSlots == 0) {
                cout << "No slots on this day.\n";
                return;
            }

            int slotChoice;
            cout << "Select slot number (0 to cancel): ";
            cin >> slotChoice;

            if (slotChoice == 0) {
                return;
            }
            if (slotChoice < 1 || slotChoice > shownSlots) {
                cout << "Invalid slot selection. Try again.\n";
                continue;
            }

            slotIndex = selectedDoc.findSlotIndexForDay(selectedDay, slotChoice);
            if (slotIndex == -1) {
                cout << "Unable to select slot.\n";
                return;
            }

            if (selectedDoc.getAppointmentAt(slotIndex).isBookedNow()) {
                cout << "\nThis slot is already booked! Please choose another slot for Dr. "
                     << selectedDoc.getName() << ":\n";
                continue;
            }

            break;
        }

        Appointment& targetAppt = selectedDoc.getAppointmentAt(slotIndex);

        cin.ignore();
        string pName, pPhone;
        cout << "Enter patient full name: ";
        getline(cin, pName);
        cout << "Enter patient phone: ";
        getline(cin, pPhone);

        targetAppt.markAsBooked();

        Booking newBooking(
            pName,
            pPhone,
            selectedDoc.getName(),
            selectedDoc.getDepartment(),
            selectedDoc.getExamPrice(),
            targetAppt.getDay(),
            targetAppt.getDate(),
            targetAppt.getTime()
        );

        if (addBooking(newBooking)) {
            cout << "\nAppointment booked successfully! Exam Price: " << selectedDoc.getExamPrice() << " EGP\n";
        } else {
            cout << "\nBookings list is full.\n";
        }
    }

    void showBookingsList() {
        cout << "\n--- Bookings List ---\n";
        if (bookingsCount == 0) {
            cout << "No bookings yet.\n";
            return;
        }
        for (int i = 0; i < bookingsCount; i++) {
            bookings[i].printBookingRow(i + 1);
        }
    }

    void emergencyMenu() {
        int emChoice;
        do {
            cout << "\n--- Emergency Section ---\n";
            cout << "1. Push Emergency Case\n";
            cout << "2. Serve Next Case (Pop)\n";
            cout << "3. Show Waiting Queue\n";
            cout << "0. Back to Main Menu\n";
            cout << "Enter choice: ";
            cin >> emChoice;

            if (emChoice == 1) {
                cin.ignore();
                string pName, caseDesc;
                cout << "Enter patient name: ";
                getline(cin, pName);
                cout << "Enter emergency case: ";
                getline(cin, caseDesc);

                if (emergencyQueue.push(pName, caseDesc)) {
                    cout << "Emergency case added to queue.\n";
                } else {
                    cout << "Emergency queue is full.\n";
                }
            } else if (emChoice == 2) {
                string servedPatient, servedCase;
                if (emergencyQueue.pop(servedPatient, servedCase)) {
                    cout << "Serving patient: " << servedPatient
                         << " (" << servedCase << ")\n";
                } else {
                    cout << "No emergency cases waiting.\n";
                }
            } else if (emChoice == 3) {
                emergencyQueue.printQueue();
            } else if (emChoice != 0) {
                cout << "Invalid choice. Try again.\n";
            }
        } while (emChoice != 0);
    }

    void run() {
        int choice;
        do {
            cout << "\n==============================\n";
            cout << "  " << hospitalName << "\n";
            cout << "==============================\n";
            cout << "1. Show Doctors\n";
            cout << "2. Book Appointment\n";
            cout << "3. Show Bookings\n";
            cout << "4. Emergency Queue\n";
            cout << "0. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            if (choice == 1) {
                showDoctorsList();
            } else if (choice == 2) {
                bookAppointmentFlow();
            } else if (choice == 3) {
                showBookingsList();
            } else if (choice == 4) {
                emergencyMenu();
            } else if (choice == 0) {
                cout << "Exiting system. Goodbye!\n";
            } else {
                cout << "Invalid choice. Try again.\n";
            }
        } while (choice != 0);
    }
};

int main() {
    HospitalSystem system("Sohag Care Hospital");
    system.seedSampleData();
    system.run();
    return 0;
}

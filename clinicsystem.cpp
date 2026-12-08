#include <iostream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <algorithm>
#include <fstream>
#include <regex>

using namespace std;

struct Patient {
    string name;
    int age;
    string gender;
    string contact;
    string healthRecord;
    string smokingStatus;
    string allergies;
    string reasonForVisit;
    string appointmentDate;
    bool hasPaid = false; // Tracks payment status
    string paymentMethod; // Tracks payment method (cash/online)
};

// Global Variable
bool appointmentBooked = false; // Tracks whether an appointment is booked
unordered_map<string, Patient> patientDatabase;

// Function Prototypes
void displayAppointmentMenu();
bool isValidCardNumber(const string& cardNumber);
bool isValidCVC(const string& cvc);
bool isValidExpirationDate(const string& expirationDate);
void viewPayment(const string& patientName);
void processPayment(const string& patientName);
void bookAppointment(const string& patientName);
void rescheduleAppointment(const string& patientName);
void cancelAppointment(const string& patientName);
void manageAppointments(const string& patientName);
void managePaymentMenu(const string& patientName);
void updateHealthRecord(const string& patientName);
void saveHealthRecordToFile(const string& patientName);
void patientSide(string patientName);
void adminSide();

// Function for the patient side
void patientSide(string patientName); 

// Function to check if a string is a valid number
bool isValidNumber(const string& str) {
    for (char const &c : str) {
        if (isdigit(c) == 0) return false; // Return false if any character is not a digit
    }
    return true; // Return true if all characters are digits
}

// Function to check if the contact details are valid
bool isValidContact(const string& contact) {
    // Check if the contact is not empty and contains valid characters
    if (contact.empty()) return false; // Contact cannot be empty

    for (char const &c : contact) {
        // Allow digits, spaces, and common symbols like +, (, ), and .
        if (!isdigit(c) && c != ' ' && c != '+'  && c != '(' && c != ')' && c != '.') {
            return false; // Invalid character found
        }
    }
    return true; // Valid contact
}

// Function to display available appointment slots
void displayAvailableSlots() {
    cout << "Available appointment slots:\n";
    cout << "1. 2025-02-21 10:00 AM\n";
    cout << "2. 2025-02-21 01:30 PM\n";
    cout << "3. 2025-02-22 8:30 AM\n";
    cout << "4. 2025-02-22 3:00 PM\n";
}

// Add a new patient profile
void addPatientProfile(string patientName) {
    Patient newPatient;
    newPatient.name = patientName;

    string ageInput;
    while (true) {
        cout << "Enter your age: ";
        getline(cin, ageInput); // Read the input as a string

        // Check if the input is a valid number
        if (isValidNumber(ageInput)) {
            newPatient.age = stoi(ageInput); // Convert the valid string to an integer
            if (newPatient.age < 0) {
                cout << "Invalid input. Age cannot be negative. Please enter a valid age.\n";
            } else {
                break; // Exit the loop if the input is valid
            }
        } else {
            cout << "Invalid input. Please enter a valid age (numbers only).\n";
        }
    }

    cout << "Enter your gender: ";
    getline(cin, newPatient.gender); 

    string contactInput;
    while (true) {
        cout << "Enter your contact details: ";
        getline(cin, contactInput); // Read the input as a string

        // Check if the contact details are valid
        if (isValidContact(contactInput)) {
            newPatient.contact = contactInput; // Assign valid contact details
            break; // Exit the loop if the input is valid
        } else {
            cout << "Invalid input. Please enter valid contact details (numbers, spaces, and symbols like +, (, ), .).\n";
        }
    }

    cout << "\n--- Key in your details for your health record ---" << endl;

    cout << "Are you under medication: ";
    getline(cin, newPatient.healthRecord); 

    cout << "Are you a smoker: ";
    getline(cin, newPatient.smokingStatus); 

    cout << "Do you have any allergies? State the allergy if you have: ";
    getline(cin, newPatient.allergies);

    cout << "Reason for visit: ";
    getline(cin, newPatient.reasonForVisit); 

    patientDatabase[patientName] = newPatient;

    cout << "Profile created successfully!\n" << endl;
    
    patientSide(patientName); 
}

// Function to display patient menu
void displayPatientMenu() {
    cout << "\n--- Patient Menu ---\n";
    cout << "1. Profile\n";
    cout << "2. Health Record\n";
    cout << "3. Appointment\n";
    cout << "4. Exit\n";
    cout << "Please select an option: ";
}

// Function to display appointment management menu
void displayAppointmentMenu(){
    cout << "\n--- Appointment Management Menu ---\n";
    cout << "1. Book Appointment\n";
    cout << "2. Reschedule Appointment\n";
    cout << "3. Cancel Appointment\n";
    cout << "4. Manage Payments\n"; // New Payment Menu Option
    cout << "5. Return to Main Menu\n";
    cout << "Please select an option: ";
}

// Function to validate card number
bool isValidCardNumber(const string& cardNumber) {
    return regex_match(cardNumber, regex("^[0-9]{16}$"));
}

// Function to validate CVC
bool isValidCVC(const string& cvc) {
    return regex_match(cvc, regex("^[0-9]{3}$"));
}

// Function to validate expiration date
bool isValidExpirationDate(const string& expirationDate) {
    return regex_match(expirationDate, regex("^(0[1-9]|1[0-2])/[0-9]{2}$"));
}

// Function to view payment receipt
void viewPayment(const string& patientName) {
    ifstream receiptFile("receipt.txt");
    if (receiptFile.is_open()) {
        string line;
        cout << "Receipt Information:\n";
        while (getline(receiptFile, line)) {
            cout << line << endl;
        }
        receiptFile.close();
    } else {
        cout << "No payment has been made." << endl;
    }
}

// Function to process online payment
void processPayment(const string& patientName) {
    const double appointmentPrice = 40.00; // Set appointment price
    string cardHolderName, cardNumber, expirationDate, cvc;

    cout << "Enter Card Holder Name: ";
    cin.ignore();
    getline(cin, cardHolderName);

    cout << "Enter Card Number (16 digits): ";
    cin >> cardNumber;
    while (!isValidCardNumber(cardNumber)) {
        cout << "Invalid Card Number. Please enter a valid 16-digit card number: ";
        cin >> cardNumber;
    }

    cout << "Enter Expiration Date (MM/YY): ";
    cin >> expirationDate;
    while (!isValidExpirationDate(expirationDate)) {
        cout << "Invalid Expiration Date. Please enter in MM/YY format: ";
        cin >> expirationDate;
    }

    cout << "Enter CVC (3 digits): ";
    cin >> cvc;
    while (!isValidCVC(cvc)) {
        cout << "Invalid CVC. Please enter a valid 3-digit CVC: ";
        cin >> cvc;
    }

    //generate credit card info text file (not accessable by user)
    ofstream cardInfoFile("credCardInfo.txt");
    if (cardInfoFile.is_open()) {
        cardInfoFile << "Card Holder Name: " << cardHolderName << endl;
        cardInfoFile << "Card Number: " << cardNumber << endl;
        cardInfoFile << "Expiration Date: " << expirationDate << endl;
        cardInfoFile << "CVC: " << cvc << endl;
        cardInfoFile.close();
    }

    // Generate receipt
    ofstream receiptFile("receipt.txt");
    if (receiptFile.is_open()) {
        receiptFile << "Appointment Price: RM" << appointmentPrice << endl;
        receiptFile << "Appointment Date & Time: " << patientDatabase[patientName].appointmentDate << endl;
        receiptFile << "Reason for Visit: " << patientDatabase[patientName].reasonForVisit << endl;
        receiptFile << "Payment Method: Online" << endl;
        receiptFile.close();
    }

    // Mark payment as completed
    patientDatabase[patientName].hasPaid = true;
    patientDatabase[patientName].paymentMethod = "Online";

    cout << "Payment of RM" << appointmentPrice << " processed successfully!\n";
}


// Function to book an appointment
void bookAppointment(const string& patientName) {
    cout << endl;
    cout << "Would you like to book an appointment? (yes/no): ";
    string bookChoice;
    cin >> bookChoice;

    transform(bookChoice.begin(), bookChoice.end(), bookChoice.begin(), ::tolower);

    if (bookChoice == "yes") {
        cout << endl;
        displayAvailableSlots(); // Show available slots

        cout << endl;
        int slotChoice;
        cout << "Select a slot (1-4): ";
        cin >> slotChoice;

        // Validate the slot choice
        if (slotChoice >= 1 && slotChoice <= 4) {
            string appointmentDate;
            switch (slotChoice) {
                case 1: appointmentDate = "2025-02-21 10:00 AM"; break;
                case 2: appointmentDate = "2025-02-21 01:30 PM"; break;
                case 3: appointmentDate = "2025-02-22 08:30 AM"; break;
                case 4: appointmentDate = "2025-02-22 03:00 PM"; break;
            }
            patientDatabase[patientName].appointmentDate = appointmentDate;
            cout << "Your appointment has been booked for " << appointmentDate << "!\n";
        } else {
            cout << "Invalid slot selection. Please try again.\n";
        }
    } else {
        cout << "\nReturning to the appointment management menu...\n";
    }
}

// Function to reschedule an appointment
void rescheduleAppointment(const string& patientName) {
    if (patientDatabase[patientName].appointmentDate.empty()) {
        cout << endl;
        cout << "You have no appointment to reschedule.\n";
        return;
    }

    cout << "Your current appointment is on " << patientDatabase[patientName].appointmentDate << ".\n";
    cout << endl;
    cout << "Would you like to reschedule? (yes/no): ";
    string rescheduleChoice;
    cin >> rescheduleChoice;

    transform(rescheduleChoice.begin(), rescheduleChoice.end(), rescheduleChoice.begin(), ::tolower);

    if (rescheduleChoice == "yes") {
        cout << endl;
        displayAvailableSlots(); // Show available slots

        cout << endl;
        int slotChoice;
        cout << "Select a new slot (1-4): ";
        cin >> slotChoice;

        // Validate the new slot choice
        if (slotChoice >= 1 && slotChoice <= 4) {
            string appointmentDate;
            switch (slotChoice) {
                case 1: appointmentDate = "2025-02-21 10:00 AM"; break;
                case 2: appointmentDate = "2025-02-21 01:30 PM"; break;
                case 3: appointmentDate = "2025-02-22 08:30 AM"; break;
                case 4: appointmentDate = "2025-02-22 03:00 PM"; break;
            }
            // Check if the new slot choice is the same as the current appointment date
            if (appointmentDate == patientDatabase[patientName].appointmentDate) {
                cout << "You have already booked this slot. Please choose a different slot.\n";
            } else {
                patientDatabase[patientName].appointmentDate = appointmentDate;
                cout << "Your appointment has been rescheduled to " << appointmentDate << "!\n";
            }
        } else {
            cout << "Invalid slot selection. Please try again.\n";
        }
    } else {
        cout << "No changes made to your appointment.\n";
    }
}

// Function to cancel an appointment
void cancelAppointment(const string& patientName) {
    if (patientDatabase[patientName].appointmentDate.empty()) {
        cout << endl;
        cout << "You have no appointment to cancel.\n";
        return;
    }

    cout << endl;
    cout << "Your current appointment is on " << patientDatabase[patientName].appointmentDate << ".\n";
    cout << "Are you sure you want to cancel this appointment? (yes/no): ";
    string cancelChoice;
    cin >> cancelChoice;

    transform(cancelChoice.begin(), cancelChoice.end(), cancelChoice.begin(), ::tolower);

    if (cancelChoice == "yes") {
        //For refund
        if (patientDatabase[patientName].hasPaid) {
            cout << "Your payment of RM40.00 will be refunded when the appointment is cancelled.\n";
            patientDatabase[patientName].hasPaid = false;  // Reset payment status
            patientDatabase[patientName].paymentMethod.clear();  // Clear the payment method
        }

        patientDatabase[patientName].appointmentDate.clear(); // Clear the appointment date
        cout << "Your appointment has been canceled.\n";
    } else {
        cout << "No changes made to your appointment.\n";
    }
}

// Function to display appointment details
void displayAppointmentDetails(const string& patientName) {
    cout << "\n--- Appointment Details ---\n";
    cout << "Patient Name: " << patientName << endl;
    cout << "Date & Time: " << patientDatabase[patientName].appointmentDate << endl;
    cout << "Reason for Visit: " << patientDatabase[patientName].reasonForVisit << endl;
    cout << "Total Payment Made: RM" << (patientDatabase[patientName].hasPaid ? "40.00" : "0.00") << endl; // Show payment status
    cout << "-----------------------------\n";
}

// Function to manage appointments
void manageAppointments(const string& patientName) {
    while (true) {
        displayAppointmentMenu(); // Display the appointment management menu

        int choice;
        cin >> choice;

        switch (choice) {
            case 1: // Book Appointment
                bookAppointment(patientName);
                break;
            case 2: // Reschedule Appointment
                rescheduleAppointment(patientName);
                break;
            case 3: // Cancel Appointment
                cancelAppointment(patientName);
                break;
            case 4: // Payment Menu
                managePaymentMenu(patientName); // Call the new payment menu function
                break;
            case 5: // Return to Main Menu
                cout << endl;
                cout << "Returning to the main menu...\n";
                return; // Exit the manageAppointments function
            default:
                cout << "Invalid choice. Please select a valid option.\n";
        }
    }
}

// Function to manage payment menu
void managePaymentMenu(const string& patientName) {
    if (patientDatabase[patientName].appointmentDate.empty()) {
        cout << "You need to book an appointment before making a payment." << endl;
        return;
    }

    const double appointmentPrice = 40.00;
    int paymentMethod;

    // Check if payment has already been made
    if (patientDatabase[patientName].hasPaid) {
        cout << "Payment has already been made for this appointment. You cannot make another payment.\n";
        cout << "If you wish to cancel the appointment and get a refund, please go to the cancellation menu.\n";

        // Only show options to view receipt and exit
        while (true) {
            displayAppointmentDetails(patientName); // Display appointment details

            // Remove the appointment price display
            cout << "Select an option:\n";
            cout << "1. View Receipt\n";
            cout << "2. Exit Payment Menu\n";
            cout << "Enter your choice (1-2): ";
            cin >> paymentMethod;

            switch (paymentMethod) {
                case 1:
                    viewPayment(patientName);
                    break;

                case 2:
                    cout << "Exiting Payment Menu." << endl;
                    return;

                default:
                    cout << "Invalid choice. Please select 1-2." << endl;
            }
        }
    } else {
        // If payment has not been made, show all options
        while (true) {
            displayAppointmentDetails(patientName); // Display appointment details

            cout << "\nAppointment Price: RM" << appointmentPrice << endl; // Show price only if not paid
            cout << "Select Payment Method:\n";
            cout << "1. Cash\n";
            cout << "2. Online Payment\n";
            cout << "3. View Receipt\n";
            cout << "4. Exit Payment Menu\n";
            cout << "Enter your choice (1-4): ";
            cin >> paymentMethod;

            switch (paymentMethod) {
                case 1:
                    patientDatabase[patientName].hasPaid = true;
                    patientDatabase[patientName].paymentMethod = "Cash";
                    cout << "Payment will be collected during the appointment.\n";
                    // Generate receipt
                    {
                        ofstream receiptFile("receipt.txt");
                        if (receiptFile.is_open()) {
                            receiptFile << "Patient Name: " << patientName << endl; // Add Patient Name
                            receiptFile << "Total Payment Made: RM" << appointmentPrice << endl; // Add Total Payment
                            receiptFile << "Appointment Date & Time: " << patientDatabase[patientName].appointmentDate << endl;
                            receiptFile << "Reason for Visit: " << patientDatabase[patientName].reasonForVisit << endl;
                            receiptFile << "Payment Method: Cash" << endl;
                            receiptFile << "The Payment will be collected once you went to your appointment.";
                            receiptFile.close();
                        }
                    }
                    return;
                case 2:
                    processPayment(patientName);
                    return;

                case 3:
                    viewPayment(patientName);
                    break;

                case 4:
                    cout << "Exiting Payment Menu." << endl;
                    return;

                default:
                    cout << "Invalid choice. Please select 1-4." << endl;
            }
        }
    }
}

// Function to update health record
void updateHealthRecord(const string& patientName) {
    if (patientDatabase.find(patientName) != patientDatabase.end()) {
        cout << "Update your medication status: ";
        getline(cin, patientDatabase[patientName].healthRecord);

        cout << "Update your smoking status: ";
        getline(cin, patientDatabase[patientName].smokingStatus);

        cout << "Update your allergies (if any): ";
        getline(cin, patientDatabase[patientName].allergies);

        cout << "Update reason for visit: ";
        getline(cin, patientDatabase[patientName].reasonForVisit);

        cout << "Health record updated successfully.\n";
    } else {
        cout << "Health record not found. Please create a profile.\n";
    }
}

// Function to save health record to a text file
void saveHealthRecordToFile(const string& patientName) {
    if (patientDatabase.find(patientName) != patientDatabase.end()) {
        ofstream file(patientName + "_health_record.txt");

        if (file.is_open()) {
            file << "--- Health Record ---\n";
            file << "Medication Status: " << patientDatabase[patientName].healthRecord << "\n";
            file << "Smoking Status: " << patientDatabase[patientName].smokingStatus << "\n";
            file << "Allergies: " << patientDatabase[patientName].allergies << "\n";
            file << "Reason for Visit: " << patientDatabase[patientName].reasonForVisit << "\n";

            file.close();
            cout << "Health record saved to file successfully.\n";
        } else {
            cout << "Error saving health record to file.\n";
        }
    } else {
        cout << "Patient not found. Please create a profile.\n";
    }
}

// Function for the patient side
void patientSide(string patientName) {
    while (true) { // Loop to keep showing the menu until the patient decides to exit
        displayPatientMenu(); // Display the main menu

        int choice;
        cin >> choice;

        switch (choice) {
            case 1: { // View Profile
                if (patientDatabase.find(patientName) != patientDatabase.end()) {
                    cout << "\n--- Profile ---\n";
                    cout << "Name: " << patientDatabase[patientName].name << "\n";
                    cout << "Age: " << patientDatabase[patientName].age << "\n";
                    cout << "Gender: " << patientDatabase[patientName].gender << "\n";
                    cout << "Contact: " << patientDatabase[patientName].contact << "\n";
                } else {
                    cout << "Profile not found. Please create a profile.\n";
                }
                break;
            }

            case 2: { // View and update Health Record
                if (patientDatabase.find(patientName) != patientDatabase.end()) {
                    cout << "\n--- Health Record ---\n";
                    cout << "Medication Status: " << patientDatabase[patientName].healthRecord << "\n";
                    cout << "Smoking Status: " << patientDatabase[patientName].smokingStatus << "\n";
                    cout << "Allergies: " << patientDatabase[patientName].allergies << "\n";
                    cout << "Reason for Visit: " << patientDatabase[patientName].reasonForVisit << "\n";
                    
                    cout << "\nWould you like to update your health record? (yes/no): ";
                    string updateChoice;
                    cin >> updateChoice;
                    cin.ignore(); // Clear buffer after cin

                    transform(updateChoice.begin(), updateChoice.end(), updateChoice.begin(), ::tolower);

                    if (updateChoice == "yes") {
                        updateHealthRecord(patientName);
                    }

                    cout << "\nWould you like to download your health record? (yes/no): ";
                    string downloadChoice;
                    cin >> downloadChoice;
                    cin.ignore(); // Clear buffer after cin

                    transform(downloadChoice.begin(), downloadChoice.end(), downloadChoice.begin(), ::tolower);

                    if (downloadChoice == "yes") {
                        saveHealthRecordToFile(patientName);
                    }
                } else {
                    cout << "Health record not found. Please create a profile.\n";
                }
                break;
            }

            case 3: { // Manage Appointments
                manageAppointments(patientName); // Call the appointment management function
                break;
            }

            case 4: // Exit
                cout << "Exiting the system. Thank you, have a nice day!\n";
                return; // Exit the patientSide function

            default:
                cout << "Invalid choice. Please select a valid option.\n";
        }
    }
}

// Function for the admin side (staff)
void adminSide() {
    string adminInput;
    cout << "You are staff.\n";
}

int main() {
    string userInput;

    // Greet the user and ask if they are a patient or staff
    cout << "Hello! Welcome to ClinicHub.\n" << endl;
    cout << "Are you a staff member or a patient? (Enter 'Staff' or 'Patient'): ";
    cin >> userInput;

    // Normalize input to lowercase for case-insensitive comparison
    transform(userInput.begin(), userInput.end(), userInput.begin(), ::tolower);

    if (userInput == "patient") {
        string patientName;
        cout << "Enter your name: ";
        cin.ignore();  // To clear the input buffer
        getline(cin, patientName);

        if (patientDatabase.find(patientName) != patientDatabase.end()) {
            patientSide(patientName);
        } else {
            cout << "It seems you are not in our system. Let's create your profile.\n";
            addPatientProfile(patientName);
        }

    } else if (userInput == "staff") {
        adminSide();
    } else {
        cout << "Invalid input. Please try again. \n" << endl;
    }

    return 0;
}

#include "Appointment.h"
#include <iostream>
#include <string>
#include <limits>

using namespace std;

int main()
{
    hospitalBST hospital;
    int choice;
    string name, department;
    int priority;

    do
    {
        cout << "\n=== FCAI Hospital Appointment System ===" << endl;
        cout << "1. Schedule an appointment" << endl;
        cout << "2. Display all appointments" << endl;
        cout << "3. Search for appointments by priority" << endl;
        cout << "4. Cancel appointments by priority" << endl;
        cout << "5. Display more urgent than (priority <= input)" << endl;
        cout << "6. Display less urgent than (priority >= input)" << endl;
        cout << "7. Exit" << endl;
        cout << "Enter number of option: ";
        cin >> choice;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
        case 1:
            cout << "Enter patient name: ";
            getline(cin, name);
            cout << "Enter priority level: ";
            cin >> priority;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter department: ";
            getline(cin, department);
            hospital.scheduleAppointment(name, priority, department);
            break;

        case 2:
            cout << "\nAll Appointments:" << endl;
            hospital.displayAllAppointments();
            break;

        case 3:
            cout << "Enter the priority level: ";
            cin >> priority;
            cout << "\nAppointments found:" << endl;
            hospital.searchByPriority(priority);
            break;

        case 4:
            cout << "Enter the priority level: ";
            cin >> priority;
            hospital.cancelByPriority(priority);
            break;

        case 5:
            cout << "Display more urgent than: ";
            cin >> priority;
            hospital.displayMoreUrgentThan(priority);
            break;

        case 6:
            cout << "Display less urgent than: ";
            cin >> priority;
            hospital.displayLessUrgentThan(priority);
            break;

        case 7:
            cout << "Exiting system. Goodbye!" << endl;
            break;

        default:
            cout << "Invalid option! Please try again." << endl;
        }

    } while (choice != 7);

    return 0;
}
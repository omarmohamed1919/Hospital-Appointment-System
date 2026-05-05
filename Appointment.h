#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <iostream>
#include <string>
using namespace std;


struct appointmentType
{
    string patientName;
    int priority;        
    string department;
};


struct nodeType
{
    appointmentType info;
    nodeType* left;
    nodeType* right;
};

class hospitalBST
{
public:
    bool isEmpty();
    void scheduleAppointment(string name, int priority, string department);
    void displayAllAppointments();
    void searchByPriority(int priority);
    void cancelByPriority(int priority);
    void displayMoreUrgentThan(int priority);
    void displayLessUrgentThan(int priority);
    void clearTree();
    hospitalBST();
    ~hospitalBST();

private:
    nodeType* root;
    void clear(nodeType*& p);
    void inorder(nodeType* p);
    void searchByPriorityPriv(nodeType* p, int priority, bool& found);
    void deleteFromTree(nodeType*& p);
    void insert(nodeType*& p, appointmentType newAppointment);
    void displayMoreUrgentThanPriv(nodeType* p, int priority);
    void displayLessUrgentThanPriv(nodeType* p, int priority);
    int max(int x, int y);
};

#endif
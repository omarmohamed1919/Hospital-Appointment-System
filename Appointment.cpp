#include "Appointment.h"
#include <cassert>


hospitalBST::hospitalBST()
{
    root = NULL;
}


hospitalBST::~hospitalBST()
{
    clear(root);
}


bool hospitalBST::isEmpty()
{
    return (root == NULL);
}


void hospitalBST::clear(nodeType*& p)
{
    if (p != NULL)
    {
        clear(p->left);
        clear(p->right);
        delete p;
        p = NULL;
    }
}

void hospitalBST::clearTree()
{
    clear(root);
}


void hospitalBST::insert(nodeType*& p, appointmentType newAppointment)
{
    if (p == NULL)
    {
        p = new nodeType;
        assert(p != NULL);
        p->info = newAppointment;
        p->left = NULL;
        p->right = NULL;
    }
    else if (p->info.priority >= newAppointment.priority)  
    {
        insert(p->left, newAppointment);
    }
    else  
    {
        insert(p->right, newAppointment);
    }
}


void hospitalBST::scheduleAppointment(string name, int priority, string department)
{
    appointmentType newAppointment;
    newAppointment.patientName = name;
    newAppointment.priority = priority;
    newAppointment.department = department;

    insert(root, newAppointment);
    cout << "Appointment scheduled." << endl;
}


void hospitalBST::inorder(nodeType* p)
{
    if (p != NULL)
    {
        inorder(p->left);
        cout << "[" << p->info.patientName << ", "
            << p->info.priority << ", "
            << p->info.department << "]" << endl;
        inorder(p->right);
    }
}

void hospitalBST::displayAllAppointments()
{
    if (isEmpty())
    {
        cout << "No appointments scheduled." << endl;
        return;
    }
    inorder(root);
}


void hospitalBST::searchByPriorityPriv(nodeType* p, int priority, bool& found)
{
    if (p != NULL)
    {
        searchByPriorityPriv(p->left, priority, found);
        if (p->info.priority == priority)
        {
            cout << "[" << p->info.patientName << ", "
                << p->info.priority << ", "
                << p->info.department << "]" << endl;
            found = true;
        }
        searchByPriorityPriv(p->right, priority, found);
    }
}

void hospitalBST::searchByPriority(int priority)
{
    if (isEmpty())
    {
        cout << "No appointments scheduled." << endl;
        return;
    }

    bool found = false;
    searchByPriorityPriv(root, priority, found);

    if (!found)
    {
        cout << "No appointments found with priority level: " << priority << endl;
    }
}


void hospitalBST::deleteFromTree(nodeType*& p)
{
    nodeType* current;
    nodeType* trailCurrent;
    nodeType* temp;

    if (p->left == NULL && p->right == NULL)
    {
        delete p;
        p = NULL;
    }
    else if (p->left == NULL)
    {
        temp = p;
        p = p->right;
        delete temp;
    }
    else if (p->right == NULL)
    {
        temp = p;
        p = p->left;
        delete temp;
    }
    else
    {
        current = p->left;
        trailCurrent = NULL;

        while (current->right != NULL)
        {
            trailCurrent = current;
            current = current->right;
        }

        p->info = current->info;

        if (trailCurrent == NULL)
            p->left = current->left;
        else
            trailCurrent->right = current->left;

        delete current;
    }
}


void hospitalBST::cancelByPriority(int priority)
{
    if (isEmpty())
    {
        cout << "No appointments scheduled." << endl;
        return;
    }

   
    bool found = false;
    bool removed = true;
    int count = 0;

    while (removed)
    {
        removed = false;
        nodeType* current = root;
        nodeType* trailCurrent = NULL;

        
        while (current != NULL)
        {
            if (current->info.priority == priority)
            {
                found = true;
                count++;
                
                if (trailCurrent == NULL)
                {
                    
                    deleteFromTree(root);
                    current = root;  
                    trailCurrent = NULL;
                }
                else if (trailCurrent->left == current)
                {
                    deleteFromTree(trailCurrent->left);
                    current = trailCurrent->left;
                }
                else
                {
                    deleteFromTree(trailCurrent->right);
                    current = trailCurrent->right;
                }
                removed = true;
                break;
            }
            else
            {
                trailCurrent = current;
                if (current->info.priority >= priority)  
                    current = current->left;
                else
                    current = current->right;
            }
        }
    }

    if (!found)
    {
        cout << "No appointments found with priority level: " << priority << endl;
    }
    else
    {
        cout << count << " appointment(s) cancelled." << endl;
    }
}


void hospitalBST::displayMoreUrgentThanPriv(nodeType* p, int priority)
{
    if (p != NULL)
    {
        displayMoreUrgentThanPriv(p->left, priority);
        if (p->info.priority <= priority)
        {
            cout << "[" << p->info.patientName << ", "
                << p->info.priority << ", "
                << p->info.department << "]" << endl;
        }
        displayMoreUrgentThanPriv(p->right, priority);
    }
}

void hospitalBST::displayMoreUrgentThan(int priority)
{
    if (isEmpty())
    {
        cout << "No appointments scheduled." << endl;
        return;
    }

    cout << "Appointments with priority <= " << priority << " (more or equally urgent):" << endl;
    displayMoreUrgentThanPriv(root, priority);
}


void hospitalBST::displayLessUrgentThanPriv(nodeType* p, int priority)
{
    if (p != NULL)
    {
        displayLessUrgentThanPriv(p->left, priority);
        if (p->info.priority >= priority)
        {
            cout << "[" << p->info.patientName << ", "
                << p->info.priority << ", "
                << p->info.department << "]" << endl;
        }
        displayLessUrgentThanPriv(p->right, priority);
    }
}

void hospitalBST::displayLessUrgentThan(int priority)
{
    if (isEmpty())
    {
        cout << "No appointments scheduled." << endl;
        return;
    }

    cout << "Appointments with priority >= " << priority << " (less or equally urgent):" << endl;
    displayLessUrgentThanPriv(root, priority);
}
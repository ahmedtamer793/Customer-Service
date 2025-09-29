#include<iostream>
#include<string>
#include<queue>
#include<vector>
#include<stdexcept> 
#include<regex>
#include<limits>
#include<fstream>
using namespace std;
// Save customer data to file
void Save_Customer_ToFile(string name , string phone , int ticketNumber){
    ofstream file("customers.txt" , ios::app);
    if(file.is_open()){
        file << "Name : " << name << " | Ticket NO. : " << ticketNumber << " | Phone Number : " << phone << "\n";
        file.close();
    }
    else {
        cout << "Error Opening File.\n";
    }
}
// used for usre's input(Handling)
int Validation(int min, int max) {
    int value;
    while (true) {
        cin >> value;
        if (cin.fail()) {
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
        } else if (value < min || value > max) {
            cout << "Value out of range (" << min << " - " << max << "). Try again:\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}
//Daily report to manager
void Generate_Daily_Report(){
    ifstream file("customers.txt");
    if(!file.is_open()){
        cout << "Error Opening File.\n";
        return;
    }
    cout << "==== Daily Report ====\n";
    string line;
    int count = 0;
    while(getline(file , line)){
        cout << line << "\n";
        count++;
    }
    cout << "--------------------\n";
    cout << "Total Customers Served Today : " << count << "\n";
    cout << "--------------------\n";
    file.close();
}
class Ticket {
private:
    int Ticket_number;
public:
    Ticket() : Ticket_number(0) {}
    Ticket(int Ticket_number) {
        this->Ticket_number = Ticket_number;
    }
    int get_Ticket_Number() {
        return Ticket_number;
    }
};
//Basic data about customer
class Customer {
private:
    string name;
    Ticket ticket;
public:
    Customer(string name , Ticket ticket) : ticket(ticket) {
        this->name = name;
    }
    string get_Name() {
        return name;
    }
    Ticket get_Ticket() {
        return ticket;
    }
};
//Manage the queue of tickets => waiting for service
class Ticket_Queue {
private:
    queue<Ticket> tickets;
    int Last_Ticket_Number;
public:
    Ticket_Queue() {
        Last_Ticket_Number = 0;
    }
    Ticket Generate_new_Ticket() {
        Last_Ticket_Number++;
        Ticket ticket(Last_Ticket_Number);
        tickets.push(ticket);
        return ticket;
    }
    Ticket Call_next_Ticket() {
        if (tickets.empty()) {
            throw runtime_error("There's No Tickets In The Queue");
        }
        Ticket current = tickets.front();
        tickets.pop();
        return current;
    }
    bool Is_Empty() {
        return tickets.empty();
    }
    int get_Queue_Size() {
        return tickets.size();
    }
    //Find the position of a given ticket number in the queue
    int Find_Position(int ticketNumber){
        queue<Ticket> temp_Queue = tickets;
        int position = 0;
        bool found = false;
        while(!temp_Queue.empty()){
            position++;
            if(temp_Queue.front().get_Ticket_Number() == ticketNumber){
                found = true;
                break;
            }
            temp_Queue.pop();
        }
        if(found){
            return position;
        }
        else {
            return 0;
        }
    }
};

class Service_Desk {
private:
    int Desk_ID;
    Ticket Current_Ticket;
    bool Avaliable;
public:
    Service_Desk(int Desk_ID) 
        : Desk_ID(Desk_ID), Current_Ticket(0), Avaliable(true) 
    {
    }
    void Assign_Ticket(Ticket ticket) {
        Current_Ticket = ticket;
        Avaliable = false;
    }
    void Clear_Desk() {
        Avaliable = true;
        Current_Ticket = Ticket(0);
    }
    bool Is_Avaliable() {
        return Avaliable;
    }
    int get_Desk_ID() {
        return Desk_ID;
    }
    Ticket get_Current_Ticket() {
        return Current_Ticket;
    }
};
//The main controller(manage tickets , customers , desks)
class Service_Manager {
private:
    Ticket_Queue ticket_queue; 
    vector<Service_Desk> desks;
    vector<Customer> customers;
public:
    Service_Manager(int num_of_Desks) {
        for (int i = 1; i <= num_of_Desks; i++) {
            desks.push_back(Service_Desk(i));
        }
    }
    //Register a new customer and generate a ticket to him
    Ticket Register_Customer(string name) { 
        Ticket ticket = ticket_queue.Generate_new_Ticket();
        Customer customer(name, ticket);
        customers.push_back(customer);
        cout << "Customer " << name << " Got A Ticket NO. " << ticket.get_Ticket_Number() << "\n";
        return ticket;
    }
    //Assign ticket to a specific desk
    void Assign_Ticket_To_Desk(int Desk_ID) { 
        if (Desk_ID <= 0 || Desk_ID > desks.size()) {
            cout << "Invalid Desk ID" << "\n";
            return;
        }
        if (ticket_queue.Is_Empty()) {
            cout << "There's No Tickets In The Queue" << "\n";
            return;
        }
        Service_Desk& desk = desks[Desk_ID - 1];
        if (desk.Is_Avaliable()) {
            Ticket ticket = ticket_queue.Call_next_Ticket();
            desk.Assign_Ticket(ticket);
            cout << "Desk NO. " << Desk_ID << " Is Now Serving Ticket NO. " 
                << ticket.get_Ticket_Number() << "\n";
        }
        else {
            cout << "Desk NO. " << Desk_ID << " Is Busy" << "\n";
        }
    }
    //Release desk after finishing service customer
    void Release_Desk(int Desk_ID) {
        if (Desk_ID <= 0 || Desk_ID > desks.size()) {
            cout << "Invalid Desk" << "\n";
            return;
        }
        Service_Desk& desk = desks[Desk_ID - 1];
        if (!desk.Is_Avaliable()) {
            cout << "Desk NO. " << Desk_ID << " Finished Serving Ticket No."
                << desk.get_Current_Ticket().get_Ticket_Number() << "\n";
            desk.Clear_Desk();
        }
        else {
            cout << "Desk NO. " << Desk_ID << " Is Already Free" << "\n";
        }
    }
    //Show overall system status(queue size , desks status)
    void Show_Status() {
        cout << "\n==== System Status ====\n";
        cout << "Ticket In Queue : " << ticket_queue.get_Queue_Size() << "\n";
        cout << "\n-----------------------\n";
        for (int i = 0; i < desks.size(); i++) {
            cout << "Desk NO. " << desks[i].get_Desk_ID() << " - ";
            if (desks[i].Is_Avaliable()) {
                cout << "Available" << "\n";
            }
            else {
                cout << "Serving Ticket NO. "
                    << desks[i].get_Current_Ticket().get_Ticket_Number() << "\n";
            }
        }
        cout << "\n===================\n";
    }
    int Get_Queue_Size(){
        return ticket_queue.get_Queue_Size();
    }
    int Get_Customer_Position(int ticketNumber){
        return ticket_queue.Find_Position(ticketNumber);
    }
    int Get_Number_Of_Desks(){
        return desks.size();
    }
    //Assign ticket to the first available desk
    void Assign_Ticket_ToNext_Avalable_Desk(){
        if(ticket_queue.Is_Empty()){
            cout << "There're No Tickets In The Queue.\n";
            return;
        }
        for(int i = 0 ; i < desks.size() ; i++){
            if(desks[i].Is_Avaliable()){
                Ticket ticket = ticket_queue.Call_next_Ticket();
                desks[i].Assign_Ticket(ticket);
                cout << "Ticket NO. " << ticket.get_Ticket_Number() << " Has Been Assigned To The First Available Desk : Desk NO. "
                << desks[i].get_Desk_ID() << "\n";
                return;
            }
        }
        cout << "All Desks Are Currently Busy. Plaese Wait For A Desk To Become Available.\n";
    }
};

void Customer_Menu(string name , string phone , Service_Manager& manager) {
    bool running = true;
    int my_Ticket = 0;
    while (running) { 
        cout << "\n===== Customer Menu ====\n";
        cout << "======================\n";
        cout << "[1.] Book A New Ticket\n";
        cout << "[2.] Check My Ticket Status\n";
        cout << "[3.] Show General System Status\n";
        cout << "[4.] Exit \n";
        cout << "======================\n";
        cout << "Enter Your Choice : \n";
        int choice = Validation(1 , 4);
        switch(choice){
            case 1 : {
                cout << "Ticket Booked Successfully for " << name << "\n";
                Ticket bookedTicket = manager.Register_Customer(name);
                my_Ticket = bookedTicket.get_Ticket_Number();
                Save_Customer_ToFile(name , phone , bookedTicket.get_Ticket_Number());
                break;
            }
            case 2 :{
                if(my_Ticket == 0){
                    cout << "You Haven't Booked A Ticket Yet. Please Book A Ticket First.\n";
                    break;
                }
                int position = manager.Get_Customer_Position(my_Ticket);
                if(position > 0){
                    int avg_srevice_time = 5;
                    cout << "You'r Ticket Number Is : " << my_Ticket << "\n";
                    cout << "There're " << position - 1 << " Customer Ahead Of You In The Queue.\n";
                    int estimated_time = (position - 1) * avg_srevice_time;
                    cout << "Estimated Waiting Time : " << estimated_time << " Minutes.\n";
                }
                else {
                    cout << "Your Ticket : " << my_Ticket << " Is No Longer In The Queue. It Might Be Currently Served OR  Has Already Been Served.\n";
                }
                break;
            }
            case 3 :
                manager.Show_Status();
                break;
            case 4 :
                cout << "Goodbye " << name << "\n";
                running = false;
                break;
        }
    }
}

void Admin_Menu(Service_Manager& manager){
    bool running = true;
    while (running){
        cout << "\n==== Branch Manager Menu ====\n";
        cout << "======================\n";
        cout << "[1.] Show Desks Status\n";
        cout << "[2.] Call Next Ticket To First Available Desk\n";
        cout << "[3.] Call Next Ticket To Specific Desk\n";
        cout << "[4.] Release A Desk\n";
        cout << "[5.] Show Queue Size\n";
        cout << "[6.] Daily Report\n";
        cout << "[7.] Exit\n";
        cout << "======================\n";
        cout << "Enter Your Choice : \n";
        int choice = Validation(1 , 7);
        switch(choice){
            case 1 :
                manager.Show_Status();
                break;
            case 2 :{
                manager.Assign_Ticket_ToNext_Avalable_Desk();
                break;
            }
            case 3 :{
                cout << "Enter Desk ID To Assign A Ticket To : ";
                int DeskID = Validation(1 , manager.Get_Number_Of_Desks());
                manager.Assign_Ticket_To_Desk(DeskID);
                break;
            }
            case 4 :{
                cout << "Enter Desk ID To Release : ";
                int DeskID = Validation(1 , manager.Get_Number_Of_Desks());
                manager.Release_Desk(DeskID);
                break;
            }
            case 5 :
                cout << "Current Ticket In Queue : " << manager.Get_Queue_Size() << "\n";
                break;
            case 6 :
                Generate_Daily_Report();
                break;
            case 7 :
                cout << "Logging Out ....\n";
                running = false;
                break;
        }
    }
}

int main() {
    Service_Manager manager(3);
    bool running = true; 
    while (running){
        cout << "===========================\n";
        cout << "\n==== Welcome To Ticket System ====\n";
        cout << "===========================\n";
        cout << "[1.] Customer \n";
        cout << "[2.] Branch Manager \n";
        cout << "[3.] Exit \n";
        cout << "===========================\n";
        cout << "Enter Your Choice : ";
        int role = Validation(1, 3);
        switch(role){
            case 1 :{
                string name , phone;
                regex name_pattern("^[a-zA-Z ]+$");
                while(true){
                    cout << "Enter Your Name : ";
                    getline(cin , name);
                    if(name.empty()){
                        cout << "Name Cannot Be Empty. Please Enter Your Name.\n";
                    }
                    else if(regex_match(name , name_pattern)){
                        break;
                    }
                    else {
                        cout << "Invalid Name. Please Use Letters and Spaces Only.\n";
                    }
                }
                
				
                regex phone_pattern("^(010|011|012|015)[0-9]{8}$");
                while(true){
                    cout << "Enter Your Phone Number : ";
                    cin >> phone;
                    if(regex_match(phone , phone_pattern)){
                        break;
                    } else {
                        cout << "Invalid Phone Format ..... Please Try Again.\n";
                    }
                }
                cout << "Welcome " << name << " Your Phone Is [ " << phone << " ]" << "\n";
                Customer_Menu(name , phone , manager);
                break;
            }
            case 2 : {
                Admin_Menu(manager);
                break;
            }
            case 3 : {
                cout << "Exiting System .... GoodBye.\n";
                cout << "We Happy To Serve You.\n";
                running = false;
                break;
            }
        }
    }
    return 0;
}
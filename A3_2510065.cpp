#include <iostream>
#include <fstream>
using namespace std;

struct HostelResident {
    string regNo,name;
    int roomNo;
    double roomRent;
    double messCharges;
    double laundryCharges;
    double tax;
    double penalty;
    double netFee;
};

// Tax function
double calculateHostelTax(double total) {
    if (total <= 20000)
        return total * 0.05;
    else
        return total * 0.08;
}

// Penalty function
double calculatePenalty(int lateDays) {
   
        return lateDays*500;
   
}

// Print fee slip function
void printFeeSlip(HostelResident s) {
    cout << "\n----- HOSTEL FEE SLIP -----\n";
    cout << "Reg No : " << s.regNo << endl;
    cout << "Name   : " << s.name << endl;
    cout << "Room   : " << s.roomNo << endl;

    cout << "Room Rent        PKR: " << s.roomRent << endl;
    cout << "Mess Charges     PKR: " << s.messCharges << endl;
    cout << "Laundry Charges  PKR: " << s.laundryCharges << endl;
    cout << "Tax              PKR: " << s.tax << endl;
    cout << "Penalty          PKR: " << s.penalty << endl;
    cout << "Net Fee          PKR: " << s.netFee << endl;
}

//  fee slip to file
bool writeFeeSlipToFile(HostelResident s) {
    ofstream file("fee.txt");

    file << "-----Hostel Fee Slip-----\n";
    file << "Reg No : " << s.regNo << endl;
    file << "Name   : " << s.name << endl;
    file << "Room   : " << s.roomNo << endl;
    file << "Net Fee:PKR   " << s.netFee << endl;

    file.close();
    return true;
}

// Search function  by using arguments h[]
void searchResident(HostelResident h[], int n) {
    string searchReg;
    cout << "\nEnter Registration Number to Search: ";
    cin >> searchReg;

    for (int i = 0; i < n; i++) {
        if (h[i].regNo == searchReg) {
            printFeeSlip(h[i]);
            return;
        }
    }
    cout << "------Student not found.-------\n";
}

int main() {
    int n;
    cout << "Enter number of hostel residents: ";
    cin >> n;

    HostelResident h[n]; 

    double totalRent = 12000, totalMess = 3000, totalLaundry = 1000;
    double totalTax = 0, totalPenalty = 0, totalNet = 0;

    for (int i = 0; i < n; i++) {
        cout << "\nEnter data for student : " << i + 1 << endl;

        cout << "Reg No: ";
        cin >> h[i].regNo;
         cin.ignore(); //reads that leftover newline and thinks input is empty
        cout << "Name: ";
        getline(cin, h[i].name);

        //  validation chking
        do {
            cout << "Room No: ";
            cin >> h[i].roomNo;
        } while (h[i].roomNo <= 0);

    
        do {
            cout << "Room Rent PKR: ";
            cin >> h[i].roomRent;
        } while (h[i].roomRent < 0);

        do {
            cout << "Mess Charges PKR: ";
            cin >> h[i].messCharges;
        } while (h[i].messCharges < 0);

        do {
            cout << "Laundry Charges PKR:  ";
            cin >> h[i].laundryCharges;
        } while (h[i].laundryCharges < 0);

        double base = h[i].roomRent + h[i].messCharges + h[i].laundryCharges;

        h[i].tax = calculateHostelTax(base);

        if (h[i].tax > base)
            h[i].tax = base;

        int lateDays;
       do{ 
        cout << "Enter Number of late Days: ";
        cin >> lateDays;}
         while(lateDays <0);
        h[i].penalty = calculatePenalty(lateDays);

        //if (h[i].penalty > base)
            //h[i].penalty = base;

        h[i].netFee = base + h[i].tax + h[i].penalty;

        printFeeSlip(h[i]);
        writeFeeSlipToFile(h[i]);

        totalRent += h[i].roomRent;
        totalMess += h[i].messCharges;
        totalLaundry += h[i].laundryCharges;
        totalTax += h[i].tax;
        totalPenalty += h[i].penalty;
        totalNet += h[i].netFee;
    }
    // calling search function
    searchResident(h,n);

    // Calling Monthly report function
    ofstream report("report.txt");
    report << "-----Monthly Hostel Fee Report-----\n";
    report << "Total Room Rent        PKR: " << totalRent << endl;
    report << "Total Mess Charges     PKR: " << totalMess << endl;
    report << "Total Laundry ChargesV PKR: " << totalLaundry << endl;
    report << "Total Tax              PKR: " << totalTax << endl;
    report << "Total Penalty          PKR: " << totalPenalty << endl;
    report << "Total Net Fee          PKR: " << totalNet << endl;
    report.close();
    return  0;
    
}

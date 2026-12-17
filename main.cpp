#include <wx/wx.h>
#include <wx/textdlg.h>
#include <wx/choicdlg.h>
#include <queue>
#include <vector>
#include <string>
#include <fstream>
#include <ctime>
#include <set>
using namespace std;

struct Customer {
    string name;
    string phone;
};

struct Car {
    int id;
    string model;
    int seats;
    string fuelType;
    double pricePerDay;
    int returnDate;
    string status;
    Customer customer;

    bool operator>(const Car& other) const {
        return this->returnDate > other.returnDate;
    }
};

// Global variables for the system
priority_queue<Car, vector<Car>, greater<Car>> availableCars;
vector<Car> rentedCars;
std::set<std::string> blacklistedNumbers;


// Load cars from file
void loadCarsFromFile() {
    ifstream file("cars.txt");
    if (!file) {
        wxMessageBox("Error opening file 'cars.txt'!", "Error", wxOK | wxICON_ERROR);
        return;
    }

    Car car;
    while (file >> car.id >> car.model >> car.seats >> car.fuelType >> car.pricePerDay >> car.returnDate >> car.status) {
        if (car.status == "available") {
            availableCars.push(car);
        }
        else if (car.status == "rented") {
            rentedCars.push_back(car);
        }
    }

    file.close();
}
void saveInvoiceToHistory(int invoiceNo, const Car& car, int rentalDays, double totalAmount, const string& phoneNumber) {
    ofstream file("invoices.txt", ios::app); // Open in append mode
    if (file) {
        // Save the invoice details to the history file
        file << invoiceNo << " "
            << car.customer.name << " "
            << car.model << " "
            << car.id << " "
            << rentalDays << " "
            << totalAmount << " "
            << phoneNumber << "\n";
    }
    file.close(); // Close the file
}

int getNextInvoiceNo() {
    // Open the file to read the current invoice number
    ifstream invoiceFile("invoice_no.txt");
    int currentInvoiceNo = 1000; // Default starting invoice number
    if (invoiceFile.is_open()) {
        invoiceFile >> currentInvoiceNo;
        invoiceFile.close();
    }

    // Increment the invoice number
    currentInvoiceNo++;

    // Write the updated invoice number back to the file
    ofstream outFile("invoice_no.txt");
    if (outFile.is_open()) {
        outFile << currentInvoiceNo;
        outFile.close();
    }

    return currentInvoiceNo;
}

void loadBlacklist() {
    std::ifstream file("blacklist.txt");
    if (!file) {
        wxMessageBox("Error opening blacklist file!", "Error", wxOK | wxICON_ERROR);
        return;
    }

    std::string phoneNumber;
    while (file >> phoneNumber) {
        blacklistedNumbers.insert(phoneNumber);
    }

    file.close();
}


// Save all cars (both available and rented) to file
void saveAllCarsToFile() {
    ofstream file("cars.txt", ios::out); // Overwrite the file
    if (!file) {
        wxMessageBox("Error opening file 'cars.txt' for writing!", "Error", wxOK | wxICON_ERROR);
        return;
    }

    // Save available cars
    priority_queue<Car, vector<Car>, greater<Car>> tempQueue = availableCars;
    while (!tempQueue.empty()) {
        Car car = tempQueue.top();
        tempQueue.pop();
        file << car.id << " " << car.model << " " << car.seats << " " << car.fuelType << " "
            << car.pricePerDay << " " << car.returnDate << " " << car.status << "\n";
    }

    // Save rented cars
    for (const Car& car : rentedCars) {
        file << car.id << " " << car.model << " " << car.seats << " " << car.fuelType << " "
            << car.pricePerDay << " " << car.returnDate << " " << car.status << "\n";
    }

    file.close();
}


// Custom frame for the GUI
class MainFrame : public wxFrame {
public:
    MainFrame(const wxString& title) : wxFrame(nullptr, wxID_ANY, title, wxDefaultPosition, wxSize(800, 600)) {
        wxPanel* panel = new wxPanel(this, wxID_ANY);

        // Create a vertical box sizer to arrange widgets vertically
        wxBoxSizer* vbox = new wxBoxSizer(wxVERTICAL);

        // Add the welcome message at the top
        wxStaticText* welcomeText = new wxStaticText(panel, wxID_ANY, "WELCOME TO A1 CAR RENTALS", wxDefaultPosition, wxDefaultSize, wxALIGN_CENTER);
        wxFont welcomeFont = welcomeText->GetFont();
        welcomeFont.SetPointSize(18);  // Set font size to 18
        welcomeFont.SetWeight(wxFONTWEIGHT_BOLD);  // Make it bold
        welcomeText->SetFont(welcomeFont);

        // Center the text horizontally
        vbox->Add(welcomeText, 0, wxALIGN_CENTER | wxALL, 20);  // 20 px padding around the text

        // Create a grid sizer with 3 rows and 2 columns for the buttons
        wxGridSizer* gridSizer = new wxGridSizer(3, 2, 10, 10); // 3 rows, 2 columns, 10px gap between buttons

        // Create buttons for different operations
        wxButton* addCarBtn = new wxButton(panel, 1001, "Add New Car");
        wxButton* rentCarBtn = new wxButton(panel, 1002, "Rent Out Car");
        wxButton* returnCarBtn = new wxButton(panel, 1003, "Return Car");
        wxButton* viewCarsBtn = new wxButton(panel, 1004, "View Available Cars");
        wxButton* viewInvoicesBtn = new wxButton(panel, 1005, "View Invoices");
        wxButton* viewRentedCarsBtn = new wxButton(panel, 1006, "View Rented Cars");

        // Set background and foreground colors for the buttons
        addCarBtn->SetBackgroundColour(wxColour(135, 206, 235));  // Light Blue
        rentCarBtn->SetBackgroundColour(wxColour(50, 205, 50));  // Lime Green
        returnCarBtn->SetBackgroundColour(wxColour(255, 165, 0));  // Orange
        viewCarsBtn->SetBackgroundColour(wxColour(70, 130, 180));  // Steel Blue
        viewInvoicesBtn->SetBackgroundColour(wxColour(148, 0, 211));  // Dark Violet
        viewRentedCarsBtn->SetBackgroundColour(wxColour(220, 20, 60));  // Crimson Red

        // Add black border by placing buttons in a StaticBoxSizer
        wxStaticBoxSizer* borderedSizer1 = new wxStaticBoxSizer(wxVERTICAL, panel, "");
        wxStaticBoxSizer* borderedSizer2 = new wxStaticBoxSizer(wxVERTICAL, panel, "");
        wxStaticBoxSizer* borderedSizer3 = new wxStaticBoxSizer(wxVERTICAL, panel, "");
        wxStaticBoxSizer* borderedSizer4 = new wxStaticBoxSizer(wxVERTICAL, panel, "");
        wxStaticBoxSizer* borderedSizer5 = new wxStaticBoxSizer(wxVERTICAL, panel, "");
        wxStaticBoxSizer* borderedSizer6 = new wxStaticBoxSizer(wxVERTICAL, panel, "");

        borderedSizer1->GetStaticBox()->SetBackgroundColour(wxColour(0, 0, 0));  // Black border
        borderedSizer2->GetStaticBox()->SetBackgroundColour(wxColour(0, 0, 0));
        borderedSizer3->GetStaticBox()->SetBackgroundColour(wxColour(0, 0, 0));
        borderedSizer4->GetStaticBox()->SetBackgroundColour(wxColour(0, 0, 0));
        borderedSizer5->GetStaticBox()->SetBackgroundColour(wxColour(0, 0, 0));
        borderedSizer6->GetStaticBox()->SetBackgroundColour(wxColour(0, 0, 0));

        // Add the buttons to the bordered sizers
        borderedSizer1->Add(addCarBtn, 1, wxEXPAND | wxALL, 3);
        borderedSizer2->Add(rentCarBtn, 1, wxEXPAND | wxALL, 3);
        borderedSizer3->Add(returnCarBtn, 1, wxEXPAND | wxALL, 3);
        borderedSizer4->Add(viewCarsBtn, 1, wxEXPAND | wxALL, 3);
        borderedSizer5->Add(viewInvoicesBtn, 1, wxEXPAND | wxALL, 3);
        borderedSizer6->Add(viewRentedCarsBtn, 1, wxEXPAND | wxALL, 3);

        // Add the bordered sizers (buttons with borders) to the grid sizer
        gridSizer->Add(borderedSizer1, 1, wxEXPAND | wxALL, 5);
        gridSizer->Add(borderedSizer2, 1, wxEXPAND | wxALL, 5);
        gridSizer->Add(borderedSizer3, 1, wxEXPAND | wxALL, 5);
        gridSizer->Add(borderedSizer4, 1, wxEXPAND | wxALL, 5);
        gridSizer->Add(borderedSizer5, 1, wxEXPAND | wxALL, 5);
        gridSizer->Add(borderedSizer6, 1, wxEXPAND | wxALL, 5);

        // Add the grid sizer (buttons with borders) below the welcome text
        vbox->Add(gridSizer, 1, wxEXPAND | wxALL, 10);

        // Set the sizer for the panel
        panel->SetSizer(vbox);

        // Bind events to buttons
        Bind(wxEVT_BUTTON, &MainFrame::OnAddCar, this, 1001);
        Bind(wxEVT_BUTTON, &MainFrame::OnRentCar, this, 1002);
        Bind(wxEVT_BUTTON, &MainFrame::OnReturnCar, this, 1003);
        Bind(wxEVT_BUTTON, &MainFrame::OnViewCars, this, 1004);
        Bind(wxEVT_BUTTON, &MainFrame::OnViewInvoices, this, 1005);
        Bind(wxEVT_BUTTON, &MainFrame::OnViewRentedCars, this, 1006);

        loadCarsFromFile();  // Load cars when the GUI starts
    }



private:
    
    void OnAddCar(wxCommandEvent& event) {
        wxTextEntryDialog idDialog(this, "Enter Car ID", "Car ID");
        if (idDialog.ShowModal() == wxID_OK) {
            int id = wxAtoi(idDialog.GetValue());

            // Check if the car ID already exists
            bool idExists = false;
            priority_queue<Car, vector<Car>, greater<Car>> tempQueue = availableCars;
            while (!tempQueue.empty()) {
                if (tempQueue.top().id == id) {
                    idExists = true;
                    break;
                }
                tempQueue.pop();
            }

            if (!idExists) {
                for (const Car& car : rentedCars) {
                    if (car.id == id) {
                        idExists = true;
                        break;
                    }
                }
            }

            if (idExists) {
                wxMessageBox("Error: Car with this ID already exists!", "Error", wxOK | wxICON_ERROR);
            }
            else {
                Car newCar;
                newCar.id = id;

                wxTextEntryDialog modelDialog(this, "Enter Car Model", "Car Model");
                if (modelDialog.ShowModal() == wxID_OK) {
                    newCar.model = modelDialog.GetValue().ToStdString();
                }

                wxTextEntryDialog seatsDialog(this, "Enter number of seats", "Seats");
                if (seatsDialog.ShowModal() == wxID_OK) {
                    newCar.seats = wxAtoi(seatsDialog.GetValue());
                }

                wxTextEntryDialog fuelTypeDialog(this, "Enter fuel type (Petrol/CNG/Electric)", "Fuel Type");
                if (fuelTypeDialog.ShowModal() == wxID_OK) {
                    newCar.fuelType = fuelTypeDialog.GetValue().ToStdString();
                }

                wxTextEntryDialog priceDialog(this, "Enter price per day", "Price Per Day");
                if (priceDialog.ShowModal() == wxID_OK) {
                    newCar.pricePerDay = wxAtof(priceDialog.GetValue());
                }

                newCar.returnDate = 0;
                newCar.status = "available";
                availableCars.push(newCar);
                saveAllCarsToFile();  // Corrected function call without argument
                wxMessageBox("Car added successfully!", "Success", wxOK | wxICON_INFORMATION);
            }
        }
    }

   void OnRentCar(wxCommandEvent& event) {
    if (availableCars.empty()) {
        wxMessageBox("No cars available to rent!", "Error", wxOK | wxICON_ERROR);
        return;
    }

    wxTextEntryDialog seatsDialog(this, "Enter seating capacity (5 or 7)", "Seating Capacity");
    if (seatsDialog.ShowModal() == wxID_OK) {
        int seats = wxAtoi(seatsDialog.GetValue());
        priority_queue<Car, vector<Car>, greater<Car>> tempQueue = availableCars;
        vector<Car> filteredCars;

        while (!tempQueue.empty()) {
            Car car = tempQueue.top();
            tempQueue.pop();
            if (car.seats == seats && car.status == "available") {
                filteredCars.push_back(car);
            }
        }

        if (filteredCars.empty()) {
            wxMessageBox("No cars with the specified seating capacity are available!", "No Cars", wxOK | wxICON_INFORMATION);
            return;
        }

        wxString availableCarsList = "Available cars:\n";
        for (size_t i = 0; i < filteredCars.size(); ++i) {
            availableCarsList += wxString::Format("Index: %zu, ID: %d, Model: %s, Fuel: %s, Price/Day: %.2f\n",
                i, filteredCars[i].id, filteredCars[i].model, filteredCars[i].fuelType, filteredCars[i].pricePerDay);
        }

        wxTextEntryDialog carSelectionDialog(this, availableCarsList + "\nEnter the index of the car you want to rent:", "Select Car");
        if (carSelectionDialog.ShowModal() == wxID_OK) {
            int carIndex = wxAtoi(carSelectionDialog.GetValue());

            if (carIndex >= 0 && carIndex < filteredCars.size()) {
                Car selectedCar = filteredCars[carIndex];

                wxTextEntryDialog customerNameDialog(this, "Enter customer name", "Customer Name");

                // Loop to validate phone number input
                wxTextEntryDialog customerPhoneDialog(this, "Enter customer phone number (10 digits)", "Customer Phone");
                wxString phoneNumber;
                bool validPhone = false;
                do {
                    if (customerPhoneDialog.ShowModal() == wxID_OK) {
                        phoneNumber = customerPhoneDialog.GetValue();
                        if (phoneNumber.length() == 10 && phoneNumber.IsNumber()) {
                            validPhone = true;
                        }
                        else {
                            wxMessageBox("Invalid phone number! Please enter a 10-digit phone number.", "Error", wxOK | wxICON_ERROR);
                        }
                    }
                    else {
                        return; // If the user cancels, exit the rent process
                    }
                } while (!validPhone);

                if (customerNameDialog.ShowModal() == wxID_OK) { 
                    Customer customer;
                    customer.name = customerNameDialog.GetValue().ToStdString();
                    customer.phone = phoneNumber.ToStdString();  // Use validated phone number

                    selectedCar.customer = customer;
                    selectedCar.status = "rented";

                    wxTextEntryDialog returnDateDialog(this, "Enter return date (in YYYYMMDD format)", "Return Date");
                    if (returnDateDialog.ShowModal() == wxID_OK) {
                        int returnDate = wxAtoi(returnDateDialog.GetValue());
                        time_t now = time(0);
                        tm* ltm = localtime(&now);
                        int currentDate = (1900 + ltm->tm_year) * 10000 + (1 + ltm->tm_mon) * 100 + ltm->tm_mday;
                        int rentalDays = returnDate - currentDate;

                        if (rentalDays <= 0) {
                            wxMessageBox("Invalid return date! The return date must be in the future.", "Error", wxOK | wxICON_ERROR);
                            return;
                        }

                        // Ask if they want a driver
                        wxMessageDialog driverDialog(this, "Do you want a driver? (Additional charge: 1000/day)", "Driver Option", wxYES_NO | wxNO_DEFAULT | wxICON_QUESTION);
                        int driverCharge = 0;
                        bool driverSelected = false;
                        if (driverDialog.ShowModal() == wxID_YES) {
                            driverCharge = 1000 * rentalDays;
                            driverSelected = true;
                        }

                        // Terms and Conditions for both cases (Driver or No Driver)
                        wxString termsAndConditions;
                        if (driverSelected) {
                            termsAndConditions = wxString::Format(
                                "Driver Terms and Conditions:\n"
                                "1. The driver is provided for an additional charge of 1000 per day.\n"
                                "2. The driver will be available for the duration of the rental period.\n"
                                "3. Any damage incurred by the customer during the rental period are the customer's responsibility.\n"
                                "4. The driver will only follow the legal speed limits and abide by traffic regulations.\n"
                                "5. By agrreeing to these terms and conditions a legal agreement will be signed, any violation will result in legal action.\n"
                                "Do you agree to these terms?"
                            );
                        } else {
                            termsAndConditions = wxString::Format(
                                "General Terms and Conditions:\n"
                                "1. The customer is responsible for any damage or fines incurred during the rental period.\n"
                                "2. The customer must return the car on the agreed return date.\n"
                                "3. By agrreeing to these terms and conditions a legal agreement will be signed, any violation will result in legal action.\n"
                                "4. Fuel charges are not included in the rental price.\n"
                                "Do you agree to these terms?"
                            );
                        }

                        // Show terms and conditions dialog
                        wxMessageDialog termsDialog(this, termsAndConditions, "Terms and Conditions", wxYES_NO | wxNO_DEFAULT | wxICON_QUESTION);
                        if (termsDialog.ShowModal() == wxID_NO) {
                            wxMessageBox("You have declined the terms. The car rental process has been canceled.", "Rental Canceled", wxOK | wxICON_INFORMATION);
                            return;  // Exit the function if the user disagrees
                        }

                        selectedCar.returnDate = returnDate;
                        double totalRentalAmount = selectedCar.pricePerDay * rentalDays + driverCharge;

                        priority_queue<Car, vector<Car>, greater<Car>> updatedQueue;
                        while (!availableCars.empty()) {
                            Car car = availableCars.top();
                            availableCars.pop();
                            if (car.id != selectedCar.id) {
                                updatedQueue.push(car);
                            }
                        }
                        availableCars = updatedQueue;
                        rentedCars.push_back(selectedCar);

                        int currentInvoiceNo = getNextInvoiceNo();  // Get and increment invoice number

                        // Generate invoice
                        wxString invoice = wxString::Format(
                            "\nCar Rental - Customer Invoice\n"
                            "///////////////////////////////////////////////////////////\n"
                            "| Invoice No. :------------------| #%d |\n"
                            "| Customer Name:-----------------| %s |\n"
                            "| Phone Number :-----------------| %s |\n"
                            "| Car Model :--------------------| %s |\n"
                            "| Car No. :----------------------| %d |\n"
                            "| Number of days :---------------| %d |\n"
                            "| Your Rental Amount is :--------| %.2f |\n"
                            "| Driver Charge:-----------------| %d |\n"
                            " ________________________________________________________\n"
                            "| Total Rental Amount is :-------| %.2f |\n"
                            " ________________________________________________________\n"
                            "# This is a computer-generated invoice and does not\n"
                            "require an authorized signature #\n"
                            "||||||||You are advised to pay the amount before |||||||| \n"
                            "Terms and Conditions applied\n"
                            "By agrreeing to these terms and conditions a legal agreement will be signed, any violation will result in legal action.\n"
                            "Customer Signature:___________\n"
                            "///////////////////////////////////////////////////////////\n",
                            currentInvoiceNo,
                            selectedCar.customer.name,
                            selectedCar.customer.phone,
                            selectedCar.model,
                            selectedCar.id,
                            rentalDays,
                            selectedCar.pricePerDay * rentalDays,
                            driverCharge,
                            totalRentalAmount
                        );

                        wxMessageBox(invoice, "Customer Invoice", wxOK | wxICON_INFORMATION);

                        // Save invoice to history
                        saveInvoiceToHistory(currentInvoiceNo, selectedCar, rentalDays, totalRentalAmount, customer.phone);

                        // Save all cars to the file after rent
                        saveAllCarsToFile();
                    }
                }
            }
            else {
                wxMessageBox("Invalid car selection!", "Error", wxOK | wxICON_ERROR);
            }
        }
    }
}





 void OnReturnCar(wxCommandEvent& event) {
    wxTextEntryDialog idDialog(this, "Enter Car ID to Return", "Return Car");
    if (idDialog.ShowModal() == wxID_OK) {
        int returnCarID = wxAtoi(idDialog.GetValue());
        bool found = false;

        for (auto it = rentedCars.begin(); it != rentedCars.end(); ++it) {
            if (it->id == returnCarID) {
                found = true;
                Car returnedCar = *it;

                // Ask for damage details
                wxArrayString damageChoices;
                damageChoices.Add("None");
                damageChoices.Add("Minor");
                damageChoices.Add("Major");
                wxSingleChoiceDialog damageDialog(this, "Select the type of damage:", "Damage Assessment", damageChoices);

                double additionalCharges = 0.0;
                if (damageDialog.ShowModal() == wxID_OK) {
                    wxString damageType = damageDialog.GetStringSelection();
                    if (damageType == "Minor" || damageType == "Major") {
                        wxTextEntryDialog chargesDialog(this, "Enter additional charges for damages:", "Additional Charges");
                        if (chargesDialog.ShowModal() == wxID_OK) {
                            additionalCharges = wxAtof(chargesDialog.GetValue());
                        }
                    }
                }
                Customer customer;
                // Calculate total rental amount with additional charges
                time_t now = time(0);
                tm* ltm = localtime(&now);
                int currentDate = (1900 + ltm->tm_year) * 10000 + (1 + ltm->tm_mon) * 100 + ltm->tm_mday;
                int rentalDays = returnedCar.returnDate - currentDate;
                double totalRentalAmount = returnedCar.pricePerDay * rentalDays + additionalCharges;

                // Update the invoice with the additional charges
                int currentInvoiceNo = getNextInvoiceNo();
                wxString invoice = wxString::Format(
                    "\nCar Rental - Customer Invoice\n"
                    "///////////////////////////////////////////////////////////\n"
                    "| Invoice No. :------------------| #%d |\n"
                    "| Customer Name:-----------------| %s |\n"
                    "| Phone Number :-----------------| %s |\n"
                    "| Car Model :--------------------| %s |\n"
                    "| Car No. :----------------------| %d |\n"
                    "| Number of days :---------------| %d |\n"
                    "| Your Rental Amount is :--------| %.2f |\n"
                    "| Damage Charges:----------------| %.2f |\n"
                    "| Total Rental Amount is :-------| %.2f |\n"
                    " ________________________________________________________\n"
                    "# This is a computer-generated invoice and does not\n"
                    "require an authorized signature #\n"
                    "||||||||You are advised to pay the amount before |||||||| \n"
                    "Terms and Conditions applied\n"
                    "///////////////////////////////////////////////////////////\n",
                    currentInvoiceNo,
                    returnedCar.customer.name,
                    returnedCar.customer.phone,
                    returnedCar.model,
                    returnedCar.id,
                    rentalDays,
                    returnedCar.pricePerDay * rentalDays,
                    additionalCharges,
                    totalRentalAmount
                );

                wxMessageBox(invoice, "Customer Invoice", wxOK | wxICON_INFORMATION);

                // Save invoice to history
                saveInvoiceToHistory(currentInvoiceNo, returnedCar, rentalDays, totalRentalAmount, returnedCar.customer.phone);

                // Update car status and save to file
                returnedCar.status = "available";
                availableCars.push(returnedCar);
                rentedCars.erase(it);

                wxMessageBox("Car returned successfully!", "Success", wxOK | wxICON_INFORMATION);

                // Save all cars to the file after return
                saveAllCarsToFile();
                break;
            }
        }

        if (!found) {
            wxMessageBox("Car ID not found in rented list!", "Error", wxOK | wxICON_ERROR);
        }
    }
}
    void OnViewInvoices(wxCommandEvent& event) {
        wxTextEntryDialog phoneDialog(this, "Enter customer phone number (10 digits)", "Phone Number");

        while (true) {
            if (phoneDialog.ShowModal() == wxID_OK) {
                wxString phoneStr = phoneDialog.GetValue();
                if (phoneStr.length() == 10 && phoneStr.IsNumber()) {
                    string phoneNumber = phoneStr.ToStdString();
                    // Proceed with the rest of the logic
                    ifstream file("invoices.txt");
                    if (!file) {
                        wxMessageBox("No invoices found.", "No Invoices", wxOK | wxICON_INFORMATION);
                        return;
                    }

                    bool found = false;
                    wxString invoiceList = "Invoices:\n";
                    while (file) {
                        int invoiceNo;
                        string customerName, carModel;
                        int carID, rentalDays;
                        double totalAmount;
                        string phone;

                        if (!(file >> invoiceNo >> customerName >> carModel >> carID >> rentalDays >> totalAmount >> phone)) {
                            break;
                        }

                        if (phone == phoneNumber) {
                            found = true;
                            invoiceList += wxString::Format(
                                "\nCar Rental - Customer Invoice\n"
                                "///////////////////////////////////////////////////////////\n"
                                "| Invoice No. :------------------| #%d |\n"
                                "| Customer Name:-----------------| %s |\n"
                                "| Car Model :--------------------| %s |\n"
                                "| Car No. :----------------------| %d |\n"
                                "| Number of days :---------------| %d |\n"
                                "| Your Rental Amount is :--------| %.2f |\n"
                                "| Phone Number :-----------------| %s |\n"
                                "_\n"
                                "# This is a computer generated invoice and it does not\n"
                                "require an authorised signature #\n"
                                "||||||||You are advised to pay up the amount before |||||||| \n"
                                "Terms and Conditions applied\n"
                                "///////////////////////////////////////////////////////////\n ",
                                invoiceNo,
                                customerName,
                                carModel,
                                carID,
                                rentalDays,
                                totalAmount,
                                phone
                            );
                        }
                    }

                    if (!found) {
                        invoiceList = "No invoices found for the given phone number.";
                    }

                    wxMessageBox(invoiceList, "Invoices", wxOK | wxICON_INFORMATION);
                    return;
                }
                else {
                    wxMessageBox("Invalid phone number! Please enter exactly 10 digits.", "Error", wxOK | wxICON_ERROR);
                }
            }
            else {
                return;  // Cancel operation if the user cancels the input
            }
        }
    }
    void OnViewRentedCars(wxCommandEvent& event) {
        if (rentedCars.empty()) {
            wxMessageBox("No cars are currently rented!", "No Rented Cars", wxOK | wxICON_INFORMATION);
        }
        else {
            wxString rentedCarsList = "Rented cars:\n";
            for (const Car& car : rentedCars) {
                rentedCarsList += wxString::Format("ID: %d, Model: %s, Seats: %d, Fuel: %s, Price/Day: %.2f, Return Date: %d, Customer: %s\n",
                    car.id, car.model, car.seats, car.fuelType, car.pricePerDay, car.returnDate, car.customer.name);
            }
            wxMessageBox(rentedCarsList, "Rented Cars", wxOK | wxICON_INFORMATION);
        }
    }

    void OnViewCars(wxCommandEvent& event) {
        if (availableCars.empty()) {
            wxMessageBox("No cars are available!", "No Cars", wxOK | wxICON_INFORMATION);
        }
        else {
            priority_queue<Car, vector<Car>, greater<Car>> tempQueue = availableCars;
            wxString availableCarsList = "Available cars:\n";
            while (!tempQueue.empty()) {
                Car car = tempQueue.top();
                tempQueue.pop();
                availableCarsList += wxString::Format("ID: %d, Model: %s, Seats: %d, Fuel: %s, Price/Day: %.2f\n",
                    car.id, car.model, car.seats, car.fuelType, car.pricePerDay);
            }
            wxMessageBox(availableCarsList, "Available Cars", wxOK | wxICON_INFORMATION);
        }
    }
};

// Main application class
class CarRentalApp : public wxApp {
public:
    virtual bool OnInit() {
        MainFrame* frame = new MainFrame("Car Rental Management System");
        frame->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(CarRentalApp);
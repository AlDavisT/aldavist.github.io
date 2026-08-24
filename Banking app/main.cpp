#include "InvestmentCalculator.h"
#include <iostream>
#include <iomanip>
using namespace std;

/**
 * Clears input stream to prevent errors
 * Uses manual buffer clearing without <limits>
 */
void clearInputStream() {
    // Clear error flags
    cin.clear();
    // Ignore remaining input until newline (manual approach without limits)
    cin.ignore(1000, '\n');  // Ignore up to 1000 characters or until newline
}

/**
 * Validates user input for positive numbers
 * Uses manual validation without <limits>
 */
double getPositiveInput(const string& t_prompt) {
    double value;
    bool valid = false;
    
    while (!valid) {
        cout << t_prompt;
        cin >> value;
        
        if (cin.fail()) {
            cout << "Invalid input. Please enter a number." << endl;
            clearInputStream();
        } else if (value < 0) {
            cout << "Value must be positive." << endl;
        } else {
            valid = true;
        }
    }
    
    return value;
}

/**
 * Validates integer input for number of years
 */
int getPositiveIntInput(const string& t_prompt) {
    int value;
    bool valid = false;
    
    while (!valid) {
        cout << t_prompt;
        cin >> value;
        
        if (cin.fail()) {
            cout << "Invalid input. Please enter a number." << endl;
            clearInputStream();
        } else if (value <= 0) {
            cout << "Value must be positive." << endl;
        } else {
            valid = true;
        }
    }
    
    return value;
}

/**
 * Displays application header
 */
void displayHeader() {
    cout << "========================================" << endl;
    cout << "    AIRGEAD BANKING INVESTMENT APP" << endl;
    cout << "========================================" << endl;
    cout << "  Learn about compound interest and" << endl;
    cout << "  the power of regular investing!" << endl;
    cout << "========================================" << endl;
    cout << endl;
}

/**
 * Runs a single investment simulation
 * Uses raw pointer with manual memory management
 */
void runSimulation() {
    displayHeader();
    
    // Gather user input
    double initialInvestment = getPositiveInput("Initial Investment Amount: $");
    double monthlyDeposit = getPositiveInput("Monthly Deposit: $");
    double annualInterest = getPositiveInput("Annual Interest (Compounded): ");
    int numYears = getPositiveIntInput("Number of Years: ");
    
    // Display wait message
    cout << "\nPress any key to continue...";
    cin.get();
    clearInputStream();
    cout << endl;
    
    // Create investment calculator using raw pointer (manual memory management)
    InvestmentCalculator* calculator = new InvestmentCalculator(
        initialInvestment, monthlyDeposit, annualInterest, numYears
    );
    
    // Display both investment scenarios
    calculator->calculateWithoutMonthlyDeposits();
    calculator->calculateWithMonthlyDeposits();
    
    // Ask if user wants detailed monthly breakdown
    cout << "\nDo you want to see a detailed monthly breakdown? (y/n): ";
    char response;
    cin >> response;
    
    if (response == 'y' || response == 'Y') {
        calculator->displayDetailedMonthlyBreakdown();
    }
    
    // Clean up memory manually
    delete calculator;
    
    // Ask if user wants to run another simulation
    cout << "\nDo you want to run another simulation? (y/n): ";
    char rerun;
    cin >> rerun;
    
    if (rerun == 'y' || rerun == 'Y') {
        runSimulation();  // Recursive call to run again
    } else {
        cout << "\n========================================" << endl;
        cout << "  Thank you for using Airgead Banking!" << endl;
        cout << "  Remember: Start early, invest regularly!" << endl;
        cout << "========================================" << endl;
    }
}

/**
 * Main program driver - minimal code
 */
int main() {
    try {
        runSimulation();
    } catch (const std::exception& t_error) {
        cout << "\nError: " << t_error.what() << endl;
        cout << "Please restart the application with valid inputs." << endl;
        return 1;
    }
    
    return 0;
}
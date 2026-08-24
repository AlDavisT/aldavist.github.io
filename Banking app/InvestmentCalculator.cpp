#include "InvestmentCalculator.h"
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

/**
 * Constructor initializes all investment parameters
 * 
 * @param t_initialInvestment Starting investment amount
 * @param t_monthlyDeposit Amount deposited each month
 * @param t_annualInterest Annual interest rate as percentage
 * @param t_numYears Duration of investment in years
 */
InvestmentCalculator::InvestmentCalculator(double t_initialInvestment, 
                                         double t_monthlyDeposit, 
                                         double t_annualInterest, 
                                         int t_numYears)
    : m_initialInvestment(t_initialInvestment),
      m_monthlyDeposit(t_monthlyDeposit),
      m_annualInterest(t_annualInterest),
      m_numYears(t_numYears) {
    // Validate inputs
    if (t_initialInvestment < 0 || t_monthlyDeposit < 0 || 
        t_annualInterest < 0 || t_numYears <= 0) {
        throw std::invalid_argument("Invalid investment parameters");
    }
}

/**
 * Getter for initial investment
 */
double InvestmentCalculator::getInitialInvestment() const {
    return m_initialInvestment;
}

/**
 * Getter for monthly deposit
 */
double InvestmentCalculator::getMonthlyDeposit() const {
    return m_monthlyDeposit;
}

/**
 * Getter for annual interest rate
 */
double InvestmentCalculator::getAnnualInterest() const {
    return m_annualInterest;
}

/**
 * Getter for number of years
 */
int InvestmentCalculator::getNumYears() const {
    return m_numYears;
}

/**
 * Helper to calculate monthly interest rate
 */
double InvestmentCalculator::getMonthlyRate() const {
    return (m_annualInterest / 100.0) / 12.0;
}

/**
 * Calculates and displays year-end balances without monthly deposits
 * Demonstrates compound interest with initial investment only
 */
void InvestmentCalculator::calculateWithoutMonthlyDeposits() const {
    double balance = m_initialInvestment;
    double monthlyRate = getMonthlyRate();
    int totalMonths = m_numYears * 12;
    
    cout << "\n========================================" << endl;
    cout << "  YEAR-END BALANCES (Without Deposits)" << endl;
    cout << "========================================" << endl;
    cout << fixed << setprecision(2);
    cout << "Year | Year End Balance | Earned Interest" << endl;
    cout << "----------------------------------------" << endl;
    
    double yearlyInterest = 0.0;
    
    for (int month = 1; month <= totalMonths; ++month) {
        double interest = balance * monthlyRate;
        balance += interest;
        yearlyInterest += interest;
        
        // Display at end of each year
        if (month % 12 == 0) {
            int year = month / 12;
            cout << setw(4) << year << " | "
                    << setw(16) << balance << " | "
                    << setw(15) << yearlyInterest << endl;
            yearlyInterest = 0.0;
        }
    }
}

/**
 * Calculates and displays year-end balances with monthly deposits
 * Demonstrates compound interest with regular contributions
 */
void InvestmentCalculator::calculateWithMonthlyDeposits() const {
    double balance = m_initialInvestment;
    double monthlyRate = getMonthlyRate();
    int totalMonths = m_numYears * 12;
    
    cout << "\n========================================" << endl;
    cout << "   YEAR-END BALANCES (With Deposits)" << endl;
    cout << "========================================" << endl;
    cout << fixed << setprecision(2);
    cout << "Year | Year End Balance | Earned Interest" << endl;
    cout << "----------------------------------------" << endl;
    
    double yearlyInterest = 0.0;
    
    for (int month = 1; month <= totalMonths; ++month) {
        // Add monthly deposit
        balance += m_monthlyDeposit;
        
        // Calculate monthly interest
        double interest = balance * monthlyRate;
        balance += interest;
        yearlyInterest += interest;
        
        // Display at end of each year
        if (month % 12 == 0) {
            int year = month / 12;
            cout << setw(4) << year << " | "
                    << setw(16) << balance << " | "
                    << setw(15) << yearlyInterest << endl;
            yearlyInterest = 0.0;
        }
    }
}

/**
 * Displays detailed monthly breakdown for educational purposes
 * Shows each month's opening amount, deposit, total, interest, and closing balance
 */
void InvestmentCalculator::displayDetailedMonthlyBreakdown() const {
    double balance = m_initialInvestment;
    double monthlyRate = getMonthlyRate();
    int totalMonths = m_numYears * 12;
    
    cout << "\n========================================" << endl;
    cout << "      DETAILED MONTHLY BREAKDOWN" << endl;
    cout << "========================================" << endl;
    cout << fixed << setprecision(2);
    cout << "Month | Opening  | Deposited | Total   | Interest | Closing" << endl;
    cout << "      | Amount   | Amount    | Amount  | Earned   | Balance" << endl;
    cout << "------------------------------------------------------------" << endl;
    
    for (int month = 1; month <= totalMonths; ++month) {
        double openingAmount = balance;
        double totalAmount = balance + m_monthlyDeposit;
        double interest = totalAmount * monthlyRate;
        double closingBalance = totalAmount + interest;
        
        cout << setw(5) << month << " | "
                << setw(8) << openingAmount << " | "
                << setw(10) << m_monthlyDeposit << " | "
                << setw(8) << totalAmount << " | "
                << setw(9) << interest << " | "
                << setw(8) << closingBalance << endl;
        
        balance = closingBalance;
    }
}

/**
 * Generates vector of monthly data for potential export
 */
vector<InvestmentCalculator::MonthlyData> InvestmentCalculator::getMonthlyData() const {
    vector<MonthlyData> data;
    double balance = m_initialInvestment;
    double monthlyRate = getMonthlyRate();
    int totalMonths = m_numYears * 12;
    
    for (int month = 1; month <= totalMonths; ++month) {
        MonthlyData entry;
        entry.month = month;
        entry.openingAmount = balance;
        entry.depositedAmount = m_monthlyDeposit;
        entry.totalAmount = balance + m_monthlyDeposit;
        entry.interest = entry.totalAmount * monthlyRate;
        entry.closingBalance = entry.totalAmount + entry.interest;
        data.push_back(entry);
        balance = entry.closingBalance;
    }
    
    return data;
}
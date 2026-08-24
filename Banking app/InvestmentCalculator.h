#ifndef AIRGEAD_INVESTMENTCALCULATOR_H_
#define AIRGEAD_INVESTMENTCALCULATOR_H_

#include <vector>
#include <string>
using namespace std;

/**
 * InvestmentCalculator class handles all investment calculations and reporting
 * for the Airgead Banking application.
 */
class InvestmentCalculator {
private:
    // Member variables with m_ prefix for private data
    double m_initialInvestment;
    double m_monthlyDeposit;
    double m_annualInterest;
    int m_numYears;
    
    // Helper function to calculate monthly interest rate
    double getMonthlyRate() const;

public:
    // Constructor with t_ prefix for parameters
    InvestmentCalculator(double t_initialInvestment, 
                        double t_monthlyDeposit, 
                        double t_annualInterest, 
                        int t_numYears);
    
    // Getter methods
    double getInitialInvestment() const;
    double getMonthlyDeposit() const;
    double getAnnualInterest() const;
    int getNumYears() const;
    
    // Calculation methods
    void calculateWithoutMonthlyDeposits() const;
    void calculateWithMonthlyDeposits() const;
    void displayDetailedMonthlyBreakdown() const;
    
    // Data structure for monthly results
    struct MonthlyData {
        int month;
        double openingAmount;
        double depositedAmount;
        double totalAmount;
        double interest;
        double closingBalance;
    };
    
    // Returns all monthly data for potential export/analysis
    vector<MonthlyData> getMonthlyData() const;
};

#endif // AIRGEAD_INVESTMENTCALCULATOR_H_
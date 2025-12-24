#ifndef CLAIM_H
#define CLAIM_H

#include <string>
#include <ctime>
#include <sstream>
#include <iomanip>

class Claim {
protected:
    static int claim_id_counter;
    std::string claim_id;
    std::string patient_name;
    std::string policy_number;
    double claim_amount;
    double approved_amount;
    std::string date_of_service;
    std::string submission_date;
    std::string status;

    std::string getCurrentDateTime() {
        time_t now = time(0);
        struct tm timeinfo;
        char buffer[80];
#ifdef _WIN32
        localtime_s(&timeinfo, &now);
#else
        localtime_r(&now, &timeinfo);
#endif
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
        return std::string(buffer);
    }

public:
    Claim(const std::string& patient_name, const std::string& policy_number, 
          double claim_amount, const std::string& date_of_service);
    
    virtual ~Claim() = default;
    
    // Pure virtual functions for polymorphism
    virtual double calculateApproval() = 0;
    virtual std::string getClaimType() const = 0;
    
    // Virtual function that can be overridden
    virtual void processClaim();
    
    // Getters
    std::string getClaimId() const { return claim_id; }
    std::string getPatientName() const { return patient_name; }
    std::string getPolicyNumber() const { return policy_number; }
    double getClaimAmount() const { return claim_amount; }
    double getApprovedAmount() const { return approved_amount; }
    std::string getDateOfService() const { return date_of_service; }
    std::string getSubmissionDate() const { return submission_date; }
    std::string getStatus() const { return status; }
    
    // Virtual function for saving to file
    virtual std::string toFileString() const;
    
    // Display function
    friend std::ostream& operator<<(std::ostream& os, const Claim& claim);
};

#endif // CLAIM_H


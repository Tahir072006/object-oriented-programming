#ifndef DENTAL_CLAIM_H
#define DENTAL_CLAIM_H

#include "Claim.h"

class DentalClaim : public Claim {
private:
    std::string dental_procedure;
    double coverage_percentage;

public:
    DentalClaim(const std::string& patient_name, const std::string& policy_number,
                double claim_amount, const std::string& date_of_service,
                const std::string& dental_procedure = "Cleaning");
    
    double calculateApproval() override;
    std::string getClaimType() const override { return "Dental"; }
    std::string toFileString() const override;
};

#endif // DENTAL_CLAIM_H


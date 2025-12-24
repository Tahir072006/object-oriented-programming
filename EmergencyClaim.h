#ifndef EMERGENCY_CLAIM_H
#define EMERGENCY_CLAIM_H

#include "Claim.h"

class EmergencyClaim : public Claim {
private:
    std::string emergency_type;
    double coverage_percentage;

public:
    EmergencyClaim(const std::string& patient_name, const std::string& policy_number,
                   double claim_amount, const std::string& date_of_service,
                   const std::string& emergency_type = "General Emergency");
    
    double calculateApproval() override;
    std::string getClaimType() const override { return "Emergency"; }
    std::string toFileString() const override;
};

#endif // EMERGENCY_CLAIM_H


#ifndef MEDICAL_CLAIM_H
#define MEDICAL_CLAIM_H

#include "Claim.h"

class MedicalClaim : public Claim {
private:
    std::string procedure_type;
    double coverage_percentage;

public:
    MedicalClaim(const std::string& patient_name, const std::string& policy_number,
                 double claim_amount, const std::string& date_of_service,
                 const std::string& procedure_type = "General");
    
    double calculateApproval() override;
    std::string getClaimType() const override { return "Medical"; }
    std::string toFileString() const override;
};

#endif // MEDICAL_CLAIM_H


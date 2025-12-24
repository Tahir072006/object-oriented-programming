#ifndef VISION_CLAIM_H
#define VISION_CLAIM_H

#include "Claim.h"

class VisionClaim : public Claim {
private:
    std::string vision_service;
    double coverage_percentage;

public:
    VisionClaim(const std::string& patient_name, const std::string& policy_number,
                double claim_amount, const std::string& date_of_service,
                const std::string& vision_service = "Eye Exam");
    
    double calculateApproval() override;
    std::string getClaimType() const override { return "Vision"; }
    std::string toFileString() const override;
};

#endif // VISION_CLAIM_H


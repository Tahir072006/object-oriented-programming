#include "Claim.h"
#include <iostream>
#include <iomanip>

int Claim::claim_id_counter = 1000;

Claim::Claim(const std::string& patient_name, const std::string& policy_number,
             double claim_amount, const std::string& date_of_service)
    : patient_name(patient_name), policy_number(policy_number),
      claim_amount(claim_amount), date_of_service(date_of_service),
      approved_amount(0.0), status("Pending") {
    claim_id_counter++;
    claim_id = "CLM" + std::to_string(claim_id_counter);
    submission_date = getCurrentDateTime();
}

void Claim::processClaim() {
    approved_amount = calculateApproval();
    if (approved_amount > 0) {
        status = "Approved";
    } else {
        status = "Rejected";
    }
}

std::string Claim::toFileString() const {
    std::ostringstream oss;
    oss << claim_id << "|" << getClaimType() << "|" << patient_name << "|"
        << policy_number << "|" << std::fixed << std::setprecision(2) << claim_amount << "|"
        << approved_amount << "|" << date_of_service << "|" << submission_date << "|" << status;
    return oss.str();
}

std::ostream& operator<<(std::ostream& os, const Claim& claim) {
    os << "Claim ID: " << claim.claim_id << " | Type: " << claim.getClaimType()
       << " | Patient: " << claim.patient_name << " | Amount: $" 
       << std::fixed << std::setprecision(2) << claim.claim_amount
       << " | Status: " << claim.status;
    return os;
}


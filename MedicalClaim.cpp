#include "MedicalClaim.h"
#include <algorithm>
#include <sstream>
#include <iomanip>

MedicalClaim::MedicalClaim(const std::string& patient_name, const std::string& policy_number,
                           double claim_amount, const std::string& date_of_service,
                           const std::string& procedure_type)
    : Claim(patient_name, policy_number, claim_amount, date_of_service),
      procedure_type(procedure_type), coverage_percentage(80.0) {}

double MedicalClaim::calculateApproval() {
    // Medical claims: 80% coverage, max $50,000
    double approved = std::min(claim_amount * (coverage_percentage / 100.0), 50000.0);
    return std::round(approved * 100.0) / 100.0; // Round to 2 decimal places
}

std::string MedicalClaim::toFileString() const {
    std::ostringstream oss;
    oss << Claim::toFileString() << "|" << procedure_type;
    return oss.str();
}


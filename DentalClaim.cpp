#include "DentalClaim.h"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>

DentalClaim::DentalClaim(const std::string& patient_name, const std::string& policy_number,
                         double claim_amount, const std::string& date_of_service,
                         const std::string& dental_procedure)
    : Claim(patient_name, policy_number, claim_amount, date_of_service),
      dental_procedure(dental_procedure), coverage_percentage(70.0) {}

double DentalClaim::calculateApproval() {
    // Dental claims: 70% coverage, max $10,000
    double approved = std::min(claim_amount * (coverage_percentage / 100.0), 10000.0);
    return std::round(approved * 100.0) / 100.0; // Round to 2 decimal places
}

std::string DentalClaim::toFileString() const {
    std::ostringstream oss;
    oss << Claim::toFileString() << "|" << dental_procedure;
    return oss.str();
}


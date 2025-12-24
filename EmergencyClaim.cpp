#include "EmergencyClaim.h"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>

EmergencyClaim::EmergencyClaim(const std::string& patient_name, const std::string& policy_number,
                                double claim_amount, const std::string& date_of_service,
                                const std::string& emergency_type)
    : Claim(patient_name, policy_number, claim_amount, date_of_service),
      emergency_type(emergency_type), coverage_percentage(90.0) {}

double EmergencyClaim::calculateApproval() {
    // Emergency claims: 90% coverage, max $100,000
    double approved = std::min(claim_amount * (coverage_percentage / 100.0), 100000.0);
    return std::round(approved * 100.0) / 100.0; // Round to 2 decimal places
}

std::string EmergencyClaim::toFileString() const {
    std::ostringstream oss;
    oss << Claim::toFileString() << "|" << emergency_type;
    return oss.str();
}


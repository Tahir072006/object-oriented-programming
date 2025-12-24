#include "VisionClaim.h"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>

VisionClaim::VisionClaim(const std::string& patient_name, const std::string& policy_number,
                         double claim_amount, const std::string& date_of_service,
                         const std::string& vision_service)
    : Claim(patient_name, policy_number, claim_amount, date_of_service),
      vision_service(vision_service), coverage_percentage(60.0) {}

double VisionClaim::calculateApproval() {
    // Vision claims: 60% coverage, max $2,000
    double approved = std::min(claim_amount * (coverage_percentage / 100.0), 2000.0);
    return std::round(approved * 100.0) / 100.0; // Round to 2 decimal places
}

std::string VisionClaim::toFileString() const {
    std::ostringstream oss;
    oss << Claim::toFileString() << "|" << vision_service;
    return oss.str();
}


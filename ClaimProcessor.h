#ifndef CLAIM_PROCESSOR_H
#define CLAIM_PROCESSOR_H

#include "Claim.h"
#include "MedicalClaim.h"
#include "DentalClaim.h"
#include "VisionClaim.h"
#include "EmergencyClaim.h"
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <memory>

struct ClaimData {
    std::string claim_id;
    std::string claim_type;
    std::string patient_name;
    std::string policy_number;
    double claim_amount;
    double approved_amount;
    std::string date_of_service;
    std::string submission_date;
    std::string status;
    std::string additional_info;
};

class ClaimProcessor {
private:
    std::string data_file;
    std::vector<std::unique_ptr<Claim>> claims;
    std::vector<ClaimData> loaded_claims;

    void parseLine(const std::string& line, ClaimData& data);
    std::unique_ptr<Claim> createClaimFromData(const ClaimData& data);

public:
    ClaimProcessor(const std::string& data_file = "claims_data.txt");
    ~ClaimProcessor() = default;

    void addClaim(std::unique_ptr<Claim> claim);
    bool saveClaims();
    bool loadClaims();
    
    std::vector<ClaimData> getAllClaims() const { return loaded_claims; }
    ClaimData* getClaimById(const std::string& claim_id);
    std::vector<ClaimData> getClaimsByStatus(const std::string& status) const;
    std::vector<ClaimData> getClaimsByType(const std::string& claim_type) const;
    
    void displayAllClaims() const;
    void displayStatistics() const;
    
    size_t getClaimCount() const { return loaded_claims.size(); }
};

#endif // CLAIM_PROCESSOR_H


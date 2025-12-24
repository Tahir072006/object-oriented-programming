#include "ClaimProcessor.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <map>

ClaimProcessor::ClaimProcessor(const std::string& data_file) : data_file(data_file) {
    loadClaims();
}

void ClaimProcessor::addClaim(std::unique_ptr<Claim> claim) {
    claim->processClaim();
    claims.push_back(std::move(claim));
    saveClaims();
    loadClaims(); // Reload to sync
}

void ClaimProcessor::parseLine(const std::string& line, ClaimData& data) {
    std::istringstream iss(line);
    std::string token;
    std::vector<std::string> tokens;
    
    while (std::getline(iss, token, '|')) {
        tokens.push_back(token);
    }
    
    if (tokens.size() >= 9) {
        data.claim_id = tokens[0];
        data.claim_type = tokens[1];
        data.patient_name = tokens[2];
        data.policy_number = tokens[3];
        data.claim_amount = std::stod(tokens[4]);
        data.approved_amount = std::stod(tokens[5]);
        data.date_of_service = tokens[6];
        data.submission_date = tokens[7];
        data.status = tokens[8];
        if (tokens.size() > 9) {
            data.additional_info = tokens[9];
        }
    }
}

std::unique_ptr<Claim> ClaimProcessor::createClaimFromData(const ClaimData& data) {
    if (data.claim_type == "Medical") {
        return std::make_unique<MedicalClaim>(data.patient_name, data.policy_number,
                                              data.claim_amount, data.date_of_service,
                                              data.additional_info);
    } else if (data.claim_type == "Dental") {
        return std::make_unique<DentalClaim>(data.patient_name, data.policy_number,
                                             data.claim_amount, data.date_of_service,
                                             data.additional_info);
    } else if (data.claim_type == "Vision") {
        return std::make_unique<VisionClaim>(data.patient_name, data.policy_number,
                                             data.claim_amount, data.date_of_service,
                                             data.additional_info);
    } else if (data.claim_type == "Emergency") {
        return std::make_unique<EmergencyClaim>(data.patient_name, data.policy_number,
                                                data.claim_amount, data.date_of_service,
                                                data.additional_info);
    }
    return nullptr;
}

bool ClaimProcessor::saveClaims() {
    std::ofstream file(data_file);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for writing: " << data_file << std::endl;
        return false;
    }
    
    for (const auto& claim : claims) {
        file << claim->toFileString() << std::endl;
    }
    
    file.close();
    return true;
}

bool ClaimProcessor::loadClaims() {
    loaded_claims.clear();
    std::ifstream file(data_file);
    
    if (!file.is_open()) {
        // File doesn't exist yet, that's okay
        return true;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            ClaimData data;
            parseLine(line, data);
            loaded_claims.push_back(data);
        }
    }
    
    file.close();
    return true;
}

ClaimData* ClaimProcessor::getClaimById(const std::string& claim_id) {
    for (auto& claim : loaded_claims) {
        if (claim.claim_id == claim_id) {
            return &claim;
        }
    }
    return nullptr;
}

std::vector<ClaimData> ClaimProcessor::getClaimsByStatus(const std::string& status) const {
    std::vector<ClaimData> result;
    for (const auto& claim : loaded_claims) {
        if (claim.status == status) {
            result.push_back(claim);
        }
    }
    return result;
}

std::vector<ClaimData> ClaimProcessor::getClaimsByType(const std::string& claim_type) const {
    std::vector<ClaimData> result;
    for (const auto& claim : loaded_claims) {
        if (claim.claim_type == claim_type) {
            result.push_back(claim);
        }
    }
    return result;
}

void ClaimProcessor::displayAllClaims() const {
    if (loaded_claims.empty()) {
        std::cout << "\nNo claims found." << std::endl;
        return;
    }
    
    std::cout << "\n" << std::string(100, '=') << std::endl;
    std::cout << std::left << std::setw(12) << "Claim ID"
              << std::setw(12) << "Type"
              << std::setw(20) << "Patient Name"
              << std::setw(12) << "Amount"
              << std::setw(12) << "Approved"
              << std::setw(12) << "Status" << std::endl;
    std::cout << std::string(100, '=') << std::endl;
    
    for (const auto& claim : loaded_claims) {
        std::cout << std::left << std::setw(12) << claim.claim_id
                  << std::setw(12) << claim.claim_type
                  << std::setw(20) << claim.patient_name
                  << "$" << std::fixed << std::setprecision(2) << std::setw(11) << claim.claim_amount
                  << "$" << std::setw(11) << claim.approved_amount
                  << std::setw(12) << claim.status << std::endl;
    }
    
    std::cout << std::string(100, '=') << std::endl;
}

void ClaimProcessor::displayStatistics() const {
    if (loaded_claims.empty()) {
        std::cout << "\nNo claims to display statistics." << std::endl;
        return;
    }
    
    double total_amount = 0.0;
    double total_approved = 0.0;
    std::map<std::string, int> by_type;
    std::map<std::string, int> by_status;
    
    for (const auto& claim : loaded_claims) {
        total_amount += claim.claim_amount;
        total_approved += claim.approved_amount;
        by_type[claim.claim_type]++;
        by_status[claim.status]++;
    }
    
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "CLAIM STATISTICS" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    std::cout << "Total Claims: " << loaded_claims.size() << std::endl;
    std::cout << "Total Claim Amount: $" << std::fixed << std::setprecision(2) << total_amount << std::endl;
    std::cout << "Total Approved Amount: $" << total_approved << std::endl;
    
    std::cout << "\nClaims by Type:" << std::endl;
    for (const auto& pair : by_type) {
        std::cout << "  " << pair.first << ": " << pair.second << std::endl;
    }
    
    std::cout << "\nClaims by Status:" << std::endl;
    for (const auto& pair : by_status) {
        std::cout << "  " << pair.first << ": " << pair.second << std::endl;
    }
    std::cout << std::string(60, '=') << std::endl;
}


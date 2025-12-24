#include <iostream>
#include <iomanip>
#include "ClaimProcessor.h"
#include "MedicalClaim.h"
#include "DentalClaim.h"
#include "VisionClaim.h"
#include "EmergencyClaim.h"

void runDemo() {
    std::cout << std::string(80, '=') << std::endl;
    std::cout << "HEALTH INSURANCE CLAIM PROCESSING SYSTEM - DEMONSTRATION" << std::endl;
    std::cout << std::string(80, '=') << std::endl;
    
    // Initialize processor
    ClaimProcessor processor("demo_claims_data.txt");
    
    std::cout << "\n1. CREATING SAMPLE CLAIMS" << std::endl;
    std::cout << std::string(80, '-') << std::endl;
    
    // Create sample claims
    processor.addClaim(std::make_unique<MedicalClaim>("John Doe", "POL001", 5000, "2024-01-15", "Surgery"));
    processor.addClaim(std::make_unique<DentalClaim>("Jane Smith", "POL002", 1500, "2024-01-20", "Root Canal"));
    processor.addClaim(std::make_unique<VisionClaim>("Bob Johnson", "POL003", 500, "2024-01-25", "Eye Exam & Glasses"));
    processor.addClaim(std::make_unique<EmergencyClaim>("Alice Williams", "POL004", 15000, "2024-02-01", "Accident"));
    processor.addClaim(std::make_unique<MedicalClaim>("Charlie Brown", "POL005", 8000, "2024-02-10", "Hospital Stay"));
    processor.addClaim(std::make_unique<DentalClaim>("Diana Prince", "POL006", 800, "2024-02-15", "Cleaning"));
    processor.addClaim(std::make_unique<VisionClaim>("Edward Norton", "POL007", 1200, "2024-02-20", "Contact Lenses"));
    
    std::cout << "✓ Created 7 sample claims" << std::endl;
    
    std::cout << "\n2. VIEWING ALL CLAIMS" << std::endl;
    std::cout << std::string(80, '-') << std::endl;
    processor.displayAllClaims();
    
    std::cout << "\n3. VIEWING STATISTICS" << std::endl;
    std::cout << std::string(80, '-') << std::endl;
    processor.displayStatistics();
    
    std::cout << "\n4. SEARCHING FOR SPECIFIC CLAIM" << std::endl;
    std::cout << std::string(80, '-') << std::endl;
    auto all_claims = processor.getAllClaims();
    if (!all_claims.empty()) {
        std::string claim_id = all_claims[0].claim_id;
        ClaimData* found_claim = processor.getClaimById(claim_id);
        if (found_claim) {
            std::cout << "Found Claim ID: " << found_claim->claim_id << std::endl;
            std::cout << "  Type: " << found_claim->claim_type << std::endl;
            std::cout << "  Patient: " << found_claim->patient_name << std::endl;
            std::cout << "  Amount: $" << std::fixed << std::setprecision(2) << found_claim->claim_amount << std::endl;
            std::cout << "  Approved: $" << found_claim->approved_amount << std::endl;
        }
    }
    
    std::cout << "\n5. FILTERING CLAIMS BY TYPE" << std::endl;
    std::cout << std::string(80, '-') << std::endl;
    auto medical_claims = processor.getClaimsByType("Medical");
    std::cout << "Medical Claims: " << medical_claims.size() << std::endl;
    
    std::cout << "\n6. FILTERING CLAIMS BY STATUS" << std::endl;
    std::cout << std::string(80, '-') << std::endl;
    auto approved_claims = processor.getClaimsByStatus("Approved");
    std::cout << "Approved Claims: " << approved_claims.size() << std::endl;
    
    std::cout << "\n" << std::string(80, '=') << std::endl;
    std::cout << "DEMONSTRATION COMPLETE" << std::endl;
    std::cout << std::string(80, '=') << std::endl;
    std::cout << "\nData saved to: demo_claims_data.txt" << std::endl;
    std::cout << "You can view the text file to see the stored data structure." << std::endl;
}

int main() {
    runDemo();
    return 0;
}


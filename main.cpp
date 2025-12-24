#include <iostream>
#include <string>
#include <limits>
#include "ClaimProcessor.h"
#include "MedicalClaim.h"
#include "DentalClaim.h"
#include "VisionClaim.h"
#include "EmergencyClaim.h"

void displayMenu() {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "    HEALTH INSURANCE CLAIM PROCESSING SYSTEM" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    std::cout << "1. Submit New Claim" << std::endl;
    std::cout << "2. View All Claims" << std::endl;
    std::cout << "3. View Claim by ID" << std::endl;
    std::cout << "4. View Claims by Status" << std::endl;
    std::cout << "5. View Claims by Type" << std::endl;
    std::cout << "6. View Statistics" << std::endl;
    std::cout << "7. Exit" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
}

void submitClaim(ClaimProcessor& processor) {
    std::cout << "\n--- Submit New Claim ---" << std::endl;
    std::cout << "\nSelect Claim Type:" << std::endl;
    std::cout << "1. Medical Claim" << std::endl;
    std::cout << "2. Dental Claim" << std::endl;
    std::cout << "3. Vision Claim" << std::endl;
    std::cout << "4. Emergency Claim" << std::endl;
    
    int choice;
    std::cout << "\nEnter choice (1-4): ";
    std::cin >> choice;
    std::cin.ignore();
    
    if (choice < 1 || choice > 4) {
        std::cout << "Invalid choice!" << std::endl;
        return;
    }
    
    std::string patient_name, policy_number, date_of_service, additional_info;
    double claim_amount;
    
    std::cout << "Enter patient name: ";
    std::getline(std::cin, patient_name);
    
    std::cout << "Enter policy number: ";
    std::getline(std::cin, policy_number);
    
    std::cout << "Enter claim amount: $";
    std::cin >> claim_amount;
    std::cin.ignore();
    
    std::cout << "Enter date of service (YYYY-MM-DD): ";
    std::getline(std::cin, date_of_service);
    
    std::unique_ptr<Claim> claim;
    
    if (choice == 1) {
        std::cout << "Enter procedure type (default: General): ";
        std::getline(std::cin, additional_info);
        if (additional_info.empty()) additional_info = "General";
        claim = std::make_unique<MedicalClaim>(patient_name, policy_number, 
                                               claim_amount, date_of_service, additional_info);
    } else if (choice == 2) {
        std::cout << "Enter dental procedure (default: Cleaning): ";
        std::getline(std::cin, additional_info);
        if (additional_info.empty()) additional_info = "Cleaning";
        claim = std::make_unique<DentalClaim>(patient_name, policy_number,
                                              claim_amount, date_of_service, additional_info);
    } else if (choice == 3) {
        std::cout << "Enter vision service (default: Eye Exam): ";
        std::getline(std::cin, additional_info);
        if (additional_info.empty()) additional_info = "Eye Exam";
        claim = std::make_unique<VisionClaim>(patient_name, policy_number,
                                              claim_amount, date_of_service, additional_info);
    } else if (choice == 4) {
        std::cout << "Enter emergency type (default: General Emergency): ";
        std::getline(std::cin, additional_info);
        if (additional_info.empty()) additional_info = "General Emergency";
        claim = std::make_unique<EmergencyClaim>(patient_name, policy_number,
                                                 claim_amount, date_of_service, additional_info);
    }
    
    if (claim) {
        processor.addClaim(std::move(claim));
        std::cout << "\n✓ Claim submitted successfully!" << std::endl;
        std::cout << "Claim ID: " << processor.getAllClaims().back().claim_id << std::endl;
        std::cout << "Status: " << processor.getAllClaims().back().status << std::endl;
        std::cout << "Approved Amount: $" << std::fixed << std::setprecision(2) 
                  << processor.getAllClaims().back().approved_amount << std::endl;
    }
}

void viewClaimById(ClaimProcessor& processor) {
    std::string claim_id;
    std::cout << "\nEnter Claim ID: ";
    std::cin >> claim_id;
    
    ClaimData* claim = processor.getClaimById(claim_id);
    
    if (claim) {
        std::cout << "\n" << std::string(60, '=') << std::endl;
        std::cout << "CLAIM DETAILS" << std::endl;
        std::cout << std::string(60, '=') << std::endl;
        std::cout << "Claim ID: " << claim->claim_id << std::endl;
        std::cout << "Claim Type: " << claim->claim_type << std::endl;
        std::cout << "Patient Name: " << claim->patient_name << std::endl;
        std::cout << "Policy Number: " << claim->policy_number << std::endl;
        std::cout << "Claim Amount: $" << std::fixed << std::setprecision(2) 
                  << claim->claim_amount << std::endl;
        std::cout << "Approved Amount: $" << claim->approved_amount << std::endl;
        std::cout << "Date of Service: " << claim->date_of_service << std::endl;
        std::cout << "Submission Date: " << claim->submission_date << std::endl;
        std::cout << "Status: " << claim->status << std::endl;
        if (!claim->additional_info.empty()) {
            std::cout << "Additional Info: " << claim->additional_info << std::endl;
        }
        std::cout << std::string(60, '=') << std::endl;
    } else {
        std::cout << "\nClaim with ID " << claim_id << " not found." << std::endl;
    }
}

void viewClaimsByStatus(ClaimProcessor& processor) {
    std::cout << "\nSelect Status:" << std::endl;
    std::cout << "1. Pending" << std::endl;
    std::cout << "2. Approved" << std::endl;
    std::cout << "3. Rejected" << std::endl;
    
    int choice;
    std::cout << "\nEnter choice (1-3): ";
    std::cin >> choice;
    
    std::string status;
    if (choice == 1) status = "Pending";
    else if (choice == 2) status = "Approved";
    else if (choice == 3) status = "Rejected";
    else {
        std::cout << "Invalid choice!" << std::endl;
        return;
    }
    
    auto claims = processor.getClaimsByStatus(status);
    if (!claims.empty()) {
        std::cout << "\n--- Claims with Status: " << status << " ---" << std::endl;
        processor.displayAllClaims();
    } else {
        std::cout << "\nNo claims found with status: " << status << std::endl;
    }
}

void viewClaimsByType(ClaimProcessor& processor) {
    std::cout << "\nSelect Claim Type:" << std::endl;
    std::cout << "1. Medical" << std::endl;
    std::cout << "2. Dental" << std::endl;
    std::cout << "3. Vision" << std::endl;
    std::cout << "4. Emergency" << std::endl;
    
    int choice;
    std::cout << "\nEnter choice (1-4): ";
    std::cin >> choice;
    
    std::string claim_type;
    if (choice == 1) claim_type = "Medical";
    else if (choice == 2) claim_type = "Dental";
    else if (choice == 3) claim_type = "Vision";
    else if (choice == 4) claim_type = "Emergency";
    else {
        std::cout << "Invalid choice!" << std::endl;
        return;
    }
    
    auto claims = processor.getClaimsByType(claim_type);
    if (!claims.empty()) {
        std::cout << "\n--- " << claim_type << " Claims ---" << std::endl;
        processor.displayAllClaims();
    } else {
        std::cout << "\nNo " << claim_type << " claims found." << std::endl;
    }
}

int main() {
    ClaimProcessor processor;
    
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "    WELCOME TO HEALTH INSURANCE CLAIM PROCESSING SYSTEM" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    int choice;
    while (true) {
        displayMenu();
        std::cout << "\nEnter your choice (1-7): ";
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1:
                submitClaim(processor);
                break;
            case 2:
                processor.displayAllClaims();
                break;
            case 3:
                viewClaimById(processor);
                break;
            case 4:
                viewClaimsByStatus(processor);
                break;
            case 5:
                viewClaimsByType(processor);
                break;
            case 6:
                processor.displayStatistics();
                break;
            case 7:
                std::cout << "\nThank you for using Health Insurance Claim Processing System!" << std::endl;
                std::cout << "All data has been saved." << std::endl;
                return 0;
            default:
                std::cout << "\nInvalid choice! Please try again." << std::endl;
        }
        
        std::cout << "\nPress Enter to continue...";
        std::cin.get();
    }
    
    return 0;
}


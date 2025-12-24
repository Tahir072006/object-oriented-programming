# Health Insurance Claim Processing System (C++)

A comprehensive C++-based system for processing health insurance claims with polymorphism and file handling capabilities.

## Features

- **Polymorphism**: Different claim types (Medical, Dental, Vision, Emergency) with unique processing logic using virtual functions
- **File Handling**: Persistent storage of claims in text format
- **Claim Processing**: Automatic calculation of approved amounts based on claim type
- **Statistics**: View comprehensive statistics about all claims
- **Search & Filter**: Find claims by ID, status, or type

## Project Structure

```
health_insurance_claims_cpp/
├── Claim.h/cpp              # Base Claim class with virtual functions
├── MedicalClaim.h/cpp       # Medical claim type
├── DentalClaim.h/cpp        # Dental claim type
├── VisionClaim.h/cpp        # Vision claim type
├── EmergencyClaim.h/cpp     # Emergency claim type
├── ClaimProcessor.h/cpp     # File handling and claim management
├── main.cpp                 # Main application
├── Makefile                 # Build configuration
├── claims_data.txt          # Data file (auto-generated)
└── README.md               # This file
```

## Claim Types

1. **Medical Claim**: 80% coverage, max $50,000
2. **Dental Claim**: 70% coverage, max $10,000
3. **Vision Claim**: 60% coverage, max $2,000
4. **Emergency Claim**: 90% coverage, max $100,000

## Polymorphism Implementation

The system uses polymorphism through:
- **Virtual Functions**: Base class `Claim` with pure virtual functions `calculateApproval()` and `getClaimType()`
- **Derived Classes**: `MedicalClaim`, `DentalClaim`, `VisionClaim`, `EmergencyClaim`
- Each class implements `calculateApproval()` differently
- Common interface through `processClaim()` method
- Runtime polymorphism using base class pointers

## Compilation

### Linux/Mac (using Makefile):
```bash
make
```

### Windows (MinGW/MSYS):
```bash
make windows
```

### Manual Compilation:
```bash
g++ -std=c++14 -Wall -Wextra -O2 -o health_insurance_claims \
    main.cpp Claim.cpp MedicalClaim.cpp DentalClaim.cpp \
    VisionClaim.cpp EmergencyClaim.cpp ClaimProcessor.cpp
```

## Usage

Run the compiled executable:
```bash
./health_insurance_claims
```

Or on Windows:
```bash
health_insurance_claims.exe
```

### Menu Options

1. **Submit New Claim**: Create and process a new claim
2. **View All Claims**: Display all submitted claims
3. **View Claim by ID**: Search for a specific claim
4. **View Claims by Status**: Filter by Pending/Approved/Rejected
5. **View Claims by Type**: Filter by Medical/Dental/Vision/Emergency
6. **View Statistics**: See comprehensive statistics
7. **Exit**: Save and exit the application

## File Handling

- Claims are automatically saved to `claims_data.txt`
- Data persists between sessions
- Pipe-delimited format for easy parsing
- Format: `ClaimID|Type|Patient|Policy|Amount|Approved|Date|Submission|Status|AdditionalInfo`

## Example Usage

```
1. Submit a Medical Claim
   - Patient: John Doe
   - Policy: POL123456
   - Amount: $5,000
   - Procedure: Surgery

2. System automatically:
   - Generates unique Claim ID (CLM1001)
   - Calculates approved amount (80% = $4,000)
   - Updates status to "Approved"
   - Saves to file
```

## Technologies Used

- C++14 Standard
- Object-Oriented Programming (OOP)
- Polymorphism (Virtual Functions)
- File I/O (fstream)
- Smart Pointers (unique_ptr)
- STL Containers (vector, map, string)

## Requirements

- C++14 compatible compiler (GCC 5+, Clang 3.4+, MSVC 2015+)
- Make (optional, for using Makefile)

## Author

Mini Project - Health Insurance Claim Processing System

## License

This project is open source and available for educational purposes.


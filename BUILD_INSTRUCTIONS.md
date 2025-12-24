# Build Instructions

## Prerequisites
- C++14 compatible compiler (GCC 5+, Clang 3.4+, or MSVC 2015+)
- Make (optional, for using Makefile)

## Building on Linux/Mac

### Using Makefile:
```bash
cd health_insurance_claims_cpp
make
```

This will create the executable: `health_insurance_claims`

### Manual Compilation:
```bash
g++ -std=c++14 -Wall -Wextra -O2 -o health_insurance_claims \
    main.cpp Claim.cpp MedicalClaim.cpp DentalClaim.cpp \
    VisionClaim.cpp EmergencyClaim.cpp ClaimProcessor.cpp
```

## Building on Windows

### Using MinGW/MSYS with Makefile:
```bash
make windows
```

This will create: `health_insurance_claims.exe`

### Using Visual Studio:
1. Create a new C++ Console Application project
2. Add all .cpp and .h files to the project
3. Set C++ standard to C++14 or later
4. Build the project

### Manual Compilation (MinGW):
```bash
g++ -std=c++14 -Wall -Wextra -O2 -o health_insurance_claims.exe \
    main.cpp Claim.cpp MedicalClaim.cpp DentalClaim.cpp \
    VisionClaim.cpp VisionClaim.cpp EmergencyClaim.cpp ClaimProcessor.cpp
```

## Running the Program

### Main Application:
```bash
./health_insurance_claims        # Linux/Mac
health_insurance_claims.exe      # Windows
```

### Demo Script:
```bash
# Compile demo
g++ -std=c++14 -o test_demo test_demo.cpp Claim.cpp MedicalClaim.cpp \
    DentalClaim.cpp VisionClaim.cpp EmergencyClaim.cpp ClaimProcessor.cpp

# Run demo
./test_demo                     # Linux/Mac
test_demo.exe                   # Windows
```

## Cleaning Build Files

```bash
make clean
```

This removes:
- All .o object files
- The executable
- Data files (claims_data.txt)

## Troubleshooting

### Issue: "localtime_s was not declared"
- **Solution**: The code uses platform-specific time functions. On Windows, it uses `localtime_s`, on Linux/Mac it uses `localtime_r`. If you encounter issues, ensure you're using a C++14 compatible compiler.

### Issue: "undefined reference to..."
- **Solution**: Make sure all .cpp files are included in the compilation command.

### Issue: "cannot open file"
- **Solution**: Ensure you're running the program from the correct directory, or the data file will be created automatically.


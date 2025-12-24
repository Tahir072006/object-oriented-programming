# Makefile for Health Insurance Claim Processing System

CXX = g++
CXXFLAGS = -std=c++14 -Wall -Wextra -O2
TARGET = health_insurance_claims
SOURCES = main.cpp Claim.cpp MedicalClaim.cpp DentalClaim.cpp VisionClaim.cpp EmergencyClaim.cpp ClaimProcessor.cpp
OBJECTS = $(SOURCES:.cpp=.o)
HEADERS = Claim.h MedicalClaim.h DentalClaim.h VisionClaim.h EmergencyClaim.h ClaimProcessor.h

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files to object files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -f $(OBJECTS) $(TARGET) claims_data.txt

# Run the program
run: $(TARGET)
	./$(TARGET)

# For Windows (MinGW/MSYS)
windows:
	$(CXX) $(CXXFLAGS) -o $(TARGET).exe $(SOURCES)

.PHONY: all clean run windows


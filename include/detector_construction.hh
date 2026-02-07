#ifndef DETECTOR_CONSTRUCTION_HH
#define DETECTOR_CONSTRUCTION_HH

#include "G4VUserDetectorConstruction.hh"

class DetectorConstruction : public G4VUserDetectorConstruction {
public:
    DetectorConstruction();
     ~DetectorConstruction() override;

     G4VPhysicalVolume* Construct() override;
     G4VPhysicalVolume* ConstructDetector();
     void ConstructSDandField() override;

    private:
    G4LogicalVolume*  crystalLog;
    G4LogicalVolume* pmtLog;
    G4LogicalVolume* glassLog;
};

#endif

#include "sensitive_detector.hh"
#include "OpNoviceEventAction.hh"
#include "G4Step.hh"
#include "G4Track.hh"
#include "G4AnalysisManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4EventManager.hh"
#include "G4OpticalPhoton.hh"


CrystalSD::CrystalSD(const G4String& name) 
    : G4VSensitiveDetector(name), fEventAction(nullptr) {}

CrystalSD::~CrystalSD() {}

G4bool CrystalSD::ProcessHits(G4Step* step, G4TouchableHistory*) {
    G4Track* track = step->GetTrack();
    G4double edep = step->GetTotalEnergyDeposit();
    G4double steplength = step->GetStepLength();
    G4double tracklength = track->GetTrackLength();
    G4int pdgCode  = track->GetDefinition()->GetPDGEncoding();
    G4int parentID = track->GetParentID();



    auto analysis = G4AnalysisManager::Instance();
    G4int eventID = G4EventManager::GetEventManager()->GetConstCurrentEvent()->GetEventID();
    


    if (edep > 0.) { // if particles deposit energy
        if(fEventAction) fEventAction->AddEdep(edep);
     //Ignore optical photon's tracks length
        if (track->GetDefinition() == G4OpticalPhoton::Definition()) return false;
        if(fEventAction) fEventAction->AddTrackLength(steplength);
/*  // use only if important:: huge meomery would be consumed
           analysis->FillNtupleIColumn(1, 0, eventID);
           analysis->FillNtupleIColumn(1, 1, pdgCode);
           analysis->FillNtupleIColumn(1, 2, parentID);
           analysis->FillNtupleIColumn(1, 3, track->GetTrackID());
           analysis->FillNtupleDColumn(1, 4, edep/MeV);

           analysis->AddNtupleRow(1);
*/
      //  G4cout << "y, Edep = " << edep/MeV << " MeV" << G4endl;
        return true;
    }

    return false; 




    
}

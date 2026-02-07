//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
/// \file OpNovice/src/OpNoviceRunAction.cc
/// \brief Implementation of the OpNoviceRunAction class
//
//
// 
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

// Make this appear first!
#include "G4Timer.hh"

#include "OpNoviceRunAction.hh"
#include "PrimaryGeneratorAction.hh"
//#include "OpNoviceDetectorConstruction.hh"

#include "G4RunManager.hh"
#include "G4Run.hh"
#include "G4AccumulableManager.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4LogicalVolume.hh"
#include "G4UnitsTable.hh"
#include "G4SystemOfUnits.hh"
#include "G4AnalysisManager.hh"
#include "G4TScoreHistFiller.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

OpNoviceRunAction::OpNoviceRunAction()
 : G4UserRunAction(),
   fTimer(0),
   fEventSumScintillationCounter(0.),
   fEventSumPMTCounter(0.)
{

G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
   //auto histFiller = new G4TScoreHistFiller<G4AnalysisManager>;


// Ntuple for data collection 
analysisManager->CreateNtuple("All_Data", "Data");  
analysisManager->CreateNtupleIColumn("EventID");  // 
analysisManager->CreateNtupleDColumn( "Total_no_of_optical_photon");  // total number of optical photon per event 
analysisManager->CreateNtupleDColumn( "No_of_optical_photon_at_PMT");  // number of optical photon per event arrived at PMT's Glass
analysisManager->CreateNtupleDColumn( "Energy_dep");  // MeV
analysisManager->CreateNtupleDColumn( "dE_dx");  // MeV/cm 
analysisManager->CreateNtupleDColumn( "Step_length");  // cm
analysisManager->CreateNtupleDColumn( "Track_length");  // cm
analysisManager->CreateNtupleDColumn( "Energy_Spectrum");  // MeV this similar to MCA output 

analysisManager->FinishNtuple();


// Ntuple for particle's info
analysisManager->CreateNtuple("Particle_Data", "Data");  
analysisManager->CreateNtupleIColumn( "EventID");  // 
analysisManager->CreateNtupleIColumn( "pdgID");  // 
analysisManager->CreateNtupleIColumn( "parentID");  //
analysisManager->CreateNtupleIColumn( "trackID");  //
analysisManager->CreateNtupleDColumn( "Energy_dep_Step");  //
analysisManager->CreateNtupleDColumn( "Kinetic_Energy");  // 


analysisManager->FinishNtuple();
 // fTimer = new G4Timer;

  // Register accumulable to the accumulable manager
  G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
  accumulableManager->RegisterAccumulable(fEventSumScintillationCounter);
  accumulableManager->RegisterAccumulable(fEventSumPMTCounter); 
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

OpNoviceRunAction::~OpNoviceRunAction()
{
 // delete fTimer;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void OpNoviceRunAction::BeginOfRunAction(const G4Run* aRun)
{

///////////////////////////////////////////////////////////////////////////
   G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
   analysisManager->SetNtupleMerging(true);
   if (!analysisManager->OpenFile("analysis.root")) {
    G4cerr << "Error: Could not open analysis file 'analysis.root'. Exiting simulation!" << G4endl;
    G4Exception("RunAction::BeginOfRunAction",
                "AnalysisFileError",
                FatalException,
                "Failed to open file for analysis.");
}
   //analysisManager->OpenFile("analysis.root");
  /////////////////////////////////////  










  // start timer
  G4cout << "### Run " << aRun->GetRunID() << " start." << G4endl;
 // fTimer->Start();

  // inform the runManager to save random number seed
  G4RunManager::GetRunManager()->SetRandomNumberStore(false);

  // reset accumulables to their initial values
  //G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
  //accumulableManager->RegisterAccumulable(fEventSumScintillationCounter);
  //accumulableManager->RegisterAccumulable(fEventSumPMTCounter); 
  //accumulableManager->Reset();

  // Open the file at the start of the run
   // outFile.open("PhotonCountsPerEvent.txt", std::ios::out | std::ios::app);
    //if (!outFile.is_open()) {
    //    G4cerr << "Error: Could not open file for writing." << G4endl;
   // }

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void OpNoviceRunAction::EndOfRunAction(const G4Run* run)
{



   G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
   
        analysisManager->Write();
        analysisManager->SetNtupleMerging(true);
        analysisManager->CloseFile();
    





  // output timer
 // fTimer->Stop();

  G4int nofEvents = run->GetNumberOfEvent();
  if (nofEvents == 0) return;

  //G4cout << "number of event = " << nofEvents << " " << *fTimer << G4endl;

  // Merge accumulables 
  //G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
 // accumulableManager->Merge();

  // Compute total number of scintillation photons and total that reach PMT
  //
  //G4long totalScintCounts  = fEventSumScintillationCounter.GetValue();
 // G4long totalPMTCounts = fEventSumPMTCounter.GetValue();
  
  //G4double nScintPerEvent = (G4double) totalScintCounts/ (G4double) nofEvents; 
  //G4double nPMTPerEvent = (G4double) totalPMTCounts/ (G4double) nofEvents;
 // G4double PMTRatio = (G4double) totalPMTCounts/(G4double) totalScintCounts;  

  // Run conditions
  //  note: There is no primary generator action object for "master"
  //        run manager for multi-threaded mode.
  //const PrimaryGeneratorAction* generatorAction
   //= static_cast<const PrimaryGeneratorAction*>
   //  (G4RunManager::GetRunManager()->GetUserPrimaryGeneratorAction());
 // G4String runCondition;
  //if (generatorAction)
  //{
  //  const G4ParticleGun* particleGun = generatorAction->GetParticleGun();
  //  runCondition += particleGun->GetParticleDefinition()->GetParticleName();
  //  runCondition += " of ";
  //  G4double particleEnergy = particleGun->GetParticleEnergy();
  //  runCondition += G4BestUnit(particleEnergy,"Energy");
  //}
        
  // Print
  // 
  /* 
  if (IsMaster()) {
    G4cout
     << G4endl
     << "--------------------End of Global Run-----------------------";
     //G4cout << "number of event = " << nofEvents <<G4endl;
  }
  else {
    G4cout
     << G4endl
     << "--------------------End of Local Run------------------------";
  }
 
  G4cout
     << G4endl
     << " The run consists of " << nofEvents << " Events " << runCondition
     << G4endl
     << " Total Scintillation Counts : " << totalScintCounts << " or " << nScintPerEvent << " Counts per event " 
     << G4endl
     << " Total PMT Counts : " << totalPMTCounts << " or " << nPMTPerEvent << " Counts per event "
     << G4endl
     << " Fraction hitting PMT : " << PMTRatio
     << G4endl
     << "------------------------------------------------------------"
     << G4endl
     << G4endl;
    */ 

/*
        // Close the file at the end of the run
    if (outFile.is_open()) {
        outFile.close();
    }
    */ 
     
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
// This part can ber used or removed also if not needed
void OpNoviceRunAction::AddScintillatorCounter(G4long fScintillationCounter)
{
  fEventSumScintillationCounter += fScintillationCounter;
}

void OpNoviceRunAction::AddPMTCounter(G4long fPMTCounter)
{
  fEventSumPMTCounter += fPMTCounter;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
/*
void OpNoviceRunAction::WritePhotonCounts(int scintillationCount, int pmtCount) {
    std::lock_guard<std::mutex> lock(mtx);  // Thread-safe writing
    if (outFile.is_open()) {
        outFile << scintillationCount << " " << pmtCount << std::endl;
        outFile.flush();  // Force immediate write to disk
    } else {
        G4cerr << "Error: File is not open for writing." << G4endl;
    }
}
*/
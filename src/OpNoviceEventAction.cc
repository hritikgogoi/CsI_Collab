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

#include <random>  // for random number generation

#include "OpNoviceEventAction.hh"
#include "OpNoviceRunAction.hh"

#include "G4Event.hh"
#include "G4RunManager.hh"
#include "G4ios.hh"
#include <fstream>
#include <iostream>
#include <mutex>          // std::mutex
#include "G4AnalysisManager.hh"
#include "G4SystemOfUnits.hh"

std::mutex mtx;           // mutex for critical section

using namespace std;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

OpNoviceEventAction::OpNoviceEventAction(OpNoviceRunAction* runAction)
: G4UserEventAction(),
  fRunAction(runAction),
  fEventSumScintillationCounter(0), fEventSumPMTCounter(0),fEdep(0.),fTrackLength(0.)
{} 

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

OpNoviceEventAction::~OpNoviceEventAction()
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void OpNoviceEventAction::BeginOfEventAction(const G4Event*event)
{    
  fEventSumScintillationCounter = 0;
  fEventSumPMTCounter = 0;
  fEdep = 0.; 
  fTrackLength = 0.;

  G4int eventID = event->GetEventID();

  if (eventID % 10 == 0){
      // Print the event number
      G4cout << "Processing Event: " << eventID << G4endl;
  }
}



//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void OpNoviceEventAction::EndOfEventAction(const G4Event*event)
{   
  //mtx.lock(); // mutex lock for shared resource
  // accumulate statistics in run action
  //fRunAction->AddScintillatorCounter(fEventSumScintillationCounter);
  //fRunAction->AddPMTCounter(fEventSumPMTCounter);
   // Set up random number generator and normal distribution
    //std::random_device rd;                      // Random device for seeding
    //std::mt19937 gen(rd());                     // Mersenne Twister generator
    // std::normal_distribution<> distribution(energyPerPhotonMean, energyPerPhotonStdDev);

    // Calculate total energy by summing random energies for each photon
    // for (int i = 0; i < fEventSumPMTCounter; ++i) {
    // totalRandomizedEnergy += distribution(gen);  // Random energy for each photon
    //  }

     G4int eventID = event->GetEventID();



    // Accumulate statistics in run action
    fRunAction->AddScintillatorCounter(fEventSumScintillationCounter);
    fRunAction->AddPMTCounter(fEventSumPMTCounter);

if(fEdep>0){
  //G4cout<<fEdep<<G4endl;
}
if (fEventSumScintillationCounter !=0) {
    G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
    analysisManager->FillNtupleIColumn(0, 0, eventID); 
    analysisManager->FillNtupleDColumn(0, 1, 1000*fEventSumScintillationCounter); //1000 for scaling of optical photons
    analysisManager->FillNtupleDColumn(0, 2, 1000*fEventSumPMTCounter); 
    analysisManager->FillNtupleDColumn(0, 3, fEdep/MeV); //MeV
    analysisManager->FillNtupleDColumn(0, 4, fEdep*10/fTrackLength); //MeV/cm Genat4 by default use MeV and mm 
    analysisManager->FillNtupleDColumn(0, 5, fTrackLength/cm); //cm
    //analysisManager->FillNtupleDColumn(0, 6, fTrackLength/cm); //Not required
    analysisManager->FillNtupleDColumn(0, 7, 1000*fEventSumScintillationCounter/54);  //Energy_Spectrum like MCA 
  

  
    analysisManager->AddNtupleRow(0); 
}




  // Write them to a file
  ofstream outfile;
  if (fEventSumScintillationCounter != 0.0 ) {
      outfile.open("PhotonCountsPerEvent.txt", ios::out | ios::app );   // open a file in write mode.
  }
  if(outfile.is_open()) {
    // outfile << fEventSumScintillationCounter << " " << fEventSumPMTCounter <<" "<<totalRandomizedEnergy<< endl;
       // outfile << fEventSumScintillationCounter << " " << fEventSumPMTCounter<< endl;
        //outfile << fEventSumPMTCounter<< endl;
        outfile.close(); // close the opened file.
  } else{
      //cout<<"file isn't open"<<endl;
  }

  mtx.unlock();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

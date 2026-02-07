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
// $Id: OpNoviceSteppingAction.cc 71007 2013-06-09 16:14:59Z maire $
//
/// \file OpNoviceSteppingAction.cc
/// \brief Implementation of the OpNoviceSteppingAction class

#include "OpNoviceSteppingAction.hh"
#include "OpNoviceEventAction.hh"
//#include "OpNoviceDetectorConstruction.hh"

#include "G4Step.hh"
#include "G4Track.hh"
#include "G4Event.hh"
#include "G4RunManager.hh"
#include "G4LogicalVolume.hh"
#include "G4OpticalPhoton.hh"
#include "G4Gamma.hh"
#include "G4ios.hh"
#include <fstream>
#include <iostream>
#include "G4OpBoundaryProcess.hh"
#include "G4AnalysisManager.hh"
#include "G4TScoreHistFiller.hh"
#include "G4PhysicsOrderedFreeVector.hh"
#include "G4SystemOfUnits.hh"


using namespace std;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

OpNoviceSteppingAction::OpNoviceSteppingAction(OpNoviceEventAction* eventAction)
: G4UserSteppingAction(),
  fEventAction(eventAction),
  fScoringVolume(0),fScintillationCounter(0),fCerenkovCounter(0),fPMTCounter(0),totalEnergyDeposited(0.0)
{
/*
queff = new G4PhysicsOrderedFreeVector();
std:: ifstream datafile;
datafile.open("qeff.dat");
while (1)
{
  G4double wavelength, qf;
  datafile>> wavelength>>qf;
  if (datafile.eof())
  break;
// G4cout << wavelength<<" "<<qf<<G4endl;
 queff-> InsertValues(wavelength,qf);
 }
 datafile.close();

 */
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

OpNoviceSteppingAction::~OpNoviceSteppingAction()
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void OpNoviceSteppingAction::UserSteppingAction(const G4Step* step)
{




////////////////////////////////////////////////////////////////////////////////////////
 G4Track* track = step->GetTrack();

  G4int particlePDG = track->GetParticleDefinition()->GetPDGEncoding();
  G4ThreeVector Preposition = step->GetPreStepPoint()->GetPosition();
  G4ThreeVector Postposition = step->GetPostStepPoint()->GetPosition();  
  G4double z1= Preposition.z();
  G4double y1= Preposition.y(); 
  G4double x1= Preposition.x(); 
  G4double z2= Postposition.z();
  G4double y2= Postposition.y(); 
  G4double x2= Postposition.x();  
  G4double r1 = std::sqrt(x1*x1+y1*y1+z1*z1); 
  G4double r2 = std::sqrt(x2*x2+y2*y2+z2*z2);      
  G4double x=(x1+x2)/2;
  G4double y=(y1+y2)/2;
  G4double z=(z1+z2)/2;
  G4double  shift_z1=z1+89.2*mm;
  G4double  shift_z2=z2+89.2*mm; 
  
     
  G4double Energy= step->GetTotalEnergyDeposit();
  G4double momentum= step->GetPreStepPoint()->GetMomentum().mag();
  G4double p_z = step->GetTrack()->GetMomentum().z();
  G4double wavelength = (1.239841939*eV/momentum)*1E+03;
  //totalEnergyDeposited += Energy;
  //fEventAction->AddScintillatorCounter(totalEnergyDeposited);
  G4double Non_Ion_Energy =step->GetNonIonizingEnergyDeposit();

  G4double KE1= step->GetPreStepPoint()->GetKineticEnergy();  
  G4double KE2= step->GetPostStepPoint()->GetKineticEnergy();
  G4double TrackLength= track-> GetTrackLength();
  G4double StepLength=  step->GetStepLength(); 

  G4double GTime= track->GetGlobalTime();  

 // neutron ||  (a < x && x < b)
  G4int TrackId=step->GetTrack()->GetTrackID();
  G4int ParentId= step->GetTrack()->GetParentID();
  G4int stepID = step->GetTrack()->GetCurrentStepNumber();
  
  
  

   G4String ParticleName = track->GetDynamicParticle()->
                                 GetParticleDefinition()->GetParticleName();
  



  G4VPhysicalVolume* volume = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume();
  
  G4String name_of_the_vol=volume->GetName();
  

  G4String processName = step->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessName();




  fScintillationCounter = 0;
  fPMTCounter = 0;
  /*/
  if (!fScoringVolume) { 
    const OpNoviceDetectorConstruction* detectorConstruction
      = static_cast<const OpNoviceDetectorConstruction*>
        (G4RunManager::GetRunManager()->GetUserDetectorConstruction());
    fScoringVolume = detectorConstruction->GetScoringVolume();   
   
  }

*/



  //G4cout << "ParticleName : " << ParticleName << G4endl;


// Process secondary particles
const std::vector<const G4Track*>* secondaries = step->GetSecondaryInCurrentStep();
if (secondaries->size() > 0) {
    for (unsigned int i = 0; i < secondaries->size(); ++i) {
        const G4Track* secondaryTrack = secondaries->at(i);
        if (secondaryTrack->GetParentID() > 0) {
            if (secondaryTrack->GetDynamicParticle()->GetParticleDefinition() == G4OpticalPhoton::OpticalPhotonDefinition()) {
                if (secondaryTrack->GetCreatorProcess()->GetProcessName() == "Scintillation") {
                    fScintillationCounter++;
                     
                }
            }
        }
    }
   
    // Collect scintillation photons for the event
    fEventAction->AddScintillatorCounter(fScintillationCounter);
    
}




 
 // kill the particle if it is step size is less than 10 nm
if(StepLength<10*nm){
 track->SetTrackStatus(fStopAndKill); 

}
 
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

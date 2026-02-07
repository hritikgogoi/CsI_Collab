Author: Hritik Gogoi
Email: gogohritik@gmail.com
Build in 2023
Cotton Univeristy. 

Modified: Feb, 2026 
IFJ PAN


# CsI(Tl) Geant4 Simulation Program

This is a **Geant4 simulation** for a **CsI(Tl) crystal detector**.



## **🔹 How to Run the Program**
Run from the **build folder**:

### ** Visualization Mode (to see the geometry only)**

./OpNovice


### ** Running Simulations**
Use one of the following commands :

./OpNovice # Just for visual

./OpNovice -m Electron.mac -t 12  # Multi-threading (if enabled in Geant4) # 12 is the number of multithread 

./OpNovice -m yourfile.mac -t 12  # Multi-threading (if enabled in Geant4) # 12 is the number of multithread 

Here ./OpNovice is the programe name  -m then your mac file then -t with a number(Number of threading/no of workers you want) 


```
### How to add new source or any command file
 Modify the  CMakeLists.txt
In the section of the CMakeLists.txt file add your mac file say add_new.mac
 set(OpNovice_SCRIPTS
    OpNovice.out
    OpNovice.in
    GammaInteractive.mac
    Gamma.mac
    qeff_NaI.dat
    gui.mac
    init_vis.mac
    vis.mac
    testRun.mac
    scorer.mac
    Cs.mac

    add_new.mac 
  )
# then in the build dir cmake ..  followed by make

## ** Output Files & Analysis**
### ** ROOT Output (Recommended)**
- A **ROOT file** is generated.  
- To open and analyze:
  root -l
 
  Inside ROOT:

  TBrowser b;

### At present  I don't use it anymore, ROOT is enough 
### ** Non-ROOT Users**
- The program generates a **PhotonsPerEvent.txt** file in the build folder.  
- This file contains **two columns**:  
  ```
  number_opticalphoton_produced   number_opticalphoton_at_optical_interface
  ```
- You can analyze the text file manually or with external tools like Python or MATLAB.

---


In summary:
1) make a build folder
2) open terminal in build folder
3) In terminal type following: 
      cmake ..
      make
      ./OpNovice      # it will give you a beautiful visual of the geomerty 
      OR 
      ./OpNovice -m Mu.mac -t 4  # it will give you a output file which will contains(number of optical photons , energy depostion, track length etc)


# CsI(Tl) Geant4 Simulation Program

This is a **Geant4 simulation** for a **2" × 2" CsI(Tl) crystal detector**.

## **Features**
- Fully defined geometry including:
  **Reflector**  
  **Aluminum cover**  
  **Mu-metal shield**  
  **Collimator** (can be enabled)  
- Optical interface and **photocathode** placed at the back of the crystal.  
- Supports **multi-threading** (if Geant4 is compiled with multi-thread support).

---

## **🔹 How to Run the Program**
Run from the **build folder**:

### ** Visualization Mode (to see the geometry only)**
```sh
./OpNovice
```

### ** Running Simulations**
Use one of the following commands :

./OpNovice # Just for visual

./OpNovice -m Electron.mac -t 12  # Multi-threading (if enabled in Geant4) # 12 is the number of multithread 

./OpNovice -m yourfile.mac -t 12  # Multi-threading (if enabled in Geant4) # 12 is the number of multithread 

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

## **🔹 Output Files & Analysis**
### ** ROOT Output (Recommended)**
- A **ROOT file** is generated.  
- To open and analyze:
  root -l
 
  Inside ROOT:

  TBrowser b;


### **2️⃣ Non-ROOT Users**
- The program generates a **PhotonsPerEvent.txt** file in the build folder.  
- This file contains **two columns**:  
  ```
  number_opticalphoton_produced   number_opticalphoton_at_optical_interface
  ```
- You can analyze the text file manually or with external tools like Python or MATLAB.

---



# Read the readme file, this is a README.md file 
This is a project of Geant4. 
CsI(Tl), a 2"x2" in size is desinged in geant4
All the essential parameters are added here 
The key material parameters identified to accurately simulate the scintillator crystals were: 
(1) density,
(2) elemental composition, 
(3) refractive index, (4) optical
yield (optical photons produced per MeV of energy deposited),
(5) emission spectrum, 
(6) absorption length,
(7) optical decay
times, 
(8) resolution scale, and 
(9) dimensions 



## How to run 
Go to the build folder 
open terminal 
For visual, just ./OpNovice 
If you want an actual simulation of gamma spectrum, say Cs-137 and Co-60, do it in the terminal 
./OpNovice -m Cs.mac -t 12
Here -m followed by the .mac file, is for the mac file where I have the source Cs-137 & C0-60, # is used as a comment in the mac file of Geant4
-t followed by a number, here it is 12, it is the number of workers/threads you have.  If you have more workers than use them for faster simulation time. 
## How to analyse ROOT C++ needed here (you can have your analysis code)
In the build folder, it will generate a text file...  .txt(*Btw you can do the same in the build folder but I don't recommend u)
Paste the text file in the analysis folder
In the  analysis folder, open the terminal 
root -l plot_hist.cc
If you can't see the full spectrum, adjust the bin and range in the plot_hist.cc file. 
## Contact me
to adjust the parameters if you need. 
email me here  gogoihritik@gmail.com 

## Support Me

If you enjoy my work, feel free to support me via PayPal gogoihritik@gmail.com 


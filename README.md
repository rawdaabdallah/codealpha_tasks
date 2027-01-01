# CodeAlpha Robotics & Automation Internship Tasks

Four projects by Rawda Abdallah Ali based on the CodeAlpha Robotics & Automation internship tasks. Task 1 was submitted for the internship in November 2026. Tasks 2, 3 and 4 were added in January 2027.

| Task | Project | Main files |
|---|---|---|
| 1 | Applications of Robotics in Healthcare | [Report](Task1_Research/Task1_Report.pdf) |
| 2 | 4-DOF robotic arm with pick-and-place simulation | [Report](Task2_Robotic_Arm/Task2_Report.pdf), [CAD files](Task2_Robotic_Arm/CAD) |
| 3 | Automated conveyor belt with sensors | [Report](Task3_Conveyor/Task3_Report.pdf), [Flowchart](Task3_Conveyor/flowchart.png), [Arduino program](Task3_Conveyor/conveyor/conveyor.ino) |
| 4 | PLC-based automated packaging system | [Proposal](Task4_PLC/Task4_Proposal.pdf) |

## Task 2: pick-and-place simulation

![Robotic arm holding a cube](Task2_Robotic_Arm/Images/hero.png)

![Robotic arm moving a cube](Task2_Robotic_Arm/pick_and_place.gif)

The model and motion were generated through the SolidWorks 2027 API with AI assistance (Claude). Open `RoboticArm.SLDASM` with all the part files in the same folder, or use `RoboticArm.STEP` in other CAD software. The joint angles for every frame are in `trajectory.csv`.

More views are in [Images](Task2_Robotic_Arm/Images).

## Task 3: conveyor control

![Conveyor control flowchart](Task3_Conveyor/flowchart.png)

## Status

- Tasks 2, 3 and 4 were prepared with AI assistance (Claude).
- Task 2 simulates motion only. It does not include forces or motor dynamics.
- Task 3 is a paper design. The program compiles for an Arduino Uno but has not been tested on hardware.
- Task 4 is a proposal. Its timings are calculated, not measured.

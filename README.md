# 🚨 CityShield  
A Turn-Based Emergency Response Simulation  
CS 3307 – Object-Oriented Design (Fall 2025)

**Authors:**  
- Dilraj Deogan  
- Aryan Baria  

---

## 📌 Project Overview

CityShield is a turn-based simulation game designed to model emergency incident response in an urban environment. The system places the player in control of one of three responder roles—Firefighter, Medic, or Electrician—each responsible for resolving different types of city emergencies on a grid-based map.

The project serves as a comprehensive demonstration of object-oriented design principles, clean architecture, and professional software engineering practices. CityShield supports both console-based and Qt-based graphical interfaces, all backed by a shared core domain layer.

---

## 🎮 Gameplay Summary

- The city is represented as a grid-based map with heterogeneous terrain types.
- Each scenario focuses on a specific responder role:
  - **Firefighter:** Prevents fire spread and extinguishes fires.
  - **Medic:** Treats injured civilians.
  - **Electrician:** Repairs infrastructure failures.
- Players move units, perform actions, undo actions within a turn, and end turns to advance incident progression.
- Win and loss conditions vary depending on the responder scenario.

---

## 🧱 Architecture

CityShield follows a layered architecture with a clear separation of concerns:

### Core Domain Layer (`core/`)
- Map and Tile representation  
- Unit hierarchy (Firefighter, Medic, Electrician)  
- Incident systems (fire incidents, civilian injuries, infrastructure failures)  
- Fire spread strategies  

### Application Control Layer
- `GameController` mediates between user input and domain logic
- Manages command execution, undo stack, turn progression, and event publishing

### Presentation Layer (`ui/`)
- Console-based interface for debugging and testing
- Qt-based graphical interface using Qt Widgets

Both interfaces consume the same core logic.

---

## 🧩 Design Patterns Used

CityShield implements the following design patterns:

- **Command Pattern**  
  Encapsulates player actions and enables undo functionality.

- **Strategy Pattern**  
  Allows fire spread behavior to vary dynamically without modifying controller logic.

- **Factory Pattern**  
  Centralizes responder unit creation using `UnitFactory`.

- **Observer Pattern**  
  Decouples the UI from game logic using an event-based system.

---

## 🧪 Testing

Testing was conducted using GoogleTest and Google Mock:

- Unit tests validate core gameplay logic such as turn progression and incident resolution.
- Mock tests verify interaction-based behavior, particularly between the controller and fire spread strategies.
- Edge cases were tested to ensure incidents do not resolve automatically and only change under valid conditions.

All tests pass successfully.

---

## 🛠️ Building and Running

### Requirements
- C++17 or newer
- Qt (Qt Widgets)
- Qt Creator (recommended for grading consistency)
- CMake

### Running the Project
1. Open the project folder in **Qt Creator**
2. Configure the project using CMake
3. Build and run the application

---

## 📁 Project Structure
CityShield/  
├── core/ # Domain logic and controllers  
├── ui/ # Qt-based graphical interface  
├── tests/ # GoogleTest and Google Mock tests  
├── report/ # Final documentation and UML diagrams  
├── CMakeLists.txt  
└── README.md  


---

## 🎓 Future Work

Potential extensions include:
- Multiple responder units acting simultaneously
- AI-controlled emergency teams
- Dynamic weather effects influencing incidents
- Procedurally generated maps and scenarios
- Scenario-based objectives with alternative win conditions

---
## 🎥 Video Walkthrough

Below is a link to a video walkthrough covering the architecture overview, design patterns, testing reports, and reflection:  
https://drive.google.com/drive/folders/1N-kxGp2gkngSx2RXhxP9nGgnTyZzLlpD?usp=sharing 

## ✅ Conclusion

CityShield represents a complete, robust, and well-architected system that fulfills all CS3307 Deliverable 3 requirements. Through clear separation of concerns, extensible abstractions, and support for multiple responder roles across both graphical and console interfaces, the project demonstrates how thoughtful object-oriented design enables scalable and maintainable software suitable for real-world development contexts.



Task: Starter Task using FSMs and VLMs

1. Motivation
The goal of this project is to model user performance during a "Free Squat" based on the wikiHow: How to Do Free Squats guide. Squatting requires strict adherence to form to prevent injury and ensure effectiveness. By using a Finite State Machine (FSM), we can move beyond simple motion detection and provide structured, performance-based feedback.

2. FSM Design
I designed a state-based system that monitors two specific Observation Cues extracted from a Vision-Language Model (VLM).

Observation Cues:

Safety Cue (wikiHow Step 2): Knees behind toes. If the VLM detects the knees crossing the vertical plane of the toes, the system triggers a warning.

Performance Cue (wikiHow Step 1): Knee angle. The system tracks the descent until a ~90-degree angle is achieved.

States:

STANDING: The idle/ready state.

DESCENDING: User is in motion but hasn't reached depth.

GOAL_DEPTH: Performance target met (90°).

WARNING_KNEES_FORWARD: "Incorrect" state; safety violation detected.

SUCCESS: Full repetition completed with correct form.

3. Implementation: The Sensing Pipeline
The system utilizes a Polyglot Architecture to bridge high-level AI sensing with low-level logic.

Sensing (Python): Uses a virtual environment (myenv) to run google-generativeai. It captures frames, sends them to Gemini-3-Flash, and parses the semantic feedback.

The Bridge (sensor_data.txt): Python writes the detected cues (e.g., 1, 92.5) to this file.

Logic (C++): A header-only implementation (fsm.hpp) reads the bridge file and executes state transitions.

4. Reflection
What Worked: 
    The FSM approach is highly interpretable. By separating the "logic" from the "sensing," I could test the C++ states using mock data before even turning on the camera.

What Failed (Challenges):  
    Environment Management: I initially hit an externally-managed-environment error on macOS. I solved this by implementing a Python Virtual Environment (venv).
    My knowledge of VLM is too limited; I lack the resources to learn and organize related content, and I have no prior experience. This has resulted in a lack of creativity in the overall design, leading to overly simplistic code.

Improvements: 
    To improve accuracy, the system could be expanded to include a Side-View vs. Front-View check, as knee-over-toe detection is most accurate from a profile silhouette.
    I need to modify the design of my sensor pipeline to make my project actually work. I'm sorry, I'm not satisfied with what I presented. 
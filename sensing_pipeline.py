import time
import google.generativeai as genai

# This mimics the Web-Cam -> VLM pipeline
def get_vlm_cues(frame):
    # 1. Initialize the AI model with your secret API Key
    genai.configure(api_key="YOUR_SECRET_GEMINI_KEY")
    model = genai.GenerativeModel('gemini-1.5-flash')

    # 2. Ask the AI to look at the webcam frame
    prompt = """
    Look at this person performing a squat. 
    1. Are their knees behind their toes? (Answer 1 for Yes, 0 for No)
    2. What is the interior angle of their knee in degrees?
    Return only in this format: 1, 90.0
    """
    
    # 3. Send the image to the cloud and get the text back
    response = model.generate_content([prompt, frame])
    
    # 4. Return the real data to the C++ FSM
    return response.text

print("Sensing Pipeline Active. Press Ctrl+C to stop.")
while True:
    cues = get_vlm_cues()
    # Writing to the 'handshake' file
    with open("sensor_data.txt", "w") as f:
        f.write(f"{cues['knees_behind_toes']},{cues['knee_angle']}")
    time.sleep(1) # Wait for the C++ FSM to process
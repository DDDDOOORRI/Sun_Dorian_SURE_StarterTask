import time

# A list of (KneesBehindToes, Angle) representing a perfect squat
squat_cycle = [
    "1, 180.0",  # Standing
    "1, 150.0",  # Starting to drop
    "1, 120.0",  # Descending
    "1, 85.0",   # Goal Depth reached!
    "1, 110.0",  # Coming up
    "1, 150.0",  # Almost there
    "1, 180.0"   # Back to Standing -> SUCCESS
]

print("Starting Squat Demo Player...")

for data in squat_cycle:
    with open("sensor_data.txt", "w") as f:
        f.write(data)
    print(f"Sensing Pipeline sent: {data}")
    time.sleep(2) # Wait 2 seconds between "frames"

print("Demo Complete!")
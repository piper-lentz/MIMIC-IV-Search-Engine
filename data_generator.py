# Generates synthetic patient, location, and encounter data in the same
# NDJSON format as the MIMIC-IV FHIR demo files, for benchmarking.
#
# Usage: python3 data_generator.py <num_patients> <num_locations> <output_folder>
# Example: python3 data_generator.py 1000 100 data_small

import json
import os
import random
import sys
import uuid

# ---------- read settings from the command line ----------
if len(sys.argv) != 4:
    print("Usage: python3 generate_data.py <num_patients> <num_locations> <output_folder>")
    sys.exit(1)

num_patients = int(sys.argv[1])
num_locations = int(sys.argv[2])
folder = sys.argv[3]

random.seed(42)  # same seed = same data every time you run it
os.makedirs(folder, exist_ok=True)

def new_id():
    # makes a random 36-character ID, same format as the real MIMIC IDs
    return str(uuid.UUID(int=random.getrandbits(128)))

# ---------- patients ----------
patient_ids = []
with open(os.path.join(folder, "MimicPatient.ndjson"), "w") as f:
    for i in range(num_patients):
        pid = new_id()
        patient_ids.append(pid)
        patient = {
            "resourceType": "Patient",
            "id": pid,
            "gender": random.choice(["male", "female"]),
            "birthDate": f"{random.randint(2050, 2150)}-{random.randint(1, 12):02d}-{random.randint(1, 28):02d}"
        }
        f.write(json.dumps(patient) + "\n")

# ---------- locations ----------
location_ids = []
with open(os.path.join(folder, "MimicLocation.ndjson"), "w") as f:
    for i in range(num_locations):
        lid = new_id()
        location_ids.append(lid)
        location = {
            "resourceType": "Location",
            "id": lid,
            "name": f"Unit {i + 1}"
        }
        f.write(json.dumps(location) + "\n")

# ---------- encounters ----------
num_encounters = 0
with open(os.path.join(folder, "MimicEncounter.ndjson"), "w") as f:
    for pid in patient_ids:
        for _ in range(random.randint(1, 5)):          # each patient: 1-5 visits
            visit_locations = random.sample(location_ids, random.randint(1, 3))  # each visit: 1-3 locations
            encounter = {
                "resourceType": "Encounter",
                "id": new_id(),
                "subject": {"reference": f"Patient/{pid}"},
                "location": [
                    {"location": {"reference": f"Location/{lid}"}} for lid in visit_locations
                ]
            }
            f.write(json.dumps(encounter) + "\n")
            num_encounters += 1

print(f"Wrote {num_patients} patients, {num_locations} locations, {num_encounters} encounters to {folder}/")
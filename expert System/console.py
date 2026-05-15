from knowledge_base import knowledge_base
from search_engine import bfs_diagnosis, astar_diagnosis, confidence_score

print("===== Medical Diagnosis System =====")
print("\nAvailable Symptoms Examples:")
print("fever, cough, headache, fatigue, sneezing, nausea, rash")
print("------------------------------------")

# User input
user_input = input("\nEnter symptoms separated by comma: ")

# Convert input into list
symptoms = [s.strip().lower() for s in user_input.split(",")]

# BFS Diagnosis
bfs_result = bfs_diagnosis(symptoms)

# A* Diagnosis
astar_result = astar_diagnosis(symptoms)

print("\n===== Diagnosis Result =====")

if bfs_result:
    disease = bfs_result
    print("\nBFS Diagnosis :", disease)
else:
    disease = astar_result
    print("\nNo exact BFS match found.")
    print("A* Suggested Disease :", disease)

# Confidence Score
score = confidence_score(disease, symptoms)

print("Confidence Score :", score, "%")

# Disease Details
details = knowledge_base[disease]

print("Severity :", details["severity"])

print("\nPrecautions:")
for p in details["precautions"]:
    print("-", p)

print("\nDoctor Advice:")
print(details["doctor"])

print("\n===== Thank You =====")
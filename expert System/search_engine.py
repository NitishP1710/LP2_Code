from knowledge_base import knowledge_base
import heapq


# Confidence score
def confidence_score(disease, symptoms):

    ds = knowledge_base[disease]["symptoms"]

    match = 0

    for s in symptoms:
        if s in ds:
            match += 1

    return round((match/len(ds))*100,2)


# BFS Diagnosis
def bfs_diagnosis(symptoms):

    for disease,data in knowledge_base.items():

        required = data["symptoms"]

        if all(symptom in symptoms for symptom in required[:2]):
            return disease

    return None


# A* Diagnosis
def astar_diagnosis(symptoms):

    pq=[]

    for disease in knowledge_base:

        missing = 0

        for s in knowledge_base[disease]["symptoms"]:
            if s not in symptoms:
                missing+=1

        heapq.heappush(pq,(missing,disease))

    best=heapq.heappop(pq)[1]

    return best
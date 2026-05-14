from flask import Flask,render_template,request,jsonify
from search_engine import bfs_diagnosis,astar_diagnosis,confidence_score
from knowledge_base import knowledge_base
from flask_cors import CORS

app=Flask(__name__)
CORS(app) 

@app.route("/")
def home():
    return render_template("index.html")


@app.route("/diagnose",methods=["POST"])
def diagnose():

    data=request.json
    symptoms=data["symptoms"]

    disease=astar_diagnosis(symptoms)

    info=knowledge_base[disease]

    score=confidence_score(disease,symptoms)

    return jsonify({

    "disease":disease,
    "confidence":score,
    "severity":info["severity"],
    "precautions":info["precautions"],
    "doctor":info["doctor"]

    })


if __name__=="__main__":
    app.run(debug=True)
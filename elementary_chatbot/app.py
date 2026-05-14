from flask import Flask, request, jsonify
from flask_cors import CORS
import re

app = Flask(__name__)
CORS(app)

INTENTS = {
    "greeting": {
        "keywords": ["hello", "hi", "hey", "good morning", "good evening"],
        "response": "Welcome to Hotel Paradise How can I help you?"
    },

    "room_availability": {
        "keywords": [
            "room available",
            "rooms available",
            "any room free",
            "availability",
            "book a room",
            "need a room"
        ],
        "response": "Yes, rooms are available today. Please tell me which room type you prefer."
    },

    "room_types": {
        "keywords": [
            "room types",
            "types of rooms",
            "room price",
            "room cost",
            "room details"
        ],
        "response": (
            "Room Types:\n"
            "• Single Room ₹2000/night\n"
            "• Double Room ₹3500/night\n"
            "• Deluxe Room ₹5000/night"
        )
    },

    "menu": {
        "keywords": [
            "menu",
            "food menu",
            "restaurant menu",
            "what food",
            "what do you serve"
        ],
        "response": (
            "Menu Categories:\n"
            "• Starters\n"
            "• Main Course\n"
            "• Desserts\n"
            "• Beverages"
        )
    },

    "checkin": {
        "keywords": [
            "check in time",
            "check-in time",
            "when can i check in"
        ],
        "response": "Check-in time is 12:00 PM and Check-out time is 11:00 AM."
    },

    "facilities": {
        "keywords": [
            "facilities",
            "amenities",
            "services",
            "what facilities"
        ],
        "response": "Facilities include Free Wi-Fi, Swimming Pool, Gym, Parking, and 24x7 Room Service."
    }
}

def detect_intent(message):
    message = message.lower()
    message = re.sub(r"[^\w\s]", "", message)  

    for intent in INTENTS:
        for keyword in INTENTS[intent]["keywords"]:
            if keyword in message:
                return INTENTS[intent]["response"]

    return "Sorry I didn’t understand. Please ask about rooms, menu, or facilities."


@app.route("/chat", methods=["POST"])
def chat():
    user_msg = request.json.get("message", "")
    reply = detect_intent(user_msg)
    return jsonify({"reply": reply})


if __name__ == "__main__":
    app.run(debug=True)
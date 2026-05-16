// Local bot logic (Replaces Python Flask)
function getBotResponse(userText) {
    const input = userText.toLowerCase();
    
    if (input.includes("price") || input.includes("cost")) {
        return "Our premium watches start from ₹24,999. The Luxury Classic is currently ₹29,999.";
    }
    if (input.includes("model") || input.includes("collection")) {
        return "We feature the 'Classic' and 'Sport' models. Both are water-resistant and durable.";
    }
    if (input.includes("shipping") || input.includes("delivery")) {
        return "We offer free worldwide shipping! Delivery usually takes 3-5 business days.";
    }
    if (input.includes("process") || input.includes("order")) {
        return "You can place your order directly from our website.";
    }
    if (input.includes("hi") || input.includes("hello")) {
        return "Hello! Welcome to Luxury Watch. How can I assist you today?";
    }
    
    return "I'm not sure about this. Could you try asking about prices, models, or shipping?";
}

// Updated sendMessage function
function sendMessage() {
    const inputField = document.getElementById('user-input');
    const chatBox = document.getElementById('chat-box');
    const userText = inputField.value.trim();

    if (userText === "") return;

    // 1. Display User Message
    chatBox.innerHTML += `<div style="margin-bottom: 8px;"><strong>You:</strong> ${userText}</div>`;
    inputField.value = "";
    chatBox.scrollTop = chatBox.scrollHeight;

    // 2. Get Response Locally (Simulating a delay for realism)
    const botReply = getBotResponse(userText);

    setTimeout(() => {
        chatBox.innerHTML += `<div style="margin-top:5px; color: darkred; margin-bottom: 8px;"><strong>Bot:</strong> ${botReply}</div>`;
        chatBox.scrollTop = chatBox.scrollHeight;
    }, 400);
}

function toggleChat() {
    const chat = document.getElementById('chat-container');
    const toggleBtn = document.getElementById('chat-toggle-btn');
    
    if (chat.style.display === 'none' || chat.style.display === '') {
        chat.style.display = 'flex';
        toggleBtn.style.display = 'none'; // Hides the main button when open
    } else {
        chat.style.display = 'none';
        toggleBtn.style.display = 'block'; // Shows the main button when closed
    }
}
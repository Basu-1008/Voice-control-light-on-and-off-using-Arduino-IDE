#define relay1 13

String input = "";
bool state = false; // bulb state

void setup() {
  Serial.begin(9600);
  pinMode(relay1, OUTPUT);
  digitalWrite(relay1, HIGH); // OFF initially
}

void loop() {

  while (Serial.available()) {
    char c = Serial.read();

    // ignore garbage
    if (c == '\n' || c == '\r') continue;

    input += c;
    delay(5);
  }

  if (input.length() > 0) {
    Serial.println(input);

    input.trim();   // remove spaces
    input.toLowerCase();

    // 🎤 STRICT VOICE COMMANDS
    if (input == "light on") {
      state = true;
    }
    else if (input == "light off") {
      state = false;
    }

    // 🔘 BUTTON TOGGLE (any other input)
    else {
      state = !state;
    }

    // APPLY OUTPUT
    if (state) {
      digitalWrite(relay1, LOW);   // ON
    } else {
      digitalWrite(relay1, HIGH);  // OFF
    }

    input = ""; // clear buffer
  }
}
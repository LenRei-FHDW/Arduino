constexpr int DIT_LENGTH = 200;
constexpr int DAH_EXTRA_LENGTH = 2*DIT_LENGTH;
constexpr int SYMBOL_PAUSE_LENGTH = DIT_LENGTH;
constexpr int CHAR_PAUSE_EXTRA_LENGTH = 2*DIT_LENGTH;
constexpr int WORD_PAUSE_EXTRA_LENGTH = 6*DIT_LENGTH;

enum Morse {
  DIT,
  DAH,
  CHAR_PAUSE,
  WORD_PAUSE,
};

struct MorseList {
  Morse* morses;
  size_t length;
};

String readString() {
  Serial.println("Enter data:");
  while (Serial.available() == 0) {}
  String inputString = Serial.readString();
  inputString.trim();
  return inputString;
}

MorseList charToMorse(const char input) {
  switch (toupper(input)) {
    case 'A': { static Morse arr[] = {DIT, DAH}; return {arr, 2}; }
    case 'B': { static Morse arr[] = {DAH, DIT, DIT, DIT}; return {arr, 4}; }
    case 'C': { static Morse arr[] = {DAH, DIT, DAH, DIT}; return {arr, 4}; }
    case 'D': { static Morse arr[] = {DAH, DIT, DIT}; return {arr, 3}; }
    case 'E': { static Morse arr[] = {DIT}; return {arr, 1}; }
    case 'F': { static Morse arr[] = {DIT, DIT, DAH, DIT}; return {arr, 4}; }
    case 'G': { static Morse arr[] = {DAH, DAH, DIT}; return {arr, 3}; }
    case 'H': { static Morse arr[] = {DIT, DIT, DIT, DIT}; return {arr, 4}; }
    case 'I': { static Morse arr[] = {DIT, DIT}; return {arr, 2}; }
    case 'J': { static Morse arr[] = {DIT, DAH, DAH, DAH}; return {arr, 4}; }
    case 'K': { static Morse arr[] = {DAH, DIT, DAH}; return {arr, 3}; }
    case 'L': { static Morse arr[] = {DIT, DAH, DIT, DIT}; return {arr, 4}; }
    case 'M': { static Morse arr[] = {DAH, DAH}; return {arr, 2}; }
    case 'N': { static Morse arr[] = {DAH, DIT}; return {arr, 2}; }
    case 'O': { static Morse arr[] = {DAH, DAH, DAH}; return {arr, 3}; }
    case 'P': { static Morse arr[] = {DIT, DAH, DAH, DIT}; return {arr, 4}; }
    case 'Q': { static Morse arr[] = {DAH, DAH, DIT, DAH}; return {arr, 4}; }
    case 'R': { static Morse arr[] = {DIT, DAH, DIT}; return {arr, 3}; }
    case 'S': { static Morse arr[] = {DIT, DIT, DIT}; return {arr, 3}; }
    case 'T': { static Morse arr[] = {DAH}; return {arr, 1}; }
    case 'U': { static Morse arr[] = {DIT, DIT, DAH}; return {arr, 3}; }
    case 'V': { static Morse arr[] = {DIT, DIT, DIT, DAH}; return {arr, 4}; }
    case 'W': { static Morse arr[] = {DIT, DAH, DAH}; return {arr, 3}; }
    case 'X': { static Morse arr[] = {DAH, DIT, DIT, DAH}; return {arr, 4}; }
    case 'Y': { static Morse arr[] = {DAH, DIT, DAH, DAH}; return {arr, 4}; }
    case 'Z': { static Morse arr[] = {DAH, DAH, DIT, DIT}; return {arr, 4}; }

    case '1': { static Morse arr[] = {DIT, DAH, DAH, DAH, DAH}; return {arr, 5}; }
    case '2': { static Morse arr[] = {DIT, DIT, DAH, DAH, DAH}; return {arr, 5}; }
    case '3': { static Morse arr[] = {DIT, DIT, DIT, DAH, DAH}; return {arr, 5}; }
    case '4': { static Morse arr[] = {DIT, DIT, DIT, DIT, DAH}; return {arr, 5}; }
    case '5': { static Morse arr[] = {DIT, DIT, DIT, DIT, DIT}; return {arr, 5}; }
    case '6': { static Morse arr[] = {DAH, DIT, DIT, DIT, DIT}; return {arr, 5}; }
    case '7': { static Morse arr[] = {DAH, DAH, DIT, DIT, DIT}; return {arr, 5}; }
    case '8': { static Morse arr[] = {DAH, DAH, DAH, DIT, DIT}; return {arr, 5}; }
    case '9': { static Morse arr[] = {DAH, DAH, DAH, DAH, DIT}; return {arr, 5}; }
    case '0': { static Morse arr[] = {DAH, DAH, DAH, DAH, DAH}; return {arr, 5}; }

    default: {
      static Morse empty[] = {};
      return {empty, 0};
    }
  }
}


MorseList morseString(const String& inputString) {
  size_t strLength = inputString.length();
  Morse* morseList = new Morse[6*strLength];
  size_t index = 0;
  for (size_t i = 0; i < strLength; i++) {
    char inputChar = inputString.charAt(i);
    if (inputChar == ' ') {
      morseList[index++] = WORD_PAUSE;
    }
    else {
      MorseList result = charToMorse(inputChar);
      Morse* morses = result.morses;
      size_t morseCount = result.length;
      for (size_t j = 0; j < morseCount; ++j) {
        morseList[index++] = morses[j];
      }
      morseList[index++] = CHAR_PAUSE;
    }
  }
  if (index > 0 && morseList[index - 1] == CHAR_PAUSE) {
    index--;
  }
  Morse* trimmed = new Morse[index];
  for (size_t i = 0; i < index; ++i)
    trimmed[i] = morseList[i];

  delete[] morseList;  // alten großen Block freigeben
  return {trimmed, index};
}

void outputMorse(const MorseList& morseList) {
  for (int i = 0; i < morseList.length; ++i) {
    switch (morseList.morses[i]) {
      case DAH:
        digitalWrite(LED_BUILTIN, HIGH);
        Serial.print("--");
        delay(DAH_EXTRA_LENGTH);
          case DIT:
          digitalWrite(LED_BUILTIN, HIGH);
          Serial.print("-");
          delay(DIT_LENGTH);
          digitalWrite(LED_BUILTIN, LOW);
          Serial.print("_");
          delay(SYMBOL_PAUSE_LENGTH);
          break;
      case CHAR_PAUSE:
        digitalWrite(LED_BUILTIN, LOW);
        Serial.print("__");
        delay(CHAR_PAUSE_EXTRA_LENGTH);
        break;
      case WORD_PAUSE:
        digitalWrite(LED_BUILTIN, LOW);
        Serial.print("______");
        delay(WORD_PAUSE_EXTRA_LENGTH);
    }
  }
}

void setup() {
  // initialize the digital pin as an output.
  // Pin 13 has an LED connected on most Arduino boards:
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  const String inputString = readString();
  const MorseList morseList = morseString(inputString);
  Serial.println("####################");
  Serial.print(inputString);
  Serial.print(": ");
  outputMorse(morseList);
  delete[] morseList.morses;
  Serial.println();
}